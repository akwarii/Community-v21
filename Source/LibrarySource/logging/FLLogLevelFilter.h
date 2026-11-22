#ifndef __FLLOGLEVELFILTER_H__
#define __FLLOGLEVELFILTER_H__

#include "FLLogCommon.h"
#include "FLLogEvent.h"

// Passes the lines of a level (FLLOG_*) and above.
class FLLogLevelFilter {
public:
  FLLogLevelFilter() : m_nLevel(FLLOG_ALL) {}

  // returns the previous level
  int SetLevel(int nLevel) {
    const int nOldLevel = m_nLevel;
    m_nLevel = nLevel;
    return nOldLevel;
  }

  bool IsPublish(const FLLogEvent *pEvent) const {
    return pEvent != NULL && pEvent->nLevel >= m_nLevel;
  }

private:
  int m_nLevel;
};

#endif
