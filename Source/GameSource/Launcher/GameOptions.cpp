#include "GameOptions.h"

#include "Config.h"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <vector>

const Resolution kResolutions[] = {
    {800, 600},  {1024, 768},  {1280, 720},  {1280, 768},
    {1280, 800}, {1280, 1024}, {1360, 768},  {1400, 1050},
    {1440, 900}, {1600, 1200}, {1680, 1050}, {1920, 1080},
};
const int kResolutionCount = static_cast<int>(std::size(kResolutions));

namespace {

// neuz.ini is written by the game in the ANSI code page (the account name may
// hold non-ASCII bytes): it is handled as raw bytes, line by line; only the
// lines of the keys below are replaced.
std::vector<std::string> SplitLines(const std::string &text, bool &crlf) {
  std::vector<std::string> lines;
  crlf = text.find("\r\n") != std::string::npos || text.empty();
  size_t start = 0;
  while (start < text.size()) {
    size_t end = text.find('\n', start);
    if (end == std::string::npos)
      end = text.size();
    std::string line = text.substr(start, end - start);
    if (!line.empty() && line.back() == '\r')
      line.pop_back();
    lines.push_back(line);
    start = end + 1;
  }
  return lines;
}

std::string FirstToken(const std::string &line) {
  size_t begin = line.find_first_not_of(" \t");
  if (begin == std::string::npos)
    return std::string();
  size_t end = line.find_first_of(" \t", begin);
  return line.substr(begin, end == std::string::npos ? std::string::npos
                                                     : end - begin);
}

std::vector<int> Numbers(const std::string &line) {
  std::vector<int> numbers;
  size_t pos = line.find_first_not_of(" \t");
  pos = line.find_first_of(" \t", pos);
  while (pos != std::string::npos && pos < line.size()) {
    char *end = nullptr;
    long value = std::strtol(line.c_str() + pos, &end, 10);
    if (end == line.c_str() + pos)
      break;
    numbers.push_back(static_cast<int>(value));
    pos = end - line.c_str();
  }
  return numbers;
}

int Clamp3(int value) { return value < 0 ? 0 : value > 2 ? 2 : value; }

void Apply(const std::vector<std::string> &lines, GraphicsOptions &options) {
  for (const std::string &line : lines) {
    std::string key = FirstToken(line);
    std::vector<int> n = Numbers(line);
    if (n.empty())
      continue;
    if (key == "resolution" && n.size() >= 2) {
      options.width = n[0];
      options.height = n[1];
    } else if (key == "fullscreen") {
      options.fullscreen = n[0] != 0;
    } else if (key == "texture") {
      options.texture = Clamp3(n[0]);
    } else if (key == "view") {
      options.view = Clamp3(n[0]);
    } else if (key == "detail") {
      options.detail = Clamp3(n[0]);
    } else if (key == "distant") {
      options.distant = Clamp3(n[0]);
    } else if (key == "shadow") {
      options.shadow = Clamp3(n[0]);
    }
  }
}

} // namespace

void LoadGraphicsOptions(const std::wstring &folder, GraphicsOptions &options) {
  options = GraphicsOptions();
  std::string text;
  bool crlf = true;
  if (ReadWholeFile(JoinPath(folder, L"neuz.ini"), text) ||
      ReadWholeFile(JoinPath(folder, L"ClientOptionsDefault.ini"), text))
    Apply(SplitLines(text, crlf), options);
}

bool SaveGraphicsOptions(const std::wstring &folder,
                         const GraphicsOptions &options, std::wstring &error) {
  std::wstring path = JoinPath(folder, L"neuz.ini");
  std::string text;
  ReadWholeFile(path, text); // a missing file is created with the graphics keys
                             // only; the game adds the rest
  bool crlf = true;
  std::vector<std::string> lines = SplitLines(text, crlf);

  struct Value {
    const char *key;
    std::string line;
  };
  Value values[] = {
      {"resolution", "resolution " + std::to_string(options.width) + " " +
                         std::to_string(options.height)},
      {"fullscreen",
       std::string("fullscreen ") + (options.fullscreen ? "1" : "0")},
      {"texture", "texture " + std::to_string(options.texture)},
      {"view", "view " + std::to_string(options.view)},
      {"detail", "detail " + std::to_string(options.detail)},
      {"distant", "distant " + std::to_string(options.distant)},
      {"shadow", "shadow " + std::to_string(options.shadow)},
  };
  for (Value &value : values) {
    bool found = false;
    for (std::string &line : lines) {
      if (FirstToken(line) == value.key) {
        line = value.line;
        found = true;
      }
    }
    if (!found)
      lines.push_back(value.line);
  }

  std::string out;
  for (const std::string &line : lines)
    out += line + (crlf ? "\r\n" : "\n");
  std::wstring temp = path + L".tmp";
  FILE *file = nullptr;
  if (_wfopen_s(&file, temp.c_str(), L"wb") != 0 || !file) {
    error = L"cannot write " + temp;
    return false;
  }
  bool written = fwrite(out.data(), 1, out.size(), file) == out.size();
  written = fclose(file) == 0 && written;
  if (!written ||
      !MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
    DeleteFileW(temp.c_str());
    error = L"cannot write " + path;
    return false;
  }
  return true;
}
