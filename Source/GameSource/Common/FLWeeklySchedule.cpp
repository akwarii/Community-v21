#include "StdAfx.h"

#include "FLWeeklySchedule.h"
#include "FLToml.h"

#include <string>

namespace {
const char *const kDayNames[7] = {"SUN", "MON", "TUE", "WED",
                                  "THU", "FRI", "SAT"};

tm LocalTime(time_t t) {
  tm kTime = {};
  localtime_s(&kTime, &t);
  return kTime;
}
} // namespace

bool FLWeeklyTime::Read(const FLTomlTable &kTable, const char *szFile,
                        bool bAllowAnyDay) {
  const bool bHasDay = kTable.Need("day");
  const bool bHasTime = kTable.Need("time");
  if (!bHasDay || !bHasTime)
    return false;

  const std::string strDay = kTable.String("day");
  weekday = -2;
  if (strDay == "ANY" && bAllowAnyDay)
    weekday = ANY_DAY;
  for (int i = 0; i < 7; ++i)
    if (strDay == kDayNames[i])
      weekday = i;
  if (weekday == -2) {
    FLERROR_LOG(PROGRAM_NAME,
                _T("[ TOML %s line %d day: unknown day (%s), expected SUN, ")
                _T("MON, TUE, WED, THU, FRI, SAT%s ]"),
                szFile, kTable.Line("day"), strDay.c_str(),
                bAllowAnyDay ? " or ANY" : "");
    weekday = ANY_DAY;
    return false;
  }
  return kTable.Time("time", hour, minute, second);
}

bool FLWeeklyTime::IsNowMinute(time_t tNow) const {
  const tm kNow = LocalTime(tNow);
  return (weekday == ANY_DAY || weekday == kNow.tm_wday) &&
         hour == kNow.tm_hour && minute == kNow.tm_min;
}

bool FLWeeklyTime::IsNowSecond(time_t tNow) const {
  return IsNowMinute(tNow) && second == LocalTime(tNow).tm_sec;
}

time_t FLWeeklyTime::NextAfterDate(int nYear, int nMonth, int nDay) const {
  // os.time{ year, month, day, hour, min } (sec 0, daylight saving unknown)
  tm kDate = {};
  kDate.tm_year = nYear - 1900;
  kDate.tm_mon = nMonth - 1;
  kDate.tm_mday = nDay;
  kDate.tm_hour = hour;
  kDate.tm_min = minute;
  kDate.tm_isdst = -1;
  const time_t tDate = mktime(&kDate);
  if (tDate == static_cast<time_t>(-1))
    return -1;

  // os.date( "*t" ), then the days to this weekday (a whole week when it is
  // that weekday already)
  tm kNext = LocalTime(tDate);
  const int nWeekday = weekday == ANY_DAY ? kNext.tm_wday : weekday;
  if (kNext.tm_wday >= nWeekday)
    kNext.tm_mday += 7 - (kNext.tm_wday - nWeekday);
  else
    kNext.tm_mday += nWeekday - kNext.tm_wday;

  // os.time of that table: it keeps the daylight saving flag of the date
  tm kResult = {};
  kResult.tm_year = kNext.tm_year;
  kResult.tm_mon = kNext.tm_mon;
  kResult.tm_mday = kNext.tm_mday;
  kResult.tm_hour = kNext.tm_hour;
  kResult.tm_min = kNext.tm_min;
  kResult.tm_sec = kNext.tm_sec;
  kResult.tm_isdst = kNext.tm_isdst > 0 ? 1 : 0;
  return mktime(&kResult);
}

int FLWeeklySchedule::SecondsUntil(const std::vector<FLWeeklyTime> &vecTimes,
                                   time_t tNow) {
  if (vecTimes.empty())
    return 0;

  const tm kNow = LocalTime(tNow);
  const int nDay = kNow.tm_wday;
  const int nHour = kNow.tm_hour;
  const int nMin = kNow.tm_min;
  const int nSec = kNow.tm_sec;

  for (const FLWeeklyTime &kTime : vecTimes) {
    const int a = kTime.weekday;
    const int b = kTime.hour;
    const int c = kTime.minute;
    if (a > nDay)
      return ((a - nDay) * 24 * 3600) + ((b - nHour) * 3600) +
             ((c - nMin) * 60) - nSec;
    if (a == nDay && b > nHour)
      return ((b - nHour) * 3600) + ((c - nMin) * 60) - nSec;
    if (a == nDay && b == nHour && c > nMin)
      return ((c - nMin) * 60) - nSec;
    if (a == nDay && b == nHour && c == nMin)
      return nSec; // the old Lua answer on the very minute
  }

  // none left this week: the first time of the list, next week
  const FLWeeklyTime &kFirst = vecTimes.front();
  return ((7 - nDay + kFirst.weekday) * 24 * 3600) +
         ((kFirst.hour - nHour) * 3600) + ((kFirst.minute - nMin) * 60) - nSec;
}

bool FLWeeklySchedule::IsInWeekRange(const FLWeeklyTime &kBegin,
                                     const FLWeeklyTime &kEnd, time_t tNow) {
  const tm kNow = LocalTime(tNow);
  const int nDay = kNow.tm_wday;
  const int nTime = kNow.tm_hour * 100 + kNow.tm_min;
  const int nBeginTime = kBegin.hour * 100 + kBegin.minute;
  const int nEndTime = kEnd.hour * 100 + kEnd.minute;

  if (nDay == kBegin.weekday && nTime >= nBeginTime)
    return true;
  if (nDay == kEnd.weekday && nTime <= nEndTime)
    return true;
  if (kEnd.weekday < kBegin.weekday && nDay > kBegin.weekday &&
      nDay < kEnd.weekday + 7)
    return true;
  if (kEnd.weekday > kBegin.weekday && nDay > kBegin.weekday &&
      nDay < kEnd.weekday)
    return true;
  return false;
}
