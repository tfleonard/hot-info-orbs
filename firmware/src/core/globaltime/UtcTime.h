#ifndef _UTC_TIME_H_
#define _UTC_TIME_H_

#include "GlobalTime.h"
#include "Settings.h"
#include "config_helper.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <TimeLib.h>

class UtcTime {

public:
    static UtcTime *getInstance();

    void updateTime(); // reads the system clock; never waits on the network
    int getHour();
    String getHourPadded();
    int getMinute();
    String getMinutePadded();
    int getSecond();
    int getDay();
    int getMonth();
    String getMonthName();
    int getYear();
    String getTime();
    String getWeekday();
    String getDayAndMonth();

private:
    UtcTime();
    ~UtcTime();

private:
    static UtcTime *m_instance;
    int m_hour = 0;
    int m_minute = 0;
    int m_second = 0;
    int m_day = 0;
    String m_weekday;
    int m_month = 0;
    String m_monthName;
    int m_year = 0;
    String m_time;

    time_t m_lastUtc{-1}; // the second the fields were built for
};

#endif
