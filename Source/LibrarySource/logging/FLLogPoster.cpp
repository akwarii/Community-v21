#include "FLLogPoster.h"
#include "FLLogFacade.h"

FLLogPoster::FLLogPoster(int nLevel, const TCHAR *szFunction,
                         const TCHAR *szFile, int nLine)
    : m_nLevel(nLevel), m_szFunction(szFunction), m_szFile(szFile),
      m_nLine(nLine) {}

void FLLogPoster::operator()(const TCHAR *szName, const TCHAR *szFormat, ...) {
  if (szName == NULL || szFormat == NULL)
    return;

  va_list args;
  va_start(args, szFormat);
  g_cLogFacade->PushV(szName, m_nLevel, m_szFunction, m_szFile, m_nLine,
                      szFormat, args);
  va_end(args);
}

void NOOP_FUNC(...) {}
