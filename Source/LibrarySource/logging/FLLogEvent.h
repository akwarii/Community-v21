#ifndef __FLLOGEVENT_H__
#define __FLLOGEVENT_H__

#include "FLLogCommon.h"

// One log line as a publisher (the log window) sees it. The strings live only
// for the call of FLLogPublisher::Publish: copy what you keep.
struct FLLogEvent {
  int nLevel;                // FLLOG_*
  const TCHAR *szFunction;   // may be empty
  const TCHAR *szFile;       // may be empty
  int nLine;
  SYSTEMTIME tTime;          // local time
  const TCHAR *szText;
};

#endif
