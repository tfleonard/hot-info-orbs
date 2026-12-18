#ifndef HAMWIDGET_H
#define HAMWIDGET_H

#include "DeviceLog.h"
#include "GlobalTime.h"
#include "HamDataModel.h"
#include "HamSource.h"
#include "NoData.h"
#include "StalePolicy.h"
#include "UtcTime.h"
#include "Utils.h"
#include "Widget.h"
#include "config_helper.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <TJpg_Decoder.h>
#include <math.h>

class HamWidget : public Widget {
public:
    HamWidget(ScreenManager &manager); // takes ownership of source
    ~HamWidget() override;
    void setup() override;
    void update(bool force = false) override;
    void draw(bool force = false) override;
    void middleTap() override;
    void displaySpot(int spotIndex, int displayIndex);
    void displaySolar(int displayIndex);
    String getName() override;
    bool dataStale() override { return m_fresh.stale(); }
    bool fetchFailed() override { return m_fresh.lastFailed(); }
    const char *dataKind() override { return "Ham"; }
    stale::LastGood lastGood() override { return m_fresh.lastGood(); }
    uint8_t dataOrbs() override { return 0x1E; } // orb 1 is the clock

private:
    void displayClock(int displayIndex);
    void changeMode();
    void displayClock(int displayIndex, uint32_t background, uint32_t textColor);
    //    void drawHamIcon(int displayIndex, const String &condition, int x, int y, int scale);
    //  void singleHamDeg(int displayIndex);
    //    void sunMoon(int displayIndex);
    //    void drawMoon(int cx, int cy, int r, double ageDays);
    //   void HamText(int displayIndex);
    //   void threeDayHam(int displayIndex);
    int getClockStamp();
    void drawNoData();
    bool m_drawnNoData = false;
    void configureColors();
    bool getSolarData(HamDataModel &data);
    bool getSpotData(HamDataModel &data);
    void drawbackgroundJPG(int displayIndex, int x, int y, const byte jpgData[], int jpgDataSize);

    GlobalTime *m_time;
    // tfl
    UtcTime *m_utctime;
    //

    ScreenMode m_screenMode = Dark;
    uint16_t m_foregroundColor;
    uint16_t m_backgroundColor;
    uint16_t m_invertedForegroundColor;
    uint16_t m_invertedBackgroundColor;

    const long m_HamDelay = 60000; // Ham refresh rate
    unsigned long m_HamDelayPrev = 0;
    stale::Tracker m_fresh;
    devlog::PageWatch m_logWatch; // the device log gets the changes, not every refresh

    const int center = 120; // Center location of the screen(240x240)

    int m_clockStamp = 0;

    HamDataModel model;

    const int MODE_HIGHS = 0;
    const int MODE_LOWS = 1;
};

#endif // HAMWIDGET_H
