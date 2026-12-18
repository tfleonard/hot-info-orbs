#include "GlobalTime.h"
#include "TimeZones.h"

#include "config_helper.h"
#include <TimeLib.h>
#include <esp_sntp.h>

#include "TimeSyncWatch.h" // kSyncIntervalS

#include "UtcTime.h"

UtcTime *UtcTime::m_instance = nullptr;

UtcTime::UtcTime() {
}

UtcTime *UtcTime::getInstance() {
    if (m_instance == nullptr) {
        m_instance = new UtcTime();
    }
    return m_instance;
}

void UtcTime::updateTime() {
    // Every call reads the system clock and rebuilds the fields when the
    // second changes, so no second is skipped however long a pass takes.
    const time_t utc = time(nullptr);
    if (utc != m_lastUtc) {
        m_lastUtc = utc;
        // Local time kept as an epoch: the widgets read it through TimeLib's
        // hour()/day(), which do no zone math of their own.
        m_minute = minute(utc);
        m_hour = hour(utc);
        m_second = second(utc);

        m_day = day(utc);
        m_month = month(utc);
        m_monthName = LOC_MONTH[m_month - 1];
        m_year = year(utc);
        m_weekday = LOC_WEEKDAY[(weekday(utc)) - 1];
        m_time = String(m_hour) + ":" + (m_minute < 10 ? "0" + String(m_minute) : String(m_minute));
    }
}

int UtcTime::getHour() {
    return m_hour;
}

// Two digits in 24-hour mode only ("09:05"); 12-hour mode gives "9:05", the
// way ClockWidget blanks its first digit. Used by the weather and Parqet clocks.
String UtcTime::getHourPadded() {
    if (m_hour < 10) {
        return "0" + String(m_hour);
    } else {
        return String(m_hour);
    }
}

int UtcTime::getMinute() {
    return m_minute;
}

String UtcTime::getMinutePadded() {
    if (m_minute < 10) {
        return "0" + String(m_minute);
    } else {
        return String(m_minute);
    }
}

int UtcTime::getSecond() {
    return m_second;
}

int UtcTime::getDay() {
    return m_day;
}

int UtcTime::getMonth() {
    return m_month;
}

String UtcTime::getMonthName() {
    return m_monthName;
}

int UtcTime::getYear() {
    return m_year;
}

String UtcTime::getTime() {
    return m_time;
}

String UtcTime::getWeekday() {
    return m_weekday;
}

String UtcTime::getDayAndMonth() {
    if (Settings::get().wxmetric) {
        String retVal = LOC_FORMAT_DAYMONTH;
        retVal.replace("%d", String(m_day));
        retVal.replace("%B", m_monthName);
        return retVal;
    }
    return m_monthName + " " + String(m_day);
}
