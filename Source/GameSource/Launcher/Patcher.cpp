#include "Patcher.h"

#include <windows.h>

#include <bcrypt.h>
#include <shlobj.h>
#include <winhttp.h>

#include <cstdio>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "bcrypt.lib")

namespace {

const wchar_t kUserAgent[] = L"FlyffLauncher/1.0";
const wchar_t kStateFile[] = L"launcher.state";
const wchar_t kOldExeSuffix[] = L".old.exe";
const int kRetries = 3;
const size_t kConnections = 4; // parallel downloads

std::wstring LastError(const wchar_t *what) {
  DWORD code = GetLastError();
  wchar_t *text = nullptr;
  HMODULE module = GetModuleHandleW(L"winhttp.dll");
  DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                FORMAT_MESSAGE_IGNORE_INSERTS;
  if (code >= 12000 && code < 12200 && module)
    flags |= FORMAT_MESSAGE_FROM_HMODULE;
  std::wstring message =
      std::wstring(what) + L" (error " + std::to_wstring(code) + L")";
  if (FormatMessageW(flags, module, code, 0, reinterpret_cast<wchar_t *>(&text),
                     0, nullptr) &&
      text) {
    std::wstring detail = text;
    LocalFree(text);
    while (!detail.empty() && (detail.back() == L'\n' ||
                               detail.back() == L'\r' || detail.back() == L' '))
      detail.pop_back();
    message += L": " + detail;
  }
  return message;
}

std::wstring Lower(std::wstring text) {
  CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
  return text;
}

// ---------------------------------------------------------------------------------------------------------
// HTTP

struct InternetHandle {
  HINTERNET handle = nullptr;
  explicit InternetHandle(HINTERNET h = nullptr) : handle(h) {}
  ~InternetHandle() {
    if (handle)
      WinHttpCloseHandle(handle);
  }
  InternetHandle(const InternetHandle &) = delete;
  InternetHandle &operator=(const InternetHandle &) = delete;
};

class HttpClient {
public:
  HttpClient() {
    session_.handle =
        WinHttpOpen(kUserAgent, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                    WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session_.handle) // before Windows 8.1
      session_.handle =
          WinHttpOpen(kUserAgent, WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (session_.handle) {
      WinHttpSetTimeouts(session_.handle, 15000, 15000, 30000, 60000);
      DWORD decompression =
          WINHTTP_DECOMPRESSION_FLAG_ALL; // gzip/deflate when the host
                                          // compresses
      WinHttpSetOption(session_.handle, WINHTTP_OPTION_DECOMPRESSION,
                       &decompression, sizeof(decompression));
    }
  }

  // GET url (from byte offset when > 0); every block of the body goes to sink
  // (return false to abort).
  bool Get(const std::string &url, uint64_t offset,
           const std::function<bool(const char *, DWORD)> &sink, DWORD &status,
           std::wstring &error) {
    status = 0;
    if (!session_.handle) {
      error = LastError(L"WinHTTP could not start");
      return false;
    }
    std::wstring wideUrl = Widen(url);
    URL_COMPONENTS parts = {sizeof(parts)};
    wchar_t host[256] = {}, path[4096] = {};
    parts.lpszHostName = host;
    parts.dwHostNameLength = static_cast<DWORD>(std::size(host));
    parts.lpszUrlPath = path;
    parts.dwUrlPathLength = static_cast<DWORD>(std::size(path));
    wchar_t extra[2048] = {};
    parts.lpszExtraInfo = extra;
    parts.dwExtraInfoLength = static_cast<DWORD>(std::size(extra));
    if (!WinHttpCrackUrl(wideUrl.c_str(), 0, 0, &parts)) {
      error = L"bad URL " + wideUrl;
      return false;
    }
    InternetHandle connection(
        WinHttpConnect(session_.handle, host, parts.nPort, 0));
    if (!connection.handle) {
      error = LastError((L"cannot connect to " + std::wstring(host)).c_str());
      return false;
    }
    std::wstring object = std::wstring(path) + extra;
    DWORD flags =
        parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0;
    InternetHandle request(WinHttpOpenRequest(
        connection.handle, L"GET", object.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, flags));
    if (!request.handle) {
      error = LastError(L"cannot open the request");
      return false;
    }
    std::wstring headers = L"Cache-Control: no-cache\r\n";
    if (offset > 0)
      headers += L"Range: bytes=" + std::to_wstring(offset) + L"-\r\n";
    if (!WinHttpSendRequest(request.handle, headers.c_str(),
                            static_cast<DWORD>(-1L), WINHTTP_NO_REQUEST_DATA, 0,
                            0, 0) ||
        !WinHttpReceiveResponse(request.handle, nullptr)) {
      error = LastError((L"download of " + wideUrl + L" failed").c_str());
      return false;
    }
    DWORD size = sizeof(status);
    WinHttpQueryHeaders(
        request.handle, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX);
    if (status != 200 && status != 206) {
      error = L"HTTP " + std::to_wstring(status) + L" for " + wideUrl;
      return false;
    }
    std::vector<char> block(64 * 1024);
    for (;;) {
      DWORD read = 0;
      if (!WinHttpReadData(request.handle, block.data(),
                           static_cast<DWORD>(block.size()), &read)) {
        error = LastError((L"download of " + wideUrl + L" broke off").c_str());
        return false;
      }
      if (read == 0)
        return true;
      if (!sink(block.data(), read)) {
        error = L"cancelled";
        return false;
      }
    }
  }

private:
  InternetHandle session_;
};

// ------------------------------------------------------------------------------------------------------
// SHA-256

class Sha256 {
public:
  Sha256() {
    BCryptCreateHash(BCRYPT_SHA256_ALG_HANDLE, &hash_, nullptr, 0, nullptr, 0,
                     0);
  }
  ~Sha256() {
    if (hash_)
      BCryptDestroyHash(hash_);
  }
  void Update(const char *data, size_t size) {
    BCryptHashData(hash_, reinterpret_cast<PUCHAR>(const_cast<char *>(data)),
                   static_cast<ULONG>(size), 0);
  }
  std::string HexDigest() {
    UCHAR digest[32] = {};
    BCryptFinishHash(hash_, digest, sizeof(digest), 0);
    static const char hex[] = "0123456789abcdef";
    std::string text;
    for (UCHAR byte : digest) {
      text += hex[byte >> 4];
      text += hex[byte & 15];
    }
    return text;
  }

private:
  BCRYPT_HASH_HANDLE hash_ = nullptr;
};

bool HashFile(const std::wstring &path, const std::atomic<bool> &cancel,
              std::string &digest) {
  HANDLE file =
      CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                  OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
  if (file == INVALID_HANDLE_VALUE)
    return false;
  Sha256 sha;
  std::vector<char> block(1024 * 1024);
  DWORD read = 0;
  bool ok = true;
  while (ReadFile(file, block.data(), static_cast<DWORD>(block.size()), &read,
                  nullptr) &&
         read > 0) {
    if (cancel) {
      ok = false;
      break;
    }
    sha.Update(block.data(), read);
  }
  CloseHandle(file);
  if (ok)
    digest = sha.HexDigest();
  return ok;
}

// --------------------------------------------------------------------------------------------
// manifest and state

struct ManifestEntry {
  std::string sha256;
  uint64_t size = 0;
  std::string path; // UTF-8, '/' separated, relative to the package root
};

bool SafeRelativePath(const std::string &path) {
  if (path.empty() || path[0] == '/' || path.find('\\') != std::string::npos ||
      path.find(':') != std::string::npos)
    return false;
  size_t start = 0;
  for (;;) {
    size_t slash = path.find('/', start);
    std::string part = path.substr(
        start, slash == std::string::npos ? std::string::npos : slash - start);
    if (part.empty() || part == "." || part == "..")
      return false;
    if (slash == std::string::npos)
      return true;
    start = slash + 1;
  }
}

bool ParseManifest(const std::string &text, std::vector<ManifestEntry> &entries,
                   std::wstring &error) {
  entries.clear();
  bool versionSeen = false;
  size_t start = 0, lineNumber = 0;
  while (start < text.size()) {
    size_t end = text.find('\n', start);
    if (end == std::string::npos)
      end = text.size();
    std::string line = text.substr(start, end - start);
    start = end + 1;
    ++lineNumber;
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    if (line.empty() || line[0] == '#')
      continue;
    std::wstring where =
        L"manifest.txt line " + std::to_wstring(lineNumber) + L": ";
    if (line.rfind("version ", 0) == 0) {
      if (std::atoi(line.c_str() + 8) != 1) {
        error = where + L"unknown format version (a newer launcher is needed)";
        return false;
      }
      versionSeen = true;
      continue;
    }
    size_t space1 = line.find(' ');
    size_t space2 = space1 == std::string::npos ? std::string::npos
                                                : line.find(' ', space1 + 1);
    if (space1 != 64 || space2 == std::string::npos) {
      error = where + L"expected <sha256> <size> <path>";
      return false;
    }
    ManifestEntry entry;
    entry.sha256 = line.substr(0, 64);
    entry.size = _strtoui64(line.c_str() + space1 + 1, nullptr, 10);
    entry.path = line.substr(space2 + 1);
    if (!SafeRelativePath(entry.path)) {
      error = where + L"unsafe path " + Widen(entry.path);
      return false;
    }
    entries.push_back(std::move(entry));
  }
  if (!versionSeen) {
    error = L"manifest.txt has no version line";
    return false;
  }
  return true;
}

// launcher.state: what the last check found for each file (size, write time,
// hash), so unchanged files are not hashed again. Lines: <size> <write time>
// <sha256> <path>.
struct StateEntry {
  uint64_t size = 0;
  uint64_t time = 0;
  std::string sha256;
};
using State =
    std::unordered_map<std::wstring, StateEntry>; // key: lower case path

State LoadState(const std::wstring &file) {
  State state;
  std::string text;
  if (!ReadWholeFile(file, text))
    return state;
  size_t start = 0;
  while (start < text.size()) {
    size_t end = text.find('\n', start);
    if (end == std::string::npos)
      end = text.size();
    std::string line = text.substr(start, end - start);
    start = end + 1;
    char sha[65] = {};
    unsigned long long size = 0, time = 0;
    int consumed = 0;
    if (sscanf_s(line.c_str(), "%llu %llu %64s %n", &size, &time, sha,
                 static_cast<unsigned>(sizeof(sha)), &consumed) == 3 &&
        consumed > 0 && static_cast<size_t>(consumed) < line.size())
      state[Lower(Widen(line.substr(consumed)))] = {size, time, sha};
  }
  return state;
}

void SaveState(const std::wstring &file, const State &state,
               const std::vector<ManifestEntry> &entries) {
  std::string text;
  for (const ManifestEntry &entry : entries) {
    auto found = state.find(Lower(Widen(entry.path)));
    if (found == state.end())
      continue;
    text += std::to_string(found->second.size) + ' ' +
            std::to_string(found->second.time) + ' ' + found->second.sha256 +
            ' ' + entry.path + '\n';
  }
  std::wstring temp = file + L".tmp";
  FILE *out = nullptr;
  if (_wfopen_s(&out, temp.c_str(), L"wb") != 0 || !out)
    return;
  fwrite(text.data(), 1, text.size(), out);
  fclose(out);
  MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING);
}

bool FileSizeAndTime(const std::wstring &path, uint64_t &size, uint64_t &time) {
  WIN32_FILE_ATTRIBUTE_DATA data;
  if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data) ||
      (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
    return false;
  size = (static_cast<uint64_t>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
  time = (static_cast<uint64_t>(data.ftLastWriteTime.dwHighDateTime) << 32) |
         data.ftLastWriteTime.dwLowDateTime;
  return true;
}

std::string EncodeUrlPath(const std::string &path) {
  static const char hex[] = "0123456789ABCDEF";
  std::string encoded;
  for (unsigned char c : path) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
        c == '/') {
      encoded += static_cast<char>(c);
    } else {
      encoded += '%';
      encoded += hex[c >> 4];
      encoded += hex[c & 15];
    }
  }
  return encoded;
}

std::wstring LocalPath(const std::wstring &root, const std::string &path) {
  return JoinPath(root, Widen(path));
}

std::wstring FormatMegabytes(uint64_t bytes) {
  wchar_t text[64];
  swprintf_s(text, L"%.1f MB", static_cast<double>(bytes) / (1024.0 * 1024.0));
  return text;
}

// Downloads one file to <path>.part (continuing a partial one), checks size and
// hash, then replaces <path>.
bool DownloadFile(HttpClient &http, const std::string &baseUrl,
                  const ManifestEntry &entry, const std::wstring &target,
                  const std::atomic<bool> &cancel,
                  const std::function<void(uint64_t)> &progress,
                  std::wstring &error) {
  std::wstring part = target + L".part";
  size_t slash = target.find_last_of(L'\\');
  if (slash != std::wstring::npos) {
    int made =
        SHCreateDirectoryExW(nullptr, target.substr(0, slash).c_str(), nullptr);
    if (made != ERROR_SUCCESS && made != ERROR_ALREADY_EXISTS &&
        made != ERROR_FILE_EXISTS) {
      error = L"cannot create the folder of " + target;
      return false;
    }
  }
  std::string url = baseUrl + "/files/" + EncodeUrlPath(entry.path);
  for (int attempt = 1; attempt <= kRetries; ++attempt) {
    if (cancel)
      return false;
    uint64_t have = 0, ignored = 0;
    if (FileSizeAndTime(part, have, ignored) && have >= entry.size) {
      DeleteFileW(part.c_str());
      have = 0;
    }
    if (!FileSizeAndTime(part, have, ignored))
      have = 0;

    HANDLE file = CreateFileW(part.c_str(), GENERIC_WRITE, 0, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
      error = LastError((L"cannot write " + part).c_str());
      return false;
    }
    bool first = true, writeFailed = false;
    uint64_t written = have;
    DWORD status = 0;
    std::wstring httpError;
    bool ok = http.Get(
        url, have,
        [&](const char *data, DWORD size) {
          if (cancel)
            return false;
          if (first) { // 206: the host continues the part file; 200: it sends
                       // the whole file again
            first = false;
            LARGE_INTEGER position = {};
            position.QuadPart = status == 206 ? static_cast<LONGLONG>(have) : 0;
            SetFilePointerEx(file, position, nullptr, FILE_BEGIN);
            SetEndOfFile(file);
            if (status != 206)
              written = 0;
          }
          DWORD done = 0;
          if (!WriteFile(file, data, size, &done, nullptr) || done != size) {
            writeFailed = true;
            return false;
          }
          written += size;
          progress(written);
          return true;
        },
        status, httpError);
    if (ok && first) { // empty body
      LARGE_INTEGER zero = {};
      if (status != 206) {
        SetFilePointerEx(file, zero, nullptr, FILE_BEGIN);
        SetEndOfFile(file);
        written = 0;
      }
    }
    CloseHandle(file);
    if (cancel)
      return false;
    if (writeFailed) {
      error = LastError((L"cannot write " + part).c_str());
      return false;
    }
    // a connection closed early can end the body without an error: a short part
    // file is continued, not discarded
    if (ok && written < entry.size) {
      ok = false;
      httpError = L"download of " + Widen(entry.path) + L" broke off";
    }
    if (!ok) {
      error = httpError;
      continue; // keep the part file: the next attempt continues it
    }
    std::string digest;
    if (written != entry.size || !HashFile(part, cancel, digest) ||
        digest != entry.sha256) {
      DeleteFileW(part.c_str());
      error = L"bad download of " + Widen(entry.path) +
              L" (size or SHA-256 differs from the manifest)";
      continue;
    }
    SetFileAttributesW(target.c_str(), FILE_ATTRIBUTE_NORMAL);
    if (!MoveFileExW(part.c_str(), target.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
      error = LastError(
          (L"cannot replace " + target + L" (is it in use?)").c_str());
      return false;
    }
    return true;
  }
  return false;
}

} // namespace

bool HttpGetText(const std::string &url, std::string &body,
                 std::wstring &error) {
  body.clear();
  HttpClient http;
  DWORD status = 0;
  return http.Get(
      url, 0,
      [&](const char *data, DWORD size) {
        body.append(data, size);
        return body.size() < 64 * 1024 * 1024;
      },
      status, error);
}

void FinishSelfUpdate(unsigned long oldProcessId) {
  if (oldProcessId) {
    HANDLE old = OpenProcess(SYNCHRONIZE, FALSE, oldProcessId);
    if (old) {
      WaitForSingleObject(old, 10000);
      CloseHandle(old);
    }
  }
  std::wstring exe = ExePath();
  std::wstring oldExe = exe.substr(0, exe.size() - 4) + kOldExeSuffix;
  for (int i = 0;
       i < 20 && GetFileAttributesW(oldExe.c_str()) != INVALID_FILE_ATTRIBUTES;
       ++i) {
    if (DeleteFileW(oldExe.c_str()))
      break;
    Sleep(250);
  }
}

PatchResult RunPatch(const LauncherConfig &config, bool fullCheck,
                     const std::atomic<bool> &cancel,
                     const std::function<void(const PatchProgress &)> &report,
                     std::wstring &message) {
  auto say = [&](const std::wstring &status, uint64_t done,
                 uint64_t total) { // called by the download threads too
    PatchProgress progress;
    progress.status = status;
    progress.done = done;
    progress.total = total;
    report(progress);
  };

  HANDLE game = OpenMutexW(SYNCHRONIZE, FALSE, L"neuz");
  if (game) {
    CloseHandle(game);
    message = L"The game is running: close it, then press Check files.";
    return PatchResult::Failed;
  }

  say(L"Downloading the file list...", 0, 0);
  std::string text;
  std::vector<ManifestEntry> entries;
  if (!HttpGetText(config.baseUrl + "/manifest.txt", text, message) ||
      !ParseManifest(text, entries, message))
    return cancel ? PatchResult::Cancelled : PatchResult::Failed;

  std::wstring stateFile = JoinPath(config.root, kStateFile);
  State state = LoadState(stateFile);

  // the launcher first: a new one is started and patches the rest
  std::wstring selfPath = Lower(ExePath());
  const ManifestEntry *self = nullptr;
  std::vector<const ManifestEntry *> needed;
  uint64_t neededBytes = 0;
  size_t checked = 0;
  for (const ManifestEntry &entry : entries) {
    if (cancel)
      return PatchResult::Cancelled;
    ++checked;
    if (checked % 50 == 0 || checked == entries.size())
      say(L"Checking files " + std::to_wstring(checked) + L" / " +
              std::to_wstring(entries.size()),
          checked, entries.size());
    std::wstring local = LocalPath(config.root, entry.path);
    std::wstring key = Lower(Widen(entry.path));
    uint64_t size = 0, time = 0;
    bool up = false;
    if (FileSizeAndTime(local, size, time) && size == entry.size) {
      auto known = state.find(key);
      if (!fullCheck && known != state.end() && known->second.size == size &&
          known->second.time == time) {
        up = known->second.sha256 == entry.sha256;
      } else {
        std::string digest;
        if (HashFile(local, cancel, digest)) {
          state[key] = {size, time, digest};
          up = digest == entry.sha256;
        }
      }
    }
    if (up)
      continue;
    if (Lower(local) == selfPath) {
      self = &entry;
    } else {
      needed.push_back(&entry);
      neededBytes += entry.size;
    }
  }
  if (cancel)
    return PatchResult::Cancelled;

  HttpClient http;
  if (self) {
    std::wstring exe = ExePath();
    std::wstring fresh = exe.substr(0, exe.size() - 4) + L".new.exe";
    std::wstring oldExe = exe.substr(0, exe.size() - 4) + kOldExeSuffix;
    say(L"Updating the launcher...", 0, self->size);
    if (!DownloadFile(
            http, config.baseUrl, *self, fresh, cancel,
            [&](uint64_t done) {
              say(L"Updating the launcher...", done, self->size);
            },
            message))
      return cancel ? PatchResult::Cancelled : PatchResult::Failed;
    DeleteFileW(oldExe.c_str());
    // a running exe can be renamed but not overwritten
    if (!MoveFileExW(exe.c_str(), oldExe.c_str(), MOVEFILE_REPLACE_EXISTING) ||
        !MoveFileExW(fresh.c_str(), exe.c_str(), MOVEFILE_REPLACE_EXISTING)) {
      message = L"cannot replace the launcher (error " +
                std::to_wstring(GetLastError()) + L")";
      MoveFileExW(oldExe.c_str(), exe.c_str(), MOVEFILE_REPLACE_EXISTING);
      return PatchResult::Failed;
    }
    SaveState(stateFile, state, entries);
    std::wstring command =
        L"\"" + exe + L"\" --updated " + std::to_wstring(GetCurrentProcessId());
    STARTUPINFOW startup = {sizeof(startup)};
    PROCESS_INFORMATION process = {};
    if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0,
                        nullptr, config.root.c_str(), &startup, &process)) {
      message =
          L"the launcher was updated but could not restart: start it again";
      return PatchResult::Failed;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return PatchResult::SelfUpdated;
  }

  if (needed.empty()) {
    SaveState(stateFile, state, entries);
    message = L"The game is up to date.";
    return PatchResult::UpToDate;
  }

  // several connections at once: with many small files the time per request,
  // not the bandwidth, is the limit
  std::atomic<size_t> next{0}, filesDone{0};
  std::atomic<int64_t> transferred{0};
  std::atomic<bool> failed{false};
  std::atomic<uint64_t> lastReport{0};
  std::mutex shared; // state, message
  auto reportProgress = [&](const std::wstring &file, bool force) {
    uint64_t now = GetTickCount64();
    uint64_t last = lastReport;
    if (!force && now - last < 100)
      return;
    lastReport = now;
    int64_t bytes = transferred;
    say(L"Downloading " +
            std::to_wstring(filesDone + 1 > needed.size() ? needed.size()
                                                          : filesDone + 1) +
            L" / " + std::to_wstring(needed.size()) + L" (" +
            FormatMegabytes(neededBytes) + L"): " + file,
        bytes < 0 ? 0 : static_cast<uint64_t>(bytes), neededBytes);
  };
  auto downloader = [&] {
    HttpClient client;
    for (;;) {
      size_t index = next++;
      if (index >= needed.size() || cancel || failed)
        return;
      const ManifestEntry &entry = *needed[index];
      std::wstring local = LocalPath(config.root, entry.path);
      std::wstring name = Widen(entry.path);
      int64_t counted = 0; // bytes of this file already added to transferred
      std::wstring error;
      bool ok = DownloadFile(
          client, config.baseUrl, entry, local, cancel,
          [&](uint64_t done) {
            transferred += static_cast<int64_t>(done) -
                           counted; // a restarted download counts down again
            counted = static_cast<int64_t>(done);
            reportProgress(name, false);
          },
          error);
      if (!ok) {
        std::lock_guard<std::mutex> lock(shared);
        if (!failed.exchange(true))
          message = error;
        return;
      }
      transferred += static_cast<int64_t>(entry.size) - counted;
      ++filesDone;
      uint64_t size = 0, time = 0;
      if (FileSizeAndTime(local, size, time)) {
        std::lock_guard<std::mutex> lock(shared);
        state[Lower(Widen(entry.path))] = {size, time, entry.sha256};
      }
      reportProgress(name, false);
    }
  };
  size_t threadCount =
      needed.size() < kConnections ? needed.size() : kConnections;
  std::vector<std::thread> threads;
  for (size_t i = 1; i < threadCount; ++i)
    threads.emplace_back(downloader);
  downloader();
  for (std::thread &thread : threads)
    thread.join();

  SaveState(stateFile, state, entries);
  if (cancel)
    return PatchResult::Cancelled;
  if (failed)
    return PatchResult::Failed;
  say(L"Done", neededBytes, neededBytes);
  message = L"Updated " + std::to_wstring(needed.size()) + L" files (" +
            FormatMegabytes(neededBytes) + L").";
  return PatchResult::Updated;
}
