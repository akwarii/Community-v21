#include "StdAfx.h"

#include "FLScheduledEvents.h"
#include "FLToml.h"
#include "FLWeeklySchedule.h"

#include <cmath>
#include <cstdlib>
#include <cstring>

namespace {
const int kHours = 24;
const int kMaxEvents = 255; // the id is a BYTE in the packets

tm LocalTime(time_t t) {
  tm kTime = {};
  localtime_s(&kTime, &t);
  return kTime;
}

// A number as the Lua tostring wrote it: a float with ".0" when it looks like
// an integer (bPoint), else as the script wrote it (an integer as integer).
std::string NumberText(double dValue, bool bPoint) {
  char szText[64];
  if (!bPoint && dValue == std::floor(dValue) && std::fabs(dValue) < 1e15) {
    sprintf_s(szText, "%lld", static_cast<long long>(dValue));
    return szText;
  }
  sprintf_s(szText, "%.15g", dValue);
  if (strtod(szText, NULL) != dValue)
    sprintf_s(szText, "%.17g", dValue);
  if (bPoint && szText[strspn(szText, "-0123456789")] == '\0')
    strcat_s(szText, ".0");
  return szText;
}

std::string IntText(long long nValue) {
  char szText[32];
  sprintf_s(szText, "%lld", nValue);
  return szText;
}

void LogError(const char *szFile, const FLTomlTable &kTable, const char *szKey,
              const char *szMessage) {
  FLERROR_LOG(PROGRAM_NAME, _T("[ TOML %s line %d %s: %s ]"), szFile,
              kTable.Line(szKey), szKey, szMessage);
}

// A required integer of at least nMin.
bool ReadInt(const FLTomlTable &kTable, const char *szFile, const char *szKey,
             int nMin, int &rnValue) {
  if (!kTable.Need(szKey))
    return false;
  rnValue = kTable.Int(szKey);
  if (rnValue < nMin) {
    LogError(szFile, kTable, szKey,
             ("must be at least " + IntText(nMin)).c_str());
    return false;
  }
  return true;
}

// `minutes` or `seconds` (one of them) as milliseconds.
bool ReadMs(const FLTomlTable &kTable, const char *szFile,
            const char *szMinutes, const char *szSeconds, bool bRequired,
            unsigned int &ruMs) {
  const bool bMinutes = kTable.Has(szMinutes);
  const bool bSeconds = kTable.Has(szSeconds);
  ruMs = 0;
  if (bMinutes && bSeconds) {
    LogError(
        szFile, kTable, szSeconds,
        (std::string("give ") + szMinutes + " or " + szSeconds + ", not both")
            .c_str());
    return false;
  }
  if (bMinutes)
    ruMs = kTable.UInt(szMinutes) * 60000u;
  else if (bSeconds)
    ruMs = kTable.UInt(szSeconds) * 1000u;
  else if (bRequired)
    return kTable.Need(szMinutes);
  return true;
}

// start_date + start_time (or end_...) as the number YYYYMMDDHHMM.
bool ReadStamp(const FLTomlTable &kTable, const char *szFile,
               const char *szDate, const char *szTime, long long &rnStamp) {
  int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMinute = 0, nSecond = 0;
  const bool bDate = kTable.Need(szDate);
  const bool bTime = kTable.Need(szTime);
  if (!bDate || !bTime || !kTable.Date(szDate, nYear, nMonth, nDay) ||
      !kTable.Time(szTime, nHour, nMinute, nSecond))
    return false;
  if (nSecond != 0) {
    LogError(szFile, kTable, szTime,
             "the seconds are not used: write hh:mm:00");
    return false;
  }
  rnStamp = nYear * 100000000LL + nMonth * 1000000LL + nDay * 10000LL +
            nHour * 100LL + nMinute;
  return true;
}

int Flag(const FLTomlTable &kTable, const char *szKey, int nOn) {
  return kTable.Bool(szKey, false) ? nOn : 0;
}

const char *const kLegendClasses[] = {"NORMAL", "MASTER", "HERO",
                                      "LEGEND_HERO"};
const char *const kDayNames[7] = {"SUN", "MON", "TUE", "WED",
                                  "THU", "FRI", "SAT"};

bool ReadEvent(const FLTomlTable &kEvent, const char *szFile,
               const std::vector<int> &vecWeights,
               FLScheduledEvents::Event &rEvent) {
  bool bOk = kEvent.Need("title");
  rEvent.title = kEvent.String("title");

  for (const FLTomlTable &kTime : kEvent.Tables("time")) {
    FLScheduledEvents::TimeWindow kWindow;
    if (ReadStamp(kTime, szFile, "start_date", "start_time", kWindow.start) &&
        ReadStamp(kTime, szFile, "end_date", "end_time", kWindow.end))
      rEvent.times.push_back(kWindow);
    else
      bOk = false;
  }

  rEvent.expFactor = kEvent.Double("exp_factor", 1.0);
  rEvent.itemDropRate = kEvent.Double("item_drop_rate", 1.0);
  rEvent.pieceItemDropRate = kEvent.Double("piece_item_drop_rate", 1.0);
  rEvent.goldDropFactor = kEvent.Double("gold_drop_factor", 1.0);
  rEvent.attackPower = kEvent.Int("attack_power", 0);
  rEvent.defensePower = kEvent.Int("defense_power", 0);
  bOk &= ReadMs(kEvent, szFile, "coupon_minutes", "coupon_seconds", false,
                rEvent.couponMs);
  rEvent.cheerExpFactor = kEvent.Double("cheer_exp_factor", 1.0);
  rEvent.weatherExpFactor = kEvent.Double("weather_exp_factor", 1.0);
  rEvent.weatherTitle = kEvent.String("weather_title");
  rEvent.shopBuyFactor = kEvent.Double("shop_buy_factor", 1.0);
  rEvent.shopSellFactor = kEvent.Double("shop_sell_factor", 1.0);

  long long nTotal = 0;
  for (int nWeight : vecWeights)
    nTotal += nWeight;
  for (const FLTomlTable &kItem : kEvent.Tables("drop_item")) {
    FLScheduledEvents::DropItem kDrop;
    bool bItem = kItem.Need("item");
    kDrop.itemId = static_cast<unsigned int>(kItem.Symbol("item", 0, "II_"));
    kDrop.item = kItem.String("item");
    bItem &= ReadInt(kItem, szFile, "per_day", 1, kDrop.perDay);
    bItem &= ReadInt(kItem, szFile, "max_count", 1, kDrop.maxCount);
    bItem &= ReadInt(kItem, szFile, "min_level", 0, kDrop.minLevel);
    bItem &= ReadInt(kItem, szFile, "max_level", 0, kDrop.maxLevel);
    if (!bItem) {
      bOk = false;
      continue;
    }
    // the per_day drops shared over the hours by their weight
    for (int i = 0; i < kHours; ++i) {
      const double dPerHour =
          static_cast<double>(static_cast<long long>(kDrop.perDay) *
                              vecWeights[i]) /
          static_cast<double>(nTotal);
      kDrop.interval[i] = std::floor(3600000.0 / dPerHour);
    }
    rEvent.items.push_back(kDrop);
  }

  for (const FLTomlTable &kGift : kEvent.Tables("level_up_gift")) {
    FLScheduledEvents::Gift kEntry;
    bool bGift = ReadInt(kGift, szFile, "level", 1, kEntry.level);
    kEntry.account = kGift.String("account", "all");
    bGift &= kGift.Need("item");
    kEntry.itemId = static_cast<unsigned int>(kGift.Symbol("item", 0, "II_"));
    kEntry.item = kGift.String("item");
    bGift &= ReadInt(kGift, szFile, "count", 1, kEntry.count);
    kEntry.flag = Flag(kGift, "bound", 2);
    bGift &= kGift.Need("legend_class");
    const std::string strClass = kGift.String("legend_class");
    kEntry.legendClass = -1;
    for (int i = 0; i < 4; ++i)
      if (strClass == kLegendClasses[i])
        kEntry.legendClass = i;
    if (bGift && kEntry.legendClass < 0) {
      LogError(szFile, kGift, "legend_class",
               "expected NORMAL, MASTER, HERO or LEGEND_HERO");
      bGift = false;
    }
    kEntry.job = kGift.Symbol("job", JOB_ALL, "JOB_");
    if (bGift)
      rEvent.gifts.push_back(kEntry);
    else
      bOk = false;
  }

  for (const FLTomlTable &kSpawn : kEvent.Tables("spawn")) {
    FLScheduledEvents::Spawn kEntry;
    const bool bItem = kSpawn.Has("item");
    if (bItem == kSpawn.Has("monster")) {
      LogError(szFile, kSpawn, "item", "give item or monster");
      bOk = false;
      continue;
    }
    if (bItem) {
      kEntry.type = OT_ITEM;
      kEntry.objId = static_cast<unsigned int>(kSpawn.Symbol("item", 0, "II_"));
      kEntry.id = kSpawn.String("item");
      kEntry.flag = Flag(kSpawn, "bound", 2);
    } else {
      kEntry.type = OT_MOVER;
      kEntry.objId =
          static_cast<unsigned int>(kSpawn.Symbol("monster", 0, "MI_"));
      kEntry.id = kSpawn.String("monster");
      kEntry.flag = Flag(kSpawn, "aggressive", 1);
    }
    if (ReadInt(kSpawn, szFile, "per_day", 1, kEntry.perDay))
      rEvent.spawns.push_back(kEntry);
    else
      bOk = false;
  }

  for (const FLTomlTable &kKeep : kEvent.Tables("keep_connect")) {
    FLScheduledEvents::KeepConnect kEntry;
    bool bKeep = ReadMs(kKeep, szFile, "minutes", "seconds", true, kEntry.ms);
    bKeep &= kKeep.Need("item");
    kEntry.itemId = static_cast<unsigned int>(kKeep.Symbol("item", 0, "II_"));
    kEntry.item = kKeep.String("item");
    bKeep &= ReadInt(kKeep, szFile, "count", 1, kEntry.count);
    kEntry.flag = Flag(kKeep, "bound", 2);
    if (bKeep)
      rEvent.keepConnects.push_back(kEntry);
    else
      bOk = false;
  }

  for (const FLTomlTable &kTroupe : kEvent.Tables("troupe_exp")) {
    FLScheduledEvents::TroupeExp kEntry;
    bool bTroupe = ReadInt(kTroupe, szFile, "members", 0, kEntry.members);
    bTroupe &= kTroupe.Need("exp_factor");
    kEntry.factor = kTroupe.Double("exp_factor", 1.0);
    if (bTroupe)
      rEvent.troupeExps.push_back(kEntry);
    else
      bOk = false;
  }

  for (const FLTomlTable &kDaily : kEvent.Tables("daily_keep_connect")) {
    FLScheduledEvents::DailyKeepConnect kEntry;
    bool bDaily = kDaily.Need("day");
    const std::string strDay = kDaily.String("day");
    kEntry.weekday = -1;
    for (int i = 0; i < 7; ++i)
      if (strDay == kDayNames[i])
        kEntry.weekday = i;
    if (bDaily && kEntry.weekday < 0) {
      LogError(szFile, kDaily, "day",
               "expected SUN, MON, TUE, WED, THU, FRI or SAT");
      bDaily = false;
    }
    bDaily &= ReadMs(kDaily, szFile, "minutes", "seconds", true, kEntry.ms);
    bDaily &= kDaily.Need("item");
    kEntry.itemId = static_cast<unsigned int>(kDaily.Symbol("item", 0, "II_"));
    kEntry.item = kDaily.String("item");
    bDaily &= ReadInt(kDaily, szFile, "min_count", 1, kEntry.minCount);
    bDaily &= ReadInt(kDaily, szFile, "max_count", 1, kEntry.maxCount);
    kEntry.flag = Flag(kDaily, "bound", 2);
    if (bDaily)
      rEvent.dailyKeepConnects.push_back(kEntry);
    else
      bOk = false;
  }
  return bOk;
}
} // namespace

void FLScheduledEvents::Clear() {
  m_vecEvents.clear();
  m_vecNotices.clear();
  m_bNotices = false;
  m_bVietnamPlayTimeLimit = false;
  m_nLastNotice = -1;
}

bool FLScheduledEvents::LoadEvents(const char *szFile,
                                   const char *szHourWeightsFile) {
  m_vecEvents.clear();
  m_bVietnamPlayTimeLimit = false;

  FLToml kWeights;
  if (!kWeights.Load(szHourWeightsFile))
    return false;
  const std::vector<int> vecWeights = kWeights.Ints("hour_weights");
  bool bOk = kWeights.Ok() && vecWeights.size() == kHours;
  for (int nWeight : vecWeights)
    bOk &= nWeight > 0;
  if (!bOk) {
    FLERROR_LOG(PROGRAM_NAME,
                _T("[ TOML %s: hour_weights needs 24 values above 0 (hours ")
                _T("0 ... 23) ]"),
                szHourWeightsFile);
    return false;
  }

  FLToml kToml;
  if (!kToml.Load(szFile))
    return false;
  m_bVietnamPlayTimeLimit = kToml.Bool("vietnam_play_time_limit", false);
  std::vector<Event> vecEvents;
  for (const FLTomlTable &kEvent : kToml.Tables("event")) {
    Event kEntry;
    bOk &= ReadEvent(kEvent, szFile, vecWeights, kEntry);
    vecEvents.push_back(kEntry);
  }
  if (vecEvents.size() > kMaxEvents) {
    FLERROR_LOG(PROGRAM_NAME, _T("[ TOML %s: more than %d events ]"), szFile,
                kMaxEvents);
    bOk = false;
  }
  kToml.ReportUnused();
  if (!bOk || !kToml.Ok())
    return false;
  m_vecEvents.swap(vecEvents);
  return true;
}

bool FLScheduledEvents::LoadNotices(const char *szFile, time_t tNow) {
  m_vecNotices.clear();
  m_bNotices = false;
  m_nLastNotice = -1;

  FLToml kToml;
  if (!kToml.Load(szFile))
    return false;
  const bool bEnabled = kToml.Bool("enabled", false);
  bool bOk = true;
  std::vector<Notice> vecNotices;
  for (const FLTomlTable &kNotice : kToml.Tables("notice")) {
    Notice kEntry;
    FLWeeklyTime kTime;
    bool bNotice = kTime.Read(kNotice, szFile, true);
    bNotice &=
        ReadInt(kNotice, szFile, "interval_minutes", 0, kEntry.intervalMinutes);
    bNotice &= ReadInt(kNotice, szFile, "count", 0, kEntry.count);
    bNotice &= kNotice.Need("messages");
    kEntry.messages = kNotice.Strings("messages");
    if (!bNotice) {
      bOk = false;
      continue;
    }
    kEntry.weekday = kTime.weekday;
    kEntry.hour = kTime.hour;
    kEntry.minute = kTime.minute;
    if (kTime.weekday == FLWeeklyTime::ANY_DAY) {
      // today, or tomorrow when the time is not later than now (local time,
      // normalized by mktime like os.time)
      tm kDay = LocalTime(tNow);
      if (kTime.hour * 60 + kTime.minute <= kDay.tm_hour * 60 + kDay.tm_min)
        kDay.tm_mday += 1;
      kDay.tm_hour = kTime.hour;
      kDay.tm_min = kTime.minute;
      const tm kNext = LocalTime(mktime(&kDay));
      kEntry.weekday = kNext.tm_wday;
      kEntry.hour = kNext.tm_hour;
      kEntry.minute = kNext.tm_min;
    }
    vecNotices.push_back(kEntry);
  }
  kToml.ReportUnused();
  if (!bOk || !kToml.Ok())
    return false;
  m_bNotices = bEnabled;
  m_vecNotices.swap(vecNotices);
  return true;
}

const FLScheduledEvents::Event *FLScheduledEvents::Find(int nId) const {
  if (nId < 1 || nId > static_cast<int>(m_vecEvents.size()))
    return NULL;
  return &m_vecEvents[nId - 1];
}

std::vector<std::pair<int, int>> FLScheduledEvents::UpdateStates(time_t tNow) {
  const tm kNow = LocalTime(tNow);
  const long long nNow =
      (kNow.tm_year + 1900) * 100000000LL + (kNow.tm_mon + 1) * 1000000LL +
      kNow.tm_mday * 10000LL + kNow.tm_hour * 100LL + kNow.tm_min;
  std::vector<std::pair<int, int>> vecChanged;
  for (size_t i = 0; i < m_vecEvents.size(); ++i) {
    Event &rEvent = m_vecEvents[i];
    const int nOld = rEvent.state;
    for (const TimeWindow &kWindow : rEvent.times) {
      if (kWindow.start > nNow)
        continue;
      if (kWindow.end > nNow) {
        if (rEvent.state == 0)
          rEvent.state = 1;
      } else if (rEvent.state == 1) {
        rEvent.state = 0;
      }
    }
    if (rEvent.state != nOld)
      vecChanged.push_back(
          std::make_pair(static_cast<int>(i) + 1, rEvent.state));
  }
  return vecChanged;
}

bool FLScheduledEvents::IsNoticeTime(time_t tNow) {
  if (!m_bNotices)
    return false;
  const tm kNow = LocalTime(tNow);
  for (size_t i = 0; i < m_vecNotices.size(); ++i) {
    Notice &rNotice = m_vecNotices[i];
    if (rNotice.count <= 0 || rNotice.weekday != kNow.tm_wday ||
        rNotice.hour != kNow.tm_hour || rNotice.minute != kNow.tm_min)
      continue;
    --rNotice.count;
    tm kNext = kNow;
    kNext.tm_min += rNotice.intervalMinutes;
    const tm kAt = LocalTime(mktime(&kNext));
    rNotice.weekday = kAt.tm_wday;
    rNotice.hour = kAt.tm_hour;
    rNotice.minute = kAt.tm_min;
    m_nLastNotice = static_cast<int>(i);
    return true;
  }
  return false;
}

const std::vector<std::string> &FLScheduledEvents::NoticeMessages() const {
  static const std::vector<std::string> s_vecNone;
  if (m_nLastNotice < 0 ||
      m_nLastNotice >= static_cast<int>(m_vecNotices.size()))
    return s_vecNone;
  return m_vecNotices[m_nLastNotice].messages;
}

bool FLScheduledEvents::SetState(int nId, int nState) {
  if (nId < 1 || nId > static_cast<int>(m_vecEvents.size()))
    return false;
  m_vecEvents[nId - 1].state = nState;
  return true;
}

std::vector<int> FLScheduledEvents::ActiveEvents() const {
  std::vector<int> vecIds;
  for (size_t i = 0; i < m_vecEvents.size(); ++i)
    if (m_vecEvents[i].state == 1)
      vecIds.push_back(static_cast<int>(i) + 1);
  return vecIds;
}

#define FL_EVENT_PRODUCT(Name, member)                                         \
  double FLScheduledEvents::Name() const {                                     \
    double dFactor = 1.0;                                                      \
    for (const Event &rEvent : m_vecEvents)                                    \
      if (rEvent.state == 1)                                                   \
        dFactor *= rEvent.member;                                              \
    return dFactor;                                                            \
  }
FL_EVENT_PRODUCT(ExpFactor, expFactor)
FL_EVENT_PRODUCT(ItemDropRate, itemDropRate)
FL_EVENT_PRODUCT(PieceItemDropRate, pieceItemDropRate)
FL_EVENT_PRODUCT(GoldDropFactor, goldDropFactor)
FL_EVENT_PRODUCT(CheerExpFactor, cheerExpFactor)
FL_EVENT_PRODUCT(WeatherExpFactor, weatherExpFactor)
FL_EVENT_PRODUCT(ShopBuyFactor, shopBuyFactor)
FL_EVENT_PRODUCT(ShopSellFactor, shopSellFactor)
#undef FL_EVENT_PRODUCT

int FLScheduledEvents::AttackPower() const {
  int nSum = 0;
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      nSum += rEvent.attackPower;
  return nSum;
}

int FLScheduledEvents::DefensePower() const {
  int nSum = 0;
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      nSum += rEvent.defensePower;
  return nSum;
}

unsigned int FLScheduledEvents::CouponMs() const {
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1 && rEvent.couponMs != 0)
      return rEvent.couponMs;
  return 0;
}

unsigned int FLScheduledEvents::KeepConnectMs() const {
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      for (const KeepConnect &kKeep : rEvent.keepConnects)
        if (kKeep.ms != 0)
          return kKeep.ms;
  return 0;
}

std::string FLScheduledEvents::WeatherTitle() const {
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1 && rEvent.weatherExpFactor > 1.0)
      return rEvent.weatherTitle;
  return std::string();
}

std::vector<std::pair<const FLScheduledEvents::DropItem *, int>>
FLScheduledEvents::DropItems(double dTick, int nLevel, int nHour,
                             const std::function<int(int)> &fnRandom) {
  std::vector<std::pair<const DropItem *, int>> vecDrops;
  if (nHour < 0 || nHour >= kHours)
    return vecDrops;
  for (Event &rEvent : m_vecEvents) {
    if (rEvent.state != 1)
      continue;
    for (DropItem &rItem : rEvent.items) {
      const int nRandom = fnRandom(rItem.maxCount);
      if (nRandom <= 0 || dTick < rItem.timeOut || rItem.minLevel > nLevel ||
          rItem.maxLevel < nLevel)
        continue;
      rItem.timeOut = rItem.interval[nHour] + dTick;
      if (rItem.skip == 0) {
        vecDrops.push_back(std::make_pair(&rItem, nRandom));
        rItem.skip = nRandom - 1;
        FLTRACE_LOG(PROGRAM_NAME,
                    _T("Event drop: %s, %d pcs, skip %d, hour %d ~ %d"),
                    rItem.item.c_str(), nRandom, rItem.skip, nHour, nHour + 1);
      } else {
        --rItem.skip;
        FLTRACE_LOG(PROGRAM_NAME,
                    _T("Event drop skipped: %s, skips left %d, hour %d ~ %d"),
                    rItem.item.c_str(), rItem.skip, nHour, nHour + 1);
      }
    }
  }
  return vecDrops;
}

std::vector<const FLScheduledEvents::Gift *>
FLScheduledEvents::LevelUpGifts(int nLevel, const char *szAccount,
                                int nLegendClass, int nJob) const {
  std::vector<const Gift *> vecGifts;
  for (const Event &rEvent : m_vecEvents) {
    if (rEvent.state != 1)
      continue;
    for (const Gift &kGift : rEvent.gifts) {
      // "all", or the account name contains the text
      if (kGift.account != "all" &&
          strstr(szAccount, kGift.account.c_str()) == NULL)
        continue;
      if (kGift.job != JOB_ALL && kGift.job != nJob)
        continue;
      if (kGift.level == nLevel && kGift.legendClass == nLegendClass)
        vecGifts.push_back(&kGift);
    }
  }
  return vecGifts;
}

std::vector<const FLScheduledEvents::KeepConnect *>
FLScheduledEvents::KeepConnectItems() const {
  std::vector<const KeepConnect *> vecItems;
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      for (const KeepConnect &kKeep : rEvent.keepConnects)
        vecItems.push_back(&kKeep);
  return vecItems;
}

std::vector<const FLScheduledEvents::TroupeExp *>
FLScheduledEvents::TroupeExps() const {
  std::vector<const TroupeExp *> vecTroupes;
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      for (const TroupeExp &kTroupe : rEvent.troupeExps)
        vecTroupes.push_back(&kTroupe);
  return vecTroupes;
}

std::vector<const FLScheduledEvents::DailyKeepConnect *>
FLScheduledEvents::DailyKeepConnects() const {
  std::vector<const DailyKeepConnect *> vecDailies;
  for (const Event &rEvent : m_vecEvents)
    if (rEvent.state == 1)
      for (const DailyKeepConnect &kDaily : rEvent.dailyKeepConnects)
        vecDailies.push_back(&kDaily);
  return vecDailies;
}

std::vector<std::string> FLScheduledEvents::EventListText() const {
  std::vector<std::string> vecLines;
  for (size_t i = 0; i < m_vecEvents.size(); ++i) {
    char szLine[512];
    sprintf_s(szLine, "ID : %d,  Title : %s,  State : %d",
              static_cast<int>(i) + 1, m_vecEvents[i].title.c_str(),
              m_vecEvents[i].state);
    vecLines.push_back(szLine);
  }
  return vecLines;
}

std::vector<std::string> FLScheduledEvents::EventInfoText(int nId) const {
  std::vector<std::string> vecLines;
  const Event *pEvent = Find(nId);
  if (pEvent == NULL) {
    vecLines.push_back("No EventInfo ID = " + IntText(nId));
    return vecLines;
  }
  const Event &rEvent = *pEvent;
  vecLines.push_back("Title = " + rEvent.title);
  vecLines.push_back("State = " + IntText(rEvent.state));
  for (size_t i = 0; i < rEvent.times.size(); ++i)
    vecLines.push_back("Time[" + IntText(i + 1) +
                       "] = " + IntText(rEvent.times[i].start) + ", " +
                       IntText(rEvent.times[i].end));
  for (size_t i = 0; i < rEvent.items.size(); ++i) {
    const DropItem &kItem = rEvent.items[i];
    vecLines.push_back("Item[" + IntText(i + 1) + "] = " + kItem.item + ", " +
                       IntText(kItem.perDay) + ", " + IntText(kItem.maxCount) +
                       ", " + IntText(kItem.minLevel) + ", " +
                       IntText(kItem.maxLevel));
  }
  if (rEvent.expFactor != 1.0)
    vecLines.push_back("ExpFactor = " + NumberText(rEvent.expFactor, false));
  if (rEvent.itemDropRate != 1.0)
    vecLines.push_back("ItemDropRate = " +
                       NumberText(rEvent.itemDropRate, false));
  if (rEvent.pieceItemDropRate != 1.0)
    vecLines.push_back("fPieceItemDropRate = " +
                       NumberText(rEvent.pieceItemDropRate, false));
  if (rEvent.goldDropFactor != 1.0)
    vecLines.push_back("fGoldDropFactor = " +
                       NumberText(rEvent.goldDropFactor, false));
  if (rEvent.attackPower != 0)
    vecLines.push_back("nAttackPower = " + IntText(rEvent.attackPower));
  if (rEvent.defensePower != 0)
    vecLines.push_back("nDefensePower = " + IntText(rEvent.defensePower));
  if (rEvent.couponMs != 0) {
    if (rEvent.couponMs < 60000)
      vecLines.push_back("nCouponEventTime = " +
                         NumberText(rEvent.couponMs / 1000.0, true) + "Sec");
    else
      vecLines.push_back("nCouponEventTime = " +
                         NumberText(rEvent.couponMs / 60000.0, true) + "Min");
  }
  for (size_t i = 0; i < rEvent.gifts.size(); ++i) {
    const Gift &kGift = rEvent.gifts[i];
    vecLines.push_back("Gift[" + IntText(i + 1) +
                       "] = " + IntText(kGift.level) + ", " + kGift.account +
                       ", " + kGift.item + ", " + IntText(kGift.count));
  }
  if (rEvent.cheerExpFactor != 1.0)
    vecLines.push_back("fCheerExpFactor = " +
                       NumberText(rEvent.cheerExpFactor, false));
  for (size_t i = 0; i < rEvent.keepConnects.size(); ++i) {
    const KeepConnect &kKeep = rEvent.keepConnects[i];
    vecLines.push_back("tKeepConnectTime[" + IntText(i + 1) +
                       "] = tKeepConnectTime = " +
                       NumberText(kKeep.ms / 60000.0, true) + "Min");
    vecLines.push_back("tKeepConnectItem[" + IntText(i + 1) +
                       "] = " + kKeep.item + ", " + IntText(kKeep.count));
  }
  if (rEvent.shopBuyFactor != 1.0)
    vecLines.push_back("fShopBuyFactor = " +
                       NumberText(rEvent.shopBuyFactor, false));
  if (rEvent.shopSellFactor != 1.0)
    vecLines.push_back("fShopSellFactor = " +
                       NumberText(rEvent.shopSellFactor, false));
  for (size_t i = 0; i < rEvent.troupeExps.size(); ++i)
    vecLines.push_back("TroupeExpUpEvent[" + IntText(i + 1) +
                       "] = " + IntText(rEvent.troupeExps[i].members) + ", " +
                       NumberText(rEvent.troupeExps[i].factor, false));
  return vecLines;
}
