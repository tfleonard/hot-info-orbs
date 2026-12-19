// TODO:
// 1
// factor out a selectDisplay that selects the dispay and returns the workable object,
// so we don't have this select, getDisplay crap all over the place
// 2
// make high/low an enum, if we even keep it (I strongly suggest just switching back
// and forth between high and low every 10 seconds or something)
// 3
// factor out the JSON error handling (come on now)
// 4
// factor out the text wrapping (there's a utils for that already, if that doesn't work, why not?)

#include "HamWidget.h"
#include "DeviceLogStore.h"
#include "Settings.h"
#include "icons.h"
#include <string>
// tfl
#include "UtcTime.h"
//
HamWidget::HamWidget(ScreenManager &manager) : Widget(manager) {

    model.setBand(Settings::get().hambands.c_str());
    model.setMode(Settings::get().hammodes.c_str());

    //   if (label.length() > 0) {
    //       model.setCityName(label); // orb 1 names the page before the first fetch
    //    }
}

HamWidget::~HamWidget() {
    //    delete m_source;
}

void HamWidget::setup() {
    m_time = GlobalTime::getInstance();
    // tfl
    m_utctime = UtcTime::getInstance();
    //
    m_screenMode = Settings::get().wxdark ? Dark : Light;
    configureColors();
}

void HamWidget::draw(bool force) {
    m_manager.setFont(DEFAULT_FONT);
    m_time->updateTime();
    int clockStamp = getClockStamp();
    if (clockStamp != m_clockStamp || force) {
        displayClock(0);
        m_clockStamp = clockStamp;
    }

    const bool noData = !m_fresh.lastGood().any;
    if (noData != m_drawnNoData) {
        force = true;
        m_drawnNoData = noData;
    }
    if (noData) {
        if (force) {
            drawNoData();
        }
        return;
    }

    if (force || model.isSolarChanged()) {
        displaySolar(1);
        model.setSolarChangedStatus(false);
    }

    // see if we need to update any of the spots
    if (force || model.isSpotsChanged()) {
        // first orb for spots is 2, total orbs used is 5
        Serial.println("Calling displaySpot");
        displaySpot(2, 3);
        model.setSpotsChanged(false);
    }
}

void HamWidget::middleTap() {
    changeMode();
}

void HamWidget::changeMode() {
    update(true);
}

void HamWidget::update(bool force) {
    if (force || m_HamDelayPrev == 0 || (millis() - m_HamDelayPrev) >= m_HamDelay) {
        setBusy(true);
        bool ok = getSolarData(model);
        if (force) {
            int retry = 0;
            while (!ok && retry++ < MAX_RETRIES) {
                ok = getSolarData(model);
            }
        }
        //        displaySolar(1);
        ok = getSpotData(model);
        if (force) {
            int retry = 0;
            while (!ok && retry++ < MAX_RETRIES) {
                ok = getSpotData(model);
            }
        }
        //        displaySpot(2, 3);
        setBusy(false);
        m_HamDelayPrev = millis();
        m_fresh.attempt(m_HamDelayPrev, ok, m_HamDelay); // a failed fetch keeps the old data on screen
        DeviceLog::page("Ham", m_logWatch, ok, m_fresh.stale());
    }
}

// No Ham since power-on: say so on the center orb instead of an empty
// page. Orb 2 stays clear for "No WiFi"; 4 and 5 have nothing to show.
void HamWidget::drawNoData() {
    for (int orb = 1; orb <= 4; orb++) {
        m_manager.selectScreen(orb);
        m_manager.fillScreen(m_backgroundColor);
    }
    m_manager.selectScreen(2);
    m_manager.setFontColor(stale::kAmber, m_backgroundColor);
    m_manager.drawCenterString("No Ham", center, 100, 26);
    m_manager.setFontColor(m_foregroundColor, m_backgroundColor);
    m_manager.drawCenterString(nodata::reason(m_time->syncCurrent()), center, 140, 18);
}

void HamWidget::displayClock(int displayIndex) {
    const int clockY = 120;
    const int lclockY = 190;
    const int dateY = 50;

    m_manager.selectScreen(displayIndex);
    m_manager.fillScreen(m_backgroundColor);
    m_manager.setFontColor(m_foregroundColor);

    if (!m_time->timeValid()) {
        // No made-up time or date (ClockWidget::drawNoTime)
        m_manager.setFontColor(stale::kAmber);
        m_manager.drawCenterString("No time", center, lclockY, 22);
        m_manager.setFontColor(m_foregroundColor);
        m_manager.drawClockTime("--", "--", center, clockY, 66);
        return;
    }

    m_manager.drawCenterString(m_utctime->getDayAndMonth(), center, dateY, 18);
    const String weekDay = m_utctime->getWeekday();
    // draw local time below utc
    String ltime = m_time->getHourPadded() + ":" + m_time->getMinutePadded();
    m_manager.drawCenterString(ltime, center, lclockY, 22);
    // draw UTC in the center
    m_manager.drawClockTime(m_utctime->getHourPadded(), m_utctime->getMinutePadded(), center, clockY, 66);
    //
}

#define LINE_SEP 30
#define CALL_SZ 8
#define FIRST_LINE 50
#define NUM_SPOTS_PER_ORB 5

// Displays a spot on a single screen.
void HamWidget::displaySpot(int displayIndex, int numDisplays) {
    spotrec_t **sptr = model.getSpotsDB();
    int totalNumSpots = model.getNumSpots();
    int sptrIndx = 0;
    int y;
    spotrec_t *curRec;

    for (int numWindows = 0; numWindows < numDisplays; numWindows++) {

        m_manager.selectScreen(displayIndex);
        drawbackgroundJPG(displayIndex, 20, 20, dxspotsD_start, dxspotsD_end - dxspotsD_start);
        //        m_manager.fillScreen(m_backgroundColor);
        m_manager.setFontColor(m_foregroundColor);
        y = FIRST_LINE;

        for (int i = 0; i < NUM_SPOTS_PER_ORB; i++) {
            curRec = sptr[sptrIndx++];
            // force call size to max 8 characters so the freq will align
            String call = curRec->call;
            int calllen = call.length();
            int pad = CALL_SZ - calllen;
            for (int j = 0; j < pad; j++) {
                call += " ";
            }

            char buf[32];
            sprintf(buf, "%s %6.0f", call, curRec->freq);
            String s = buf;
            Serial.print("displaySpot:  ");
            Serial.println(s);
            m_manager.drawString(s, 50, y, 14, Align::Left);
            y += LINE_SEP;
            if (sptrIndx == totalNumSpots) {
                break;
            }
        }
        if (sptrIndx == totalNumSpots) {
            break;
        }
        displayIndex++;
    }
}

// Display Solar data
void HamWidget::displaySolar(int displayIndex) {
    const int fluxY = 50;
    const int aindxY = 80;
    const int kindxY = 110;
    const int spY = 140;
    const int actY = 170;
    const int geoY = 200;

    m_manager.selectScreen(displayIndex);
    drawbackgroundJPG(displayIndex, 20, 20, solarflareD_start, solarflareD_end - solarflareD_start);
    //   m_manager.fillScreen(m_backgroundColor);
    m_manager.setFontColor(m_foregroundColor);
    // m_manager.setFontColor(TFT_GREEN);
    //  m_manager.drawCenterString("Solar Data", 0, center, 22);
    m_manager.drawCenterString("S Flux : " + model.getSolarFlux(), center, fluxY, 16);
    m_manager.drawCenterString("A indx : " + model.getAindex(), center, aindxY, 16);
    m_manager.drawCenterString("K indx : " + model.getKindex(), center, kindxY, 16);
    m_manager.drawCenterString("Spots  : " + model.getSunSpots(), center, spY, 16);
    m_manager.drawCenterString("Mg Fld : " + model.getMagField(), center, geoY, 16);
    m_manager.drawCenterString("Sun Act: " + model.getSolarActivity(), center, actY, 16);
}

bool HamWidget::getSolarData(HamDataModel &hamdata) {

    String solar_path = "https://www.hamqth.com/api/v2/solar";

    HTTPClient http;

    Serial.print("getsolar req: ");
    Serial.println(solar_path);

    http.begin(solar_path);
    int httpCode = http.GET();
    bool applied = false;

    if (httpCode > 0) { // Check for the returning code
        String payload = http.getString();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);
        Serial.println(payload);
        if (!error) {
            hamdata.setSolarFlux(doc["solarFlux"].as<String>());
            hamdata.setAindex(doc["kielAIndex"].as<String>());
            hamdata.setKindex(doc["currentKIndex"].as<String>());
            hamdata.setSolarActivity(doc["solarActivity"].as<String>());
            hamdata.setMagField(doc["geomagneticField"].as<String>());
            hamdata.setSunSpots(doc["sunspotNumber"].as<String>());
            applied = true;
            hamdata.setSolarChangedStatus(true);
            Serial.println("HamWidget.getSolarData: success");

        } else {
            // Handle JSON deserialization error
            Serial.println("HamWidget.getSolarData:  deserializeJson() failed");
        }
    } else {
        // Handle HTTP request error
        Serial.printf("HanWidget.getSOlarData:  HTTP request failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
    return applied;
}

bool HamWidget::getSpotData(HamDataModel &data) {

    Serial.println("band parameters: " + model.getBand());
    Serial.println("mode parameters: " + model.getMode());

#if 1
    String spots_path = "https://www.hamqth.com/api/v2/spots?";
    String band = data.getBand();
    String mode = data.getMode();

    if (band == "ALL") {
        band = "";
    }
    if (mode == "ALL") {
        mode = "";
    }

    if (band.length()) {
        spots_path += "bands=" + band;
        if (mode.length()) {
            spots_path += "&modes=" + mode;
        }
        spots_path += "&limit=15";
    } else if (mode.length()) {
        spots_path += "modes=" + mode + "&limit=15";
    } else {
        spots_path += "limit=15";
    }
#else
    // get up to 15 spots of any band, mode, cont
    String spots_path = "https://www.hamqth.com/api/v2/spots?limit=15";
#endif
    Serial.print("getspots req: ");
    Serial.println(spots_path);
    HTTPClient http;
    http.begin(spots_path);
    int httpCode = http.GET();
    bool applied = false;

    if (httpCode > 0) { // Check for the returning code
        String payload = http.getString();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);
        Serial.println(payload);
        if (!error) {
            int indx = 0;
            spotrec_t **sptr = data.getSpotsDB();
            if (data.getNumSpots()) {
                Serial.print("deleting spots ");
                Serial.println(data.getNumSpots());
                for (int i = 0; i < data.getNumSpots(); i++) {
                    delete sptr[i];
                }
                data.setNumSpots(0);
            }
            JsonArray spots = doc["spots"];
            for (JsonObject v : spots) {
                spotrec_t *sp = new spotrec_t();

                sp->call = v["dxcall"].as<String>();
                sp->freq = v["freq"].as<double>();
                sp->band = v["band"].as<String>();
                sp->mode = v["mode"].as<String>();
                sp->country = v["country"].as<String>();
                sptr[indx] = sp;
                indx++;
                if (indx == MAX_SPOTS) {
                    Serial.println("HamWidget:getSpotData: received more than MAX_SPOTS ");
                    break;
                }
            }
            data.setNumSpots(indx);
            applied = true;
            data.setSpotsChanged(true);
            Serial.println("HamWidget.getSpotsData: success");

        } else {
            // Handle JSON deserialization error
            Serial.println("HamWidget:getSpotData: deserializeJson() failed");
        }
    } else {
        // Handle HTTP request error
        Serial.printf("HamWidget:getSpotData: HTTP request failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
    return applied;
}

// Write an image to the screen from a hex array.
// scale of the image (1=full size, then multiples of 2 to scale down)
// getting the byte array size is very annoying as it's computed on compile, so you can't do it dynamically.
void HamWidget::drawbackgroundJPG(int displayIndex, int x, int y, const byte jpgData[], int jpgDataSize) {
    m_manager.selectScreen(displayIndex);

    TJpgDec.setJpgScale(1);
    uint16_t w = 0, h = 0;
    TJpgDec.getJpgSize(&w, &h, jpgData, jpgDataSize);
    TJpgDec.drawJpg(x, y, jpgData, jpgDataSize);
}

int HamWidget::getClockStamp() {
    if (!m_time->timeValid()) {
        return -1; // redraws once when the time arrives
    }
    return m_time->getHour() * 60 + m_time->getMinute();
}

void HamWidget::configureColors() {
    m_foregroundColor = m_screenMode == Light ? TFT_BLACK : TFT_WHITE;
    m_backgroundColor = m_screenMode == Light ? TFT_WHITE : TFT_BLACK;

    // NOTE: In Light mode, we draw decorative black chunks and display the high and low on them in white.
    //       It does not make sense to have glaring white chunks in dark mode, so we don't draw them at all,
    //       and display the high and low in white too.
    m_invertedForegroundColor = m_screenMode == Light ? m_backgroundColor : m_foregroundColor;
    m_invertedBackgroundColor = m_screenMode == Light ? m_foregroundColor : m_backgroundColor;

    m_manager.setBackgroundColor(m_backgroundColor);
}

String HamWidget::getName() {
    return "Ham";
}
