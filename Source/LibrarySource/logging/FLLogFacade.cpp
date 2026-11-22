// The log facade on spdlog (ThirdParty/spdlog, header-only; only this file
// includes it). See FLLogFacade.h for the behaviour.

// the game sources are not UTF-8: the bundled fmt must not require /utf-8
#define FMT_UNICODE 0
// the level names of the log lines; spdlog's trace < debug order holds the old
// FLLOG_DEBUG < FLLOG_TRACE order, so FLLOG_DEBUG is spdlog trace and
// FLLOG_TRACE is spdlog debug
#define SPDLOG_LEVEL_NAMES                                                     \
  {spdlog::string_view_t("DEBUG", 5), spdlog::string_view_t("TRACE", 5),       \
   spdlog::string_view_t("INFO", 4),  spdlog::string_view_t("WARNING", 7),     \
   spdlog::string_view_t("ERROR", 5), spdlog::string_view_t("FAULT", 5),       \
   spdlog::string_view_t("OFF", 3)}

#include "FLLogFacade.h"
#include "FLLogPublisher.h"
#include "../common/FLStringFunction.h"
#include "../network/FLNetworkLogAdapter.h"

#include <spdlog/details/file_helper.h>
#include <spdlog/details/periodic_worker.h>
#include <spdlog/logger.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/dist_sink.h>
#ifdef _DEBUG
#include <spdlog/sinks/msvc_sink.h>
#endif

#include <algorithm>
#include <cctype>
#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

static_assert(sizeof(TCHAR) == 1,
              "the logging library is built with the multi-byte character set");

namespace {

const char *const kPattern = "[%Y-%m-%d %H:%M:%S] (%l) %!(%#): %v";
const size_t kMaxFileSize = 100 * 1024 * 1024;

spdlog::level::level_enum ToSpd(int nLevel) {
  switch (nLevel) {
  case FLLOG_ALL:
  case FLLOG_DEBUG:
    return spdlog::level::trace;
  case FLLOG_TRACE:
    return spdlog::level::debug;
  case FLLOG_INFO:
    return spdlog::level::info;
  case FLLOG_WARNING:
    return spdlog::level::warn;
  case FLLOG_ERROR:
    return spdlog::level::err;
  case FLLOG_FAULT:
    return spdlog::level::critical;
  default:
    return spdlog::level::off;
  }
}

int FromSpd(spdlog::level::level_enum eLevel) {
  switch (eLevel) {
  case spdlog::level::trace:
    return FLLOG_DEBUG;
  case spdlog::level::debug:
    return FLLOG_TRACE;
  case spdlog::level::info:
    return FLLOG_INFO;
  case spdlog::level::warn:
    return FLLOG_WARNING;
  case spdlog::level::err:
    return FLLOG_ERROR;
  case spdlog::level::critical:
    return FLLOG_FAULT;
  default:
    return FLLOG_NONE;
  }
}

std::string LogFolder() {
  char szPath[MAX_PATH] = {0};
  ::GetModuleFileNameA(NULL, szPath, MAX_PATH);
  std::string strFolder = szPath;
  const size_t nSlash = strFolder.find_last_of("\\/");
  strFolder.erase(nSlash == std::string::npos ? 0 : nSlash + 1);
  return strFolder + "Log";
}

std::string Lower(std::string str) {
  std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return str;
}

// <folder>/<name>_<YYYY-MM-DD>_<HH-MM-SS>.log, opened at the first line; a new
// file (new time stamp, "(n)" when that name is taken) after kMaxFileSize.
class FileSink final : public spdlog::sinks::base_sink<std::mutex> {
public:
  FileSink(std::string strFolder, std::string strName)
      : m_strFolder(std::move(strFolder)), m_strName(std::move(strName)) {}

protected:
  void sink_it_(const spdlog::details::log_msg &msg) override {
    if (m_bOpened == false || m_kFile.size() >= kMaxFileSize) {
      if (OpenNewFile() == false)
        return;
    }
    spdlog::memory_buf_t kBuffer;
    formatter_->format(msg, kBuffer);
    m_kFile.write(kBuffer);
  }

  void flush_() override {
    if (m_bOpened)
      m_kFile.flush();
  }

private:
  bool OpenNewFile() {
    const std::string strOld = m_bOpened ? m_kFile.filename() : std::string();
    m_kFile.close();
    m_bOpened = false;
    ::CreateDirectoryA(m_strFolder.c_str(), NULL);

    SYSTEMTIME tNow;
    ::GetLocalTime(&tNow);
    char szStamp[64] = {0};
    FLSPrintf(szStamp, _countof(szStamp), "%04d-%02d-%02d_%02d-%02d-%02d",
              tNow.wYear, tNow.wMonth, tNow.wDay, tNow.wHour, tNow.wMinute,
              tNow.wSecond);
    const std::string strBase = m_strFolder + "/" + m_strName + "_" + szStamp;
    for (unsigned int nTry = 0; nTry < 1000; ++nTry) {
      const std::string strFile =
          nTry == 0 ? strBase + ".log"
                    : strBase + "(" + std::to_string(nTry) + ").log";
      if (strFile == strOld)
        continue; // the full file was opened in this same second
      try {
        m_kFile.open(strFile, false);
        m_bOpened = true;
        return true;
      } catch (const spdlog::spdlog_ex &) {
        // in use or not writable: try the next name
      }
    }
    return false;
  }

  std::string m_strFolder;
  std::string m_strName;
  spdlog::details::file_helper m_kFile;
  bool m_bOpened = false;
};

// Hands the lines to an FLLogPublisher (the log window).
class PublisherSink final : public spdlog::sinks::base_sink<std::mutex> {
public:
  explicit PublisherSink(FLLogPublisher *pPublisher)
      : m_pPublisher(pPublisher) {}
  FLLogPublisher *Publisher() const { return m_pPublisher; }

protected:
  void sink_it_(const spdlog::details::log_msg &msg) override {
    const std::string strText(msg.payload.data(), msg.payload.size());

    FLLogEvent kEvent;
    kEvent.nLevel = FromSpd(msg.level);
    kEvent.szFunction = msg.source.funcname ? msg.source.funcname : "";
    kEvent.szFile = msg.source.filename ? msg.source.filename : "";
    kEvent.nLine = msg.source.line;
    kEvent.szText = strText.c_str();

    const time_t tTime = std::chrono::system_clock::to_time_t(msg.time);
    tm kLocal = {};
    ::localtime_s(&kLocal, &tTime);
    kEvent.tTime = SYSTEMTIME{};
    kEvent.tTime.wYear = static_cast<WORD>(kLocal.tm_year + 1900);
    kEvent.tTime.wMonth = static_cast<WORD>(kLocal.tm_mon + 1);
    kEvent.tTime.wDay = static_cast<WORD>(kLocal.tm_mday);
    kEvent.tTime.wHour = static_cast<WORD>(kLocal.tm_hour);
    kEvent.tTime.wMinute = static_cast<WORD>(kLocal.tm_min);
    kEvent.tTime.wSecond = static_cast<WORD>(kLocal.tm_sec);

    m_pPublisher->Publish(&kEvent);
  }

  void flush_() override {}

private:
  FLLogPublisher *m_pPublisher;
};

struct Log {
  std::string strName; // as first given (the network log keeps a pointer)
  int nLevel = FLLOG_ALL;
  std::shared_ptr<spdlog::sinks::dist_sink_mt> pPublishers;
  std::vector<std::pair<FLLogPublisher *, spdlog::sink_ptr>> vecPublishers;
  std::shared_ptr<spdlog::logger> pLogger;
};

} // namespace

struct FLLogFacade::Impl {
  std::mutex kLock; // guards mapLogs (not the logging itself)
  std::map<std::string, std::unique_ptr<Log>> mapLogs; // key: lower case name
  std::string strFolder = LogFolder();
  std::unique_ptr<spdlog::details::periodic_worker> pFlusher;

  Log *Find(const char *szName, bool bCreate) {
    const std::string strKey = Lower(szName);
    std::lock_guard<std::mutex> kGuard(kLock);
    auto it = mapLogs.find(strKey);
    if (it != mapLogs.end())
      return it->second.get();
    if (bCreate == false)
      return NULL;

    auto pLog = std::make_unique<Log>();
    pLog->strName = szName;
    pLog->pPublishers = std::make_shared<spdlog::sinks::dist_sink_mt>();
    std::vector<spdlog::sink_ptr> vecSinks;
    vecSinks.push_back(std::make_shared<FileSink>(strFolder, szName));
    vecSinks.push_back(pLog->pPublishers);
#ifdef _DEBUG
    vecSinks.push_back(std::make_shared<spdlog::sinks::msvc_sink_mt>());
#endif
    pLog->pLogger = std::make_shared<spdlog::logger>(szName, vecSinks.begin(),
                                                     vecSinks.end());
    pLog->pLogger->set_formatter(std::make_unique<spdlog::pattern_formatter>(
        kPattern, spdlog::pattern_time_type::local));
#ifdef _DEBUG
    pLog->nLevel = FLLOG_ALL;
#else
    pLog->nLevel = FLLOG_INFO;
#endif
    pLog->pLogger->set_level(ToSpd(pLog->nLevel));
    pLog->pLogger->flush_on(spdlog::level::warn);

    Log *pResult = pLog.get();
    mapLogs.emplace(strKey, std::move(pLog));
    return pResult;
  }

  void FlushAll() {
    std::lock_guard<std::mutex> kGuard(kLock);
    for (auto &kEntry : mapLogs)
      kEntry.second->pLogger->flush();
  }
};

FLLogFacade *FLLogFacade::GetInstance() {
  static FLLogFacade cLogFacade;
  return &cLogFacade;
}

FLLogFacade::FLLogFacade() : m_pImpl(new Impl) {
  Impl *pImpl = m_pImpl;
  m_pImpl->pFlusher = std::make_unique<spdlog::details::periodic_worker>(
      [pImpl]() { pImpl->FlushAll(); }, std::chrono::seconds(1));
}

FLLogFacade::~FLLogFacade() {
  SetNetworkLogName(NULL);
  m_pImpl->pFlusher.reset();
  m_pImpl->FlushAll();
  delete m_pImpl;
  m_pImpl = NULL;
}

bool FLLogFacade::AddNetworkLog(const TCHAR *szName) {
  if (szName == NULL)
    return false;
  Log *pLog = m_pImpl->Find(szName, true);
  SetNetworkLogName(pLog->strName.c_str());
  return true;
}

bool FLLogFacade::Add(const TCHAR *szName) {
  return szName != NULL && m_pImpl->Find(szName, true) != NULL;
}

void FLLogFacade::AddPublisher(const TCHAR *szName,
                               FLLogPublisher *pPublisher) {
  if (szName == NULL || pPublisher == NULL)
    return;
  Log *pLog = m_pImpl->Find(szName, true);
  auto pSink = std::make_shared<PublisherSink>(pPublisher);
  {
    std::lock_guard<std::mutex> kGuard(m_pImpl->kLock);
    pLog->vecPublishers.emplace_back(pPublisher, pSink);
  }
  pLog->pPublishers->add_sink(pSink);
}

void FLLogFacade::DeletePublisher(const TCHAR *szName,
                                  FLLogPublisher *pPublisher) {
  if (szName == NULL || pPublisher == NULL)
    return;
  Log *pLog = m_pImpl->Find(szName, false);
  if (pLog == NULL)
    return;
  std::vector<spdlog::sink_ptr> vecRemove;
  {
    std::lock_guard<std::mutex> kGuard(m_pImpl->kLock);
    auto &vec = pLog->vecPublishers;
    for (auto it = vec.begin(); it != vec.end();) {
      if (it->first == pPublisher) {
        vecRemove.push_back(it->second);
        it = vec.erase(it);
      } else {
        ++it;
      }
    }
  }
  // dist_sink removes under its own lock: no line reaches the publisher after
  for (const auto &pSink : vecRemove)
    pLog->pPublishers->remove_sink(pSink);
}

int FLLogFacade::ChangeLevel(const TCHAR *szName, int nLevel) {
  if (szName == NULL)
    return FLLOG_ALL;
  Log *pLog = m_pImpl->Find(szName, true);
  const int nOld = pLog->nLevel;
  pLog->nLevel = nLevel;
  pLog->pLogger->set_level(ToSpd(nLevel));
  return nOld;
}

void FLLogFacade::Push(const TCHAR *szName, int nLevel,
                       const TCHAR *szFunction, const TCHAR *szFile, int nLine,
                       const TCHAR *szFormat, ...) {
  va_list args;
  va_start(args, szFormat);
  PushV(szName, nLevel, szFunction, szFile, nLine, szFormat, args);
  va_end(args);
}

void FLLogFacade::PushV(const TCHAR *szName, int nLevel,
                        const TCHAR *szFunction, const TCHAR *szFile,
                        int nLine, const TCHAR *szFormat, va_list args) {
  if (szName == NULL || szFormat == NULL)
    return;
  Log *pLog = m_pImpl->Find(szName, true);
  const spdlog::level::level_enum eLevel = ToSpd(nLevel);
  if (pLog->pLogger->should_log(eLevel) == false)
    return; // no formatting for a filtered line

  char szText[FLLOG_MAX_LOG_STRING] = {0};
  FLVSPrintf(szText, _countof(szText), szFormat, args);
  pLog->pLogger->log(spdlog::source_loc(szFile, nLine, szFunction), eLevel,
                     spdlog::string_view_t(szText));
}

void FLLogFacade::Flush() { m_pImpl->FlushAll(); }
