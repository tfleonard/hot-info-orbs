#ifndef HAM_DATA_MODEL_H
#define HAM_DATA_MODEL_H

#include <Arduino.h>
#include <iomanip>

#define NaN -1024.0

#define MAX_SPOTS 15

class spotrec_t {
public:
    String call;
    double freq;
    String band;
    String mode;
    String time;
    String country;
    String toString(void);
};

// max number of spots
#define NUM_SPOT_REC 15

class HamDataModel {

public:
    HamDataModel();

    HamDataModel &setSolarFlux(String flux);
    String getSolarFlux();

    HamDataModel &setAindex(String aIndex);
    String getAindex();

    HamDataModel &setKindex(String kIndex);
    String getKindex();

    HamDataModel &setSunSpots(String sunSpotNum);
    String getSunSpots();

    HamDataModel &setSolarActivity(String solarActivity);
    String getSolarActivity();

    HamDataModel &setMagField(String magField);
    String getMagField();

    HamDataModel &setAurora(String aurora);
    String getAurora();

    spotrec_t **getSpotsDB();

    bool isSolarChanged();
    HamDataModel &setSolarChangedStatus(bool changed);

    bool isSpotsChanged();
    HamDataModel &setSpotsChanged(bool changed);

    HamDataModel &setBand(String b);
    String getBand();
    HamDataModel &setMode(String m);
    String getMode();
    HamDataModel &setCont(String c);
    String getCont();
    HamDataModel &loadDefaultSpots(void);
    HamDataModel &setNumSpots(int sp);
    int getNumSpots(void);

private:
    // solar data
    String m_solarFlux;
    String m_aIndex;
    String m_kIndex;
    String m_sunSpotNum;
    String m_solarActivity;
    String m_magField;
    String m_aurora;

    // spot query parameters
    String m_defaultBand = "20M";
    String m_defaultMode = "CW";
    String m_defaultCont = "";

    String m_band;
    String m_mode;
    String m_cont;

    // dx spots
    spotrec_t *spots[NUM_SPOT_REC];
    int numSpots;

    bool m_changed = false;
    bool m_spotsChanged = false;
};

#endif // HAM_DATA_MODEL_H
