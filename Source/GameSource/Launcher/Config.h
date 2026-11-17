// Launcher settings (launcher.toml next to Launcher.exe), the news file and
// string/path helpers.
#pragma once

#include <string>
#include <vector>

struct LauncherConfig {
  std::wstring root; // folder of Launcher.exe: the root of the client package
  std::wstring gameExe;    // [game] exe, relative to root
  std::wstring workingDir; // [game] working_dir, relative to root (Neuz reads
                           // its data and neuz.ini from there)
  std::wstring arguments;  // [game] arguments
  std::string baseUrl; // [patch] base_url, UTF-8 without trailing '/'; empty =
                       // no patching
  std::string newsUrl; // [news] url; empty = no news
  std::wstring title;  // [window] title
  std::wstring
      problem; // why the file could not be read (defaults are used then)
};

// Reads launcher.toml from the folder of the running exe; missing keys keep
// their defaults.
void LoadConfig(LauncherConfig &config);

struct NewsItem {
  std::wstring date;
  std::wstring title;
  std::wstring text;
  std::wstring link;
};

// news.toml: [[news]] tables with date, title, text and link (all optional
// strings), newest first.
bool ParseNews(const std::string &utf8, std::vector<NewsItem> &items,
               std::wstring &error);

std::wstring Widen(const std::string &utf8);
std::string Narrow(const std::wstring &text);
std::wstring JoinPath(const std::wstring &folder, const std::wstring &relative);
std::wstring ExeFolder();
std::wstring ExePath();
bool ReadWholeFile(const std::wstring &path, std::string &bytes);
