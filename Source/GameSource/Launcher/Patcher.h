// Brings the client folder up to date with the package on the patch host
// (scripts/data/make-manifest.py): <base_url>/manifest.txt lists every file
// with its SHA-256 and size, <base_url>/files/<path> holds it.
#pragma once

#include "Config.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <string>

// One HTTP GET into memory (manifest, news); false with a message on any
// failure or a status other than 200.
bool HttpGetText(const std::string &url, std::string &body,
                 std::wstring &error);

struct PatchProgress {
  std::wstring status;
  uint64_t done = 0;  // bytes (or files while checking)
  uint64_t total = 0; // 0: no bar
};

enum class PatchResult {
  UpToDate,    // nothing to download
  Updated,     // files downloaded
  SelfUpdated, // a new Launcher.exe was started: this one must exit
  Failed,
  Cancelled,
};

// fullCheck: hash every file instead of trusting launcher.state (size + time of
// the last check).
PatchResult RunPatch(const LauncherConfig &config, bool fullCheck,
                     const std::atomic<bool> &cancel,
                     const std::function<void(const PatchProgress &)> &report,
                     std::wstring &message);

// At startup after a self-update (--updated <pid>): waits for the old process,
// removes Launcher.old.exe.
void FinishSelfUpdate(unsigned long oldProcessId);
