#include "Config.h"

#include <windows.h>

#include <cstdio>

// toml++: header only, without exceptions (a syntax error comes back as a
// result)
#define TOML_EXCEPTIONS 0
#include "../../../ThirdParty/tomlplusplus/toml.hpp"

std::wstring Widen(const std::string &utf8) {
  if (utf8.empty())
    return std::wstring();
  int n = MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                              static_cast<int>(utf8.size()), nullptr, 0);
  std::wstring text(n, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()),
                      text.data(), n);
  return text;
}

std::string Narrow(const std::wstring &text) {
  if (text.empty())
    return std::string();
  int n = WideCharToMultiByte(CP_UTF8, 0, text.data(),
                              static_cast<int>(text.size()), nullptr, 0,
                              nullptr, nullptr);
  std::string utf8(n, '\0');
  WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                      utf8.data(), n, nullptr, nullptr);
  return utf8;
}

std::wstring JoinPath(const std::wstring &folder,
                      const std::wstring &relative) {
  std::wstring joined = folder;
  if (!joined.empty() && joined.back() != L'\\' && joined.back() != L'/')
    joined += L'\\';
  joined += relative;
  for (wchar_t &c : joined)
    if (c == L'/')
      c = L'\\';
  wchar_t full[MAX_PATH * 4];
  DWORD n = GetFullPathNameW(
      joined.c_str(), static_cast<DWORD>(std::size(full)), full, nullptr);
  if (n == 0 || n >= std::size(full))
    return joined;
  return full;
}

std::wstring ExePath() {
  wchar_t path[MAX_PATH * 4];
  DWORD n =
      GetModuleFileNameW(nullptr, path, static_cast<DWORD>(std::size(path)));
  return std::wstring(path, n);
}

std::wstring ExeFolder() {
  std::wstring path = ExePath();
  size_t slash = path.find_last_of(L"\\/");
  return slash == std::wstring::npos ? std::wstring(L".")
                                     : path.substr(0, slash);
}

bool ReadWholeFile(const std::wstring &path, std::string &bytes) {
  bytes.clear();
  FILE *file = nullptr;
  if (_wfopen_s(&file, path.c_str(), L"rb") != 0 || !file)
    return false;
  char block[65536];
  size_t n;
  while ((n = fread(block, 1, sizeof(block), file)) > 0)
    bytes.append(block, n);
  fclose(file);
  return true;
}

static std::string TrimUrl(std::string url) {
  while (!url.empty() && (url.back() == '/' || url.back() == ' '))
    url.pop_back();
  return url;
}

void LoadConfig(LauncherConfig &config) {
  config.root = ExeFolder();
  std::string exe = "Neuz.exe", workingDir = ".", arguments, title = "Flyff";

  std::wstring file = JoinPath(config.root, L"launcher.toml");
  std::string text;
  if (!ReadWholeFile(file, text)) {
    config.problem = L"launcher.toml not found: default settings, no patching";
  } else {
    toml::parse_result result =
        toml::parse(std::string_view(text), std::string_view("launcher.toml"));
    if (!result) {
      const toml::parse_error &error = result.error();
      config.problem = L"launcher.toml line " +
                       std::to_wstring(error.source().begin.line) + L": " +
                       Widen(std::string(error.description()));
    } else {
      const toml::table &table = result.table();
      exe = table["game"]["exe"].value_or(exe);
      workingDir = table["game"]["working_dir"].value_or(workingDir);
      arguments = table["game"]["arguments"].value_or(arguments);
      config.baseUrl =
          TrimUrl(table["patch"]["base_url"].value_or(std::string()));
      config.newsUrl = table["news"]["url"].value_or(std::string());
      title = table["window"]["title"].value_or(title);
    }
  }
  config.gameExe = JoinPath(config.root, Widen(exe));
  config.workingDir = JoinPath(config.root, Widen(workingDir));
  config.arguments = Widen(arguments);
  config.title = Widen(title);
}

// date = "2026-11-17" (a string, shown as written) or date = 2026-11-17 (a TOML
// date)
static std::wstring DateText(toml::node_view<const toml::node> node) {
  if (std::optional<std::string> text = node.value<std::string>())
    return Widen(*text);
  if (std::optional<toml::date> date = node.value<toml::date>()) {
    wchar_t buffer[16];
    swprintf_s(buffer, L"%04d-%02d-%02d", static_cast<int>(date->year),
               static_cast<int>(date->month), static_cast<int>(date->day));
    return buffer;
  }
  return std::wstring();
}

bool ParseNews(const std::string &utf8, std::vector<NewsItem> &items,
               std::wstring &error) {
  items.clear();
  toml::parse_result result =
      toml::parse(std::string_view(utf8), std::string_view("news.toml"));
  if (!result) {
    error = L"news.toml line " +
            std::to_wstring(result.error().source().begin.line) + L": " +
            Widen(std::string(result.error().description()));
    return false;
  }
  const toml::array *news = result.table()["news"].as_array();
  if (!news)
    return true;
  for (const toml::node &node : *news) {
    const toml::table *entry = node.as_table();
    if (!entry)
      continue;
    NewsItem item;
    item.date = DateText((*entry)["date"]);
    item.title = Widen((*entry)["title"].value_or(std::string()));
    item.text = Widen((*entry)["text"].value_or(std::string()));
    item.link = Widen((*entry)["link"].value_or(std::string()));
    items.push_back(std::move(item));
  }
  return true;
}
