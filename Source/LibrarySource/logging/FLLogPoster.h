#ifndef __FLLOGPOSTER_H__
#define __FLLOGPOSTER_H__

#include "FLLogCommon.h"

// FLERROR_LOG( PROGRAM_NAME, _T( "format %d" ), n ) expands to a poster that
// knows the level and the place in the source, called with the log name and a
// printf format.
class FLLogPoster {
public:
  FLLogPoster(int nLevel, const TCHAR *szFunction, const TCHAR *szFile,
              int nLine);
  void operator()(const TCHAR *szName, const TCHAR *szFormat, ...);

private:
  int m_nLevel;
  const TCHAR *m_szFunction;
  const TCHAR *m_szFile;
  int m_nLine;
};

void NOOP_FUNC(...); // the disabled FLTRACE_LOG/FLDEBUG_LOG (no C4100 warning)

#endif
