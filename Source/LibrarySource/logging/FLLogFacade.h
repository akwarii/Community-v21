#ifndef __FLLOGFACADE_H__
#define __FLLOGFACADE_H__

#include "FLLogCommon.h"
#include "FLLogPoster.h"

// The logs of the servers and the client, written by spdlog (ThirdParty/spdlog).
// Each log has a name (PROGRAM_NAME, the network log ...) and its own file in
// the Log folder next to the program: <Name>_<YYYY-MM-DD>_<HH-MM-SS>.log, opened
// at its first line, continued in a new file every 100 MB. A line reads
//   [2026-11-17 11:11:44] (ERROR) CModelObject::LoadBone(528): text
// (scripts/dev/compare-errors.ps1 reads that format). Release builds keep INFO
// and above, debug builds everything; debug builds also copy each line to the
// debugger output. Lines of level WARNING and above are flushed at once, the
// others within a second, so a crash loses at most a second of INFO lines.

class FLLogPublisher;

class FLLogFacade {
public:
  static FLLogFacade *GetInstance();

  bool AddNetworkLog(const TCHAR *szName);
  bool Add(const TCHAR *szName);
  // a publisher also receives every line of that log (the log window of the
  // client and the world server); it must be deleted before it is destroyed
  void AddPublisher(const TCHAR *szName, FLLogPublisher *pPublisher);
  void DeletePublisher(const TCHAR *szName, FLLogPublisher *pPublisher);
  // returns the previous level (FLLOG_*)
  int ChangeLevel(const TCHAR *szName, int nLevel);
  void Push(const TCHAR *szName, int nLevel, const TCHAR *szFunction,
            const TCHAR *szFile, int nLine, const TCHAR *szFormat, ...);
  void PushV(const TCHAR *szName, int nLevel, const TCHAR *szFunction,
             const TCHAR *szFile, int nLine, const TCHAR *szFormat,
             va_list args);
  // writes everything still buffered (before a crash dump, at shutdown)
  void Flush();

  FLLogFacade(const FLLogFacade &) = delete;
  FLLogFacade &operator=(const FLLogFacade &) = delete;

private:
  FLLogFacade();
  ~FLLogFacade();

  struct Impl;
  Impl *m_pImpl;
};

#define g_cLogFacade FLLogFacade::GetInstance()

#ifdef __FLLOG_NOT_LOGGING
#define FLLOG_ADD(szName) __noop
#define FLLOG_ADD_NETWORK(szName) __noop
#define FLLOG_ADD_PUBLISHER(szName, pPublisher) __noop
#define FLLOG_DEL_PUBLISHER(szName, pPublisher) __noop
#define FLLOG_LEVEL(szName, nLevel) __noop
#define FLLOG_FLUSH() __noop
#define FLLOG_IMPL(nLevel, szFunction, szFile, nLine) __noop
#define FLLOG(nLevel) __noop
#else
#define FLLOG_ADD(szName) g_cLogFacade->Add(szName)
#define FLLOG_ADD_NETWORK(szName) g_cLogFacade->AddNetworkLog(szName)
#define FLLOG_ADD_PUBLISHER(szName, pPublisher)                                \
  g_cLogFacade->AddPublisher(szName, pPublisher)
#define FLLOG_DEL_PUBLISHER(szName, pPublisher)                                \
  g_cLogFacade->DeletePublisher(szName, pPublisher)
#define FLLOG_LEVEL(szName, nLevel) g_cLogFacade->ChangeLevel(szName, nLevel)
#define FLLOG_FLUSH() g_cLogFacade->Flush()
#define FLLOG_IMPL(nLevel, szFunction, szFile, nLine)                          \
  FLLogPoster(nLevel, szFunction, szFile, nLine)
#define FLLOG(nLevel)                                                          \
  FLLOG_IMPL(nLevel, _T(__FUNCTION__), _T(__FILE__), __LINE__)
#endif

#ifdef __FLLOG_EXCLUDE_DEBUG_TRACE
#define FLDEBUG_LOG NOOP_FUNC
#define FLTRACE_LOG NOOP_FUNC
#else
#define FLDEBUG_LOG FLLOG(FLLOG_DEBUG)
#define FLTRACE_LOG FLLOG(FLLOG_TRACE)
#endif

#define FLINFO_LOG FLLOG(FLLOG_INFO)
#define FLWARNING_LOG FLLOG(FLLOG_WARNING)
#define FLERROR_LOG FLLOG(FLLOG_ERROR)
#define FLFAULT_LOG FLLOG(FLLOG_FAULT)

#define FLERROR_ASSERT_LOG(obj, ...)                                           \
  if (NULL == obj) {                                                           \
    FLERROR_LOG(PROGRAM_NAME, ##__VA_ARGS__);                                  \
    FLASSERT(obj);                                                             \
    return;                                                                    \
  }

#define FLERROR_ASSERT_LOG_RETURN_VOID(obj, ...)                               \
  if (NULL == obj) {                                                           \
    FLERROR_LOG(PROGRAM_NAME, ##__VA_ARGS__);                                  \
    FLASSERT(obj);                                                             \
    return;                                                                    \
  }

#define FLERROR_ASSERT_LOG_RETURN(obj, return_value, ...)                      \
  if (NULL == obj) {                                                           \
    FLERROR_LOG(PROGRAM_NAME, ##__VA_ARGS__);                                  \
    FLASSERT(obj);                                                             \
    return return_value;                                                       \
  }

#define FLERROR_ASSERT_LOG_DO(obj, do_type, ...)                               \
  if (NULL == obj) {                                                           \
    FLERROR_LOG(PROGRAM_NAME, ##__VA_ARGS__);                                  \
    FLASSERT(obj);                                                             \
    do_type;                                                                   \
  }

#endif
