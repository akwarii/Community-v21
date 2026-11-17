#pragma once

#include <ctime>
#include <vector>

class FLTomlTable;

// A time of the week read from a TOML table (`day = "SAT"`, `time = 17:00:00`),
// and the checks the weekly events make with it (tax change and payout, secret
// room and 1:1 guild combat opening, guild house notice and tender windows).
//
// The checks keep the answers of the Lua functions they replace
// (Lua/Func/*.lua, os.date of the local time):
// - IsNowMinute: os.date( "%a %H:%M" ) == "Sat 17:00"
//   (for ANY: os.date( "%H:%M" ) == "00:00")
// - IsNowSecond: os.date( "%a %H:%M:%S" ) == "Sun 17:00:00"
// - SecondsUntil: GetNextOpenTime, GetRemainNextTime
// - IsInWeekRange: IsNoticeTime, IsTenderTime of the guild house tender
// - NextAfterDate: GetNextDate of the tax rate change
// Every function takes the time to judge, so the callers pass time( NULL ) and
// a test can pass any time.
struct FLWeeklyTime {
  static const int ANY_DAY = -1;

  int weekday = ANY_DAY; // 0 = Sunday ... 6 = Saturday, ANY_DAY = every day
  int hour = 0;
  int minute = 0;
  int second = 0;

  // Reads `day` ("SUN" ... "SAT", or "ANY" when bAllowAnyDay) and `time` (a
  // TOML local time) of kTable. A missing key or an unknown day is logged (with
  // szFile and the line) and returns false.
  bool Read(const FLTomlTable &kTable, const char *szFile,
            bool bAllowAnyDay = false);

  // Is tNow on this day (any day for ANY_DAY), hour and minute? The second is
  // not compared.
  bool IsNowMinute(time_t tNow) const;
  // The same down to the second.
  bool IsNowSecond(time_t tNow) const;

  // The first time of this weekday and hour:minute on a day after the date (a
  // week later when the date is on this weekday). Like the old Lua (os.time of
  // the date at hour:minute, plus days, os.time with the daylight saving flag
  // of the date), so near a daylight saving change the result can be an hour
  // off. -1 when the date is not valid.
  time_t NextAfterDate(int nYear, int nMonth, int nDay) const;
};

namespace FLWeeklySchedule {
// Seconds from tNow to the next opening of vecTimes, in whole minutes of the
// times (their seconds are not used). As the old Lua: the first time of the
// list (in list order) that is later this week (Sunday to Saturday) wins, else
// the first time of the list next week; on the very minute of a time it returns
// the seconds of tNow (not 0); an empty list gives 0. The times must have a day
// (not ANY_DAY).
int SecondsUntil(const std::vector<FLWeeklyTime> &vecTimes, time_t tNow);

// Is tNow inside the window from kBegin to kEnd (days and hour:minute, both
// ends included)? As the old Lua: on the begin day from its time on, on the end
// day up to its time, and the days strictly between (a window that ends on an
// earlier weekday runs over Saturday into the next week). The days must not be
// ANY_DAY.
bool IsInWeekRange(const FLWeeklyTime &kBegin, const FLWeeklyTime &kEnd,
                   time_t tNow);
} // namespace FLWeeklySchedule
