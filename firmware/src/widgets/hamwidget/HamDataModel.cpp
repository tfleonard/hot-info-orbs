#include "HamDataModel.h"
#include "Utils.h"

HamDataModel::HamDataModel() {
    numSpots = 0;
}

HamDataModel &HamDataModel::setSolarFlux(String flux) {
    if (flux != m_solarFlux) {
        m_solarFlux = flux;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getSolarFlux() {
    return m_solarFlux;
}

HamDataModel &HamDataModel::setAindex(String aIndex) {
    if (aIndex != m_aIndex) {
        m_aIndex = aIndex;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getAindex() {
    return m_aIndex;
}

HamDataModel &HamDataModel::setKindex(String kIndex) {
    if (kIndex != m_kIndex) {
        m_kIndex = kIndex;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getKindex() {
    return m_kIndex;
}

HamDataModel &HamDataModel::setSunSpots(String sunSpotNum) {
    if (sunSpotNum != m_sunSpotNum) {
        m_sunSpotNum = sunSpotNum;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getSunSpots() {
    return m_sunSpotNum;
}

HamDataModel &HamDataModel::setSolarActivity(String solarActivity) {
    if (solarActivity != m_solarActivity) {
        m_solarActivity = solarActivity;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getSolarActivity() {
    return m_solarActivity;
}

HamDataModel &HamDataModel::setMagField(String magField) {
    if (magField != m_magField) {
        m_magField = magField;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getMagField() {
    return m_magField;
}

HamDataModel &HamDataModel::setAurora(String aurora) {
    if (aurora != m_aurora) {
        m_aurora = aurora;
        m_changed = true;
    }
    return *this;
}

String HamDataModel::getAurora() {
    return m_aurora;
}

spotrec_t **HamDataModel::getSpotsDB() {
    return spots;
}
HamDataModel &HamDataModel::setNumSpots(int sp) {
    numSpots = sp;
    return *this;
}
int HamDataModel::getNumSpots(void) {
    return numSpots;
}

bool HamDataModel::isSolarChanged() {
    return m_changed;
}

HamDataModel &HamDataModel::setSolarChangedStatus(bool changed) {
    m_changed = changed;
    return *this;
}

bool HamDataModel::isSpotsChanged() {
    return m_spotsChanged;
}

HamDataModel &HamDataModel::setSpotsChanged(bool changed) {
    m_spotsChanged = changed;
    return *this;
}

HamDataModel &HamDataModel::setBand(String b) {
    m_band = b;
    return *this;
}
String HamDataModel::getBand(void) {
    return m_band;
}

HamDataModel &HamDataModel::setMode(String m) {
    m_mode = m;
    return *this;
}

String HamDataModel::getMode(void) {
    return m_mode;
}

HamDataModel &HamDataModel::setCont(String c) {
    m_cont = c;
    return *this;
}

String HamDataModel::getCont(void) {
    return m_cont;
}

HamDataModel &HamDataModel::loadDefaultSpots(void) {
    setBand(m_defaultBand);
    setMode(m_defaultMode);
    setCont(m_defaultCont);
    return *this;
}

String spotrec_t::toString(void) {
    String s = "call: " + call;
    return s;
}
