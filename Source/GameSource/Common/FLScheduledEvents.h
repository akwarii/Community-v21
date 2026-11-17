#pragma once

#include <ctime>
#include <functional>
#include <string>
#include <utility>
#include <vector>

// The scheduled events (Event/ScheduledEvents.toml) and the automatic notices
// (Event/Notices.toml). They were the Lua scripts Lua/Event.lua and
// Lua/Func/EventFunc.lua; this class gives the answers their functions gave
// (GetEventState, IsNoticeTime, GetExpFactor, GetItem, GetLevelUpGift, ...).
// CScheduledEventMng (ScheduledEventMng.cpp) asks it and does the game side (the proxy of the
// world server, drops, gifts, spawns, mails, packets).
//
// An event is numbered from 1 in file order. Its state (0 or 1) is set by
// UpdateStates on the database server and sent to the world servers, which
// set it with SetState. Every check that depends on the time takes the time,
// so a test can pass any time.
class FLScheduledEvents {
public:
  struct TimeWindow {
    long long start = 0; // local time as the number YYYYMMDDHHMM
    long long end = 0;
  };
  struct DropItem {
    std::string item; // the II_ name
    unsigned int itemId = 0;
    int perDay = 0;   // drops a day, shared over the hours by the hour weights
    int maxCount = 0; // a drop gives 1 ... maxCount items
    int minLevel = 0; // monster levels that drop it
    int maxLevel = 0;
    double interval[24] = {}; // milliseconds between two drops, per hour
    double timeOut = 0;       // tick of the next possible drop
    int skip = 0;             // drops still to skip after a drop of n items
  };
  struct Gift {
    int level = 0;
    std::string account; // "all", or a part of the account name
    std::string item;
    unsigned int itemId = 0;
    int count = 0;
    int flag = 0; // 0 or 2 (bound)
    int legendClass = 0;
    int job = 0; // JOB_ALL: every job
  };
  struct Spawn {
    int type = 0; // OT_ITEM or OT_MOVER
    std::string id;
    unsigned int objId = 0;
    int perDay = 0;
    int flag = 0; // item: 0 or 2 (bound); monster: 1 = aggressive
  };
  struct KeepConnect {
    unsigned int ms = 0; // play time
    std::string item;
    unsigned int itemId = 0;
    int count = 0;
    int flag = 0;
  };
  struct TroupeExp {
    int members = 0;
    double factor = 1.0;
  };
  struct DailyKeepConnect {
    int weekday = 0; // 0 = Sunday
    unsigned int ms = 0;
    std::string item;
    unsigned int itemId = 0;
    int minCount = 0;
    int maxCount = 0;
    int flag = 0;
  };
  struct Event {
    std::string title;
    int state = 0;
    std::vector<TimeWindow> times;
    std::vector<DropItem> items;
    double expFactor = 1.0;
    double itemDropRate = 1.0;
    double pieceItemDropRate = 1.0;
    double goldDropFactor = 1.0;
    int attackPower = 0;
    int defensePower = 0;
    unsigned int couponMs = 0;
    std::vector<Gift> gifts;
    double cheerExpFactor = 1.0;
    std::vector<Spawn> spawns;
    std::vector<KeepConnect> keepConnects;
    double weatherExpFactor = 1.0;
    std::string weatherTitle;
    double shopBuyFactor = 1.0;
    double shopSellFactor = 1.0;
    std::vector<TroupeExp> troupeExps;
    std::vector<DailyKeepConnect> dailyKeepConnects;
  };
  struct Notice {
    int weekday = 0; // next showing: weekday (0 = Sunday), hour, minute
    int hour = 0;
    int minute = 0;
    int intervalMinutes = 0;
    int count = 0; // showings left
    std::vector<std::string> messages;
  };

  // Reads the events and the 24 hour weights of the drops (hour_weights of
  // szHourWeightsFile). Every state starts at 0. False (logged) when a file
  // is wrong; the events are then empty.
  bool LoadEvents(const char *szFile, const char *szHourWeightsFile);
  // Reads the notices; an ANY day becomes today, or tomorrow when the time
  // is not later than tNow.
  bool LoadNotices(const char *szFile, time_t tNow);
  void Clear();

  const std::vector<Event> &Events() const { return m_vecEvents; }
  const std::vector<Notice> &Notices() const { return m_vecNotices; }
  const Event *Find(int nId) const;
  bool NoticesEnabled() const { return m_bNotices; }
  bool VietnamPlayTimeLimit() const { return m_bVietnamPlayTimeLimit; }

  // Database server: applies the time windows to the states, as the Lua did
  // (window by window in file order: a window that has begun switches the
  // event on while it runs and off once it has ended, so a later ended window
  // wins over an earlier running one). Returns the events whose state
  // changed: (id, state).
  std::vector<std::pair<int, int>> UpdateStates(time_t tNow);
  // Database server: the first notice (file order) due at this minute counts
  // down, moves its next showing interval minutes after tNow and is the one
  // NoticeMessages returns.
  bool IsNoticeTime(time_t tNow);
  const std::vector<std::string> &NoticeMessages() const;

  // World server: the state from the database server; false when there is
  // no such event.
  bool SetState(int nId, int nState);

  // The running events (state 1), in file order.
  std::vector<int> ActiveEvents() const;
  // Products of the factors (sums of the powers) of the running events.
  double ExpFactor() const;
  double ItemDropRate() const;
  double PieceItemDropRate() const;
  double GoldDropFactor() const;
  double CheerExpFactor() const;
  double WeatherExpFactor() const;
  double ShopBuyFactor() const;
  double ShopSellFactor() const;
  int AttackPower() const;
  int DefensePower() const;
  // The first running event's coupon time / keep-connect time that is not 0.
  unsigned int CouponMs() const;
  unsigned int KeepConnectMs() const;
  // The title of the first running event with a weather factor above 1.
  std::string WeatherTitle() const;

  // The drop items of the running events for a monster of nLevel at the
  // tick dwTick in the hour nHour (0 ... 23). fnRandom( n ) returns 0 ... n;
  // it is called once for every drop item of every running event. A drop of
  // n items makes the item skip its next n - 1 drop times.
  std::vector<std::pair<const DropItem *, int>>
  DropItems(double dTick, int nLevel, int nHour,
            const std::function<int(int)> &fnRandom);

  std::vector<const Gift *> LevelUpGifts(int nLevel, const char *szAccount,
                                         int nLegendClass, int nJob) const;
  std::vector<const KeepConnect *> KeepConnectItems() const;
  std::vector<const TroupeExp *> TroupeExps() const;
  std::vector<const DailyKeepConnect *> DailyKeepConnects() const;

  // The texts of the GM commands /EventList and /EventInfo.
  std::vector<std::string> EventListText() const;
  std::vector<std::string> EventInfoText(int nId) const;

private:
  std::vector<Event> m_vecEvents;
  std::vector<Notice> m_vecNotices;
  bool m_bNotices = false;
  bool m_bVietnamPlayTimeLimit = false;
  int m_nLastNotice = -1;
};
