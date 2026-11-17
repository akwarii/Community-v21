// Flyff launcher: keeps the client folder up to date from the patch host
// (Patcher), shows the news, edits the graphics settings of neuz.ini and starts
// the game. Settings: launcher.toml next to the exe (Config).
#include "Config.h"
#include "GameOptions.h"
#include "Patcher.h"
#include "resource.h"

#include <windows.h>

#include <commctrl.h>
#include <shellapi.h>

#include <atomic>
#include <memory>
#include <mutex>
#include <thread>

#pragma comment(lib, "comctl32.lib")
#pragma comment(                                                                     \
    linker,                                                                          \
    "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' "   \
    "version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' " \
    "language='*'\"")

namespace {

const UINT WM_APP_PROGRESS = WM_APP + 1; // the worker has a new PatchProgress
const UINT WM_APP_NEWS =
    WM_APP + 2; // lParam: std::vector<NewsItem>* (or nullptr + error text)
const UINT WM_APP_DONE = WM_APP + 3; // wParam: PatchResult

const int kProgressRange = 1000;

class LauncherWindow {
public:
  explicit LauncherWindow(const LauncherConfig &config) : config_(config) {}
  ~LauncherWindow() { StopWorker(); }

  static INT_PTR CALLBACK Proc(HWND window, UINT message, WPARAM wParam,
                               LPARAM lParam) {
    LauncherWindow *self = reinterpret_cast<LauncherWindow *>(
        GetWindowLongPtrW(window, DWLP_USER));
    if (message == WM_INITDIALOG) {
      self = reinterpret_cast<LauncherWindow *>(lParam);
      SetWindowLongPtrW(window, DWLP_USER, lParam);
      self->window_ = window;
      self->OnInit();
      return TRUE;
    }
    return self ? self->Handle(message, wParam, lParam) : FALSE;
  }

private:
  void OnInit() {
    HICON icon =
        LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDI_LAUNCHER));
    SendMessageW(window_, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
    SendMessageW(window_, WM_SETICON, ICON_SMALL,
                 reinterpret_cast<LPARAM>(icon));
    SetWindowTextW(window_, config_.title.c_str());
    SendDlgItemMessageW(window_, IDC_PROGRESS, PBM_SETRANGE32, 0,
                        kProgressRange);
    SendDlgItemMessageW(window_, IDC_NEWSLIST, LB_ADDSTRING, 0,
                        reinterpret_cast<LPARAM>(config_.newsUrl.empty()
                                                     ? L"(no news)"
                                                     : L"Loading..."));
    StartWorker(false);
  }

  INT_PTR Handle(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_APP_PROGRESS: {
      PatchProgress progress;
      {
        std::lock_guard<std::mutex> lock(mutex_);
        progress = progress_;
      }
      SetDlgItemTextW(window_, IDC_STATUS, progress.status.c_str());
      int position = progress.total
                         ? static_cast<int>(progress.done * kProgressRange /
                                            progress.total)
                         : 0;
      SendDlgItemMessageW(window_, IDC_PROGRESS, PBM_SETPOS, position, 0);
      return TRUE;
    }
    case WM_APP_NEWS:
      OnNews(reinterpret_cast<std::vector<NewsItem> *>(lParam));
      return TRUE;
    case WM_APP_DONE:
      OnDone(static_cast<PatchResult>(wParam));
      return TRUE;
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
      case IDC_PLAY:
        Play();
        return TRUE;
      case IDC_REPAIR:
        StartWorker(true);
        return TRUE;
      case IDC_SETTINGS:
        DialogBoxParamW(GetModuleHandleW(nullptr),
                        MAKEINTRESOURCEW(IDD_SETTINGS), window_, SettingsProc,
                        reinterpret_cast<LPARAM>(&config_));
        return TRUE;
      case IDC_NEWSLIST:
        if (HIWORD(wParam) == LBN_SELCHANGE)
          ShowNews();
        return TRUE;
      case IDC_NEWSLINK:
        OpenLink();
        return TRUE;
      case IDCANCEL:
        cancel_ = true;
        StopWorker();
        EndDialog(window_, 0);
        return TRUE;
      }
      break;
    }
    return FALSE;
  }

  void StartWorker(bool fullCheck) {
    StopWorker();
    cancel_ = false;
    EnableWindow(GetDlgItem(window_, IDC_PLAY), FALSE);
    EnableWindow(GetDlgItem(window_, IDC_REPAIR), FALSE);
    bool fetchNews = !newsLoaded_;
    worker_ = std::thread(
        [this, fullCheck, fetchNews] { Work(fullCheck, fetchNews); });
  }

  void StopWorker() {
    cancel_ = true;
    if (worker_.joinable()) {
      // the worker posts to this window: pump while waiting so it never blocks
      while (WaitForSingleObject(worker_.native_handle(), 50) == WAIT_TIMEOUT) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
          if (msg.message == WM_APP_NEWS)
            delete reinterpret_cast<std::vector<NewsItem> *>(msg.lParam);
          else if (msg.message != WM_APP_DONE && msg.message != WM_APP_PROGRESS)
            DispatchMessageW(&msg);
        }
      }
      worker_.join();
    }
  }

  // worker thread
  void Work(bool fullCheck, bool fetchNews) {
    if (fetchNews && !config_.newsUrl.empty()) {
      std::string text;
      std::wstring error;
      auto items = std::make_unique<std::vector<NewsItem>>();
      if (!HttpGetText(config_.newsUrl, text, error) ||
          !ParseNews(text, *items, error)) {
        std::lock_guard<std::mutex> lock(mutex_);
        newsError_ = error;
        items.reset();
      }
      PostMessageW(window_, WM_APP_NEWS, 0,
                   reinterpret_cast<LPARAM>(items.release()));
    }

    PatchResult result;
    std::wstring message;
    if (!config_.problem.empty() || config_.baseUrl.empty()) {
      message = config_.problem.empty()
                    ? L"Patching is off (no base_url in launcher.toml)."
                    : config_.problem;
      result = PatchResult::UpToDate;
    } else {
      result = RunPatch(
          config_, fullCheck, cancel_,
          [this](const PatchProgress &progress) {
            {
              std::lock_guard<std::mutex> lock(mutex_);
              progress_ = progress;
            }
            PostMessageW(window_, WM_APP_PROGRESS, 0, 0);
          },
          message);
    }
    {
      std::lock_guard<std::mutex> lock(mutex_);
      progress_.status = message;
      progress_.done = result == PatchResult::Failed ? 0 : 1;
      progress_.total = 1;
    }
    PostMessageW(window_, WM_APP_PROGRESS, 0, 0);
    PostMessageW(window_, WM_APP_DONE, static_cast<WPARAM>(result), 0);
  }

  void OnDone(PatchResult result) {
    if (worker_.joinable())
      worker_.join();
    if (result == PatchResult::SelfUpdated) {
      EndDialog(window_, 0); // the new launcher is starting
      return;
    }
    EnableWindow(GetDlgItem(window_, IDC_REPAIR), !config_.baseUrl.empty());
    // after a failed update the game may still start (an offline server, a host
    // that is down)
    EnableWindow(GetDlgItem(window_, IDC_PLAY),
                 result != PatchResult::Cancelled);
    if (result == PatchResult::UpToDate || result == PatchResult::Updated)
      SetFocus(GetDlgItem(window_, IDC_PLAY));
  }

  void OnNews(std::vector<NewsItem> *items) {
    std::unique_ptr<std::vector<NewsItem>> owned(items);
    newsLoaded_ = true;
    HWND list = GetDlgItem(window_, IDC_NEWSLIST);
    SendMessageW(list, LB_RESETCONTENT, 0, 0);
    if (!owned) {
      std::lock_guard<std::mutex> lock(mutex_);
      SendMessageW(list, LB_ADDSTRING, 0,
                   reinterpret_cast<LPARAM>(L"(news not available)"));
      SetDlgItemTextW(window_, IDC_NEWSTEXT, newsError_.c_str());
      return;
    }
    news_ = std::move(*owned);
    if (news_.empty())
      SendMessageW(list, LB_ADDSTRING, 0,
                   reinterpret_cast<LPARAM>(L"(no news)"));
    for (const NewsItem &item : news_) {
      std::wstring line =
          item.date.empty() ? item.title : item.date + L"  " + item.title;
      SendMessageW(list, LB_ADDSTRING, 0,
                   reinterpret_cast<LPARAM>(line.c_str()));
    }
    if (!news_.empty()) {
      SendMessageW(list, LB_SETCURSEL, 0, 0);
      ShowNews();
    }
  }

  void ShowNews() {
    LRESULT index =
        SendDlgItemMessageW(window_, IDC_NEWSLIST, LB_GETCURSEL, 0, 0);
    if (index < 0 || static_cast<size_t>(index) >= news_.size())
      return;
    const NewsItem &item = news_[index];
    std::wstring text = item.title + L"\r\n";
    if (!item.date.empty())
      text += item.date + L"\r\n";
    text += L"\r\n";
    for (wchar_t c : item.text) { // the edit control needs CR LF
      if (c == L'\n')
        text += L'\r';
      if (c != L'\r')
        text += c;
    }
    SetDlgItemTextW(window_, IDC_NEWSTEXT, text.c_str());
    EnableWindow(GetDlgItem(window_, IDC_NEWSLINK), IsWebLink(item.link));
  }

  static bool IsWebLink(const std::wstring &link) {
    return link.rfind(L"https://", 0) == 0 || link.rfind(L"http://", 0) == 0;
  }

  void OpenLink() {
    LRESULT index =
        SendDlgItemMessageW(window_, IDC_NEWSLIST, LB_GETCURSEL, 0, 0);
    if (index >= 0 && static_cast<size_t>(index) < news_.size() &&
        IsWebLink(news_[index].link))
      ShellExecuteW(window_, L"open", news_[index].link.c_str(), nullptr,
                    nullptr, SW_SHOWNORMAL);
  }

  void Play() {
    std::wstring command = L"\"" + config_.gameExe + L"\"";
    if (!config_.arguments.empty())
      command += L" " + config_.arguments;
    STARTUPINFOW startup = {sizeof(startup)};
    PROCESS_INFORMATION process = {};
    if (!CreateProcessW(config_.gameExe.c_str(), command.data(), nullptr,
                        nullptr, FALSE, 0, nullptr, config_.workingDir.c_str(),
                        &startup, &process)) {
      std::wstring text = L"Cannot start " + config_.gameExe + L" (error " +
                          std::to_wstring(GetLastError()) + L").";
      MessageBoxW(window_, text.c_str(), config_.title.c_str(), MB_ICONERROR);
      return;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    EndDialog(window_, 0);
  }

  // ------------------------------------------------------------------------------------------
  // graphics settings

  static void FillLevels(HWND dialog, int id, int value) {
    static const wchar_t *const kLevels[] = {L"High", L"Medium", L"Low"};
    for (const wchar_t *level : kLevels)
      SendDlgItemMessageW(dialog, id, CB_ADDSTRING, 0,
                          reinterpret_cast<LPARAM>(level));
    SendDlgItemMessageW(dialog, id, CB_SETCURSEL, value, 0);
  }

  static int Level(HWND dialog, int id) {
    LRESULT index = SendDlgItemMessageW(dialog, id, CB_GETCURSEL, 0, 0);
    return index < 0 ? 0 : static_cast<int>(index);
  }

  static INT_PTR CALLBACK SettingsProc(HWND dialog, UINT message, WPARAM wParam,
                                       LPARAM lParam) {
    switch (message) {
    case WM_INITDIALOG: {
      const LauncherConfig *config =
          reinterpret_cast<const LauncherConfig *>(lParam);
      SetWindowLongPtrW(dialog, DWLP_USER, lParam);
      GraphicsOptions options;
      LoadGraphicsOptions(config->workingDir, options);
      HWND resolution = GetDlgItem(dialog, IDC_RESOLUTION);
      int selected = -1;
      for (int i = 0; i < kResolutionCount; ++i) {
        std::wstring text = std::to_wstring(kResolutions[i].width) + L" x " +
                            std::to_wstring(kResolutions[i].height);
        LRESULT item = SendMessageW(resolution, CB_ADDSTRING, 0,
                                    reinterpret_cast<LPARAM>(text.c_str()));
        SendMessageW(resolution, CB_SETITEMDATA, item,
                     MAKELPARAM(kResolutions[i].width, kResolutions[i].height));
        if (kResolutions[i].width == options.width &&
            kResolutions[i].height == options.height)
          selected = static_cast<int>(item);
      }
      if (selected < 0) { // a size the game does not list (kept as it is unless
                          // another one is chosen)
        std::wstring text = std::to_wstring(options.width) + L" x " +
                            std::to_wstring(options.height);
        selected = static_cast<int>(
            SendMessageW(resolution, CB_ADDSTRING, 0,
                         reinterpret_cast<LPARAM>(text.c_str())));
        SendMessageW(resolution, CB_SETITEMDATA, selected,
                     MAKELPARAM(options.width, options.height));
      }
      SendMessageW(resolution, CB_SETCURSEL, selected, 0);
      CheckDlgButton(dialog, IDC_FULLSCREEN,
                     options.fullscreen ? BST_CHECKED : BST_UNCHECKED);
      FillLevels(dialog, IDC_TEXTURE, options.texture);
      FillLevels(dialog, IDC_VIEW, options.view);
      FillLevels(dialog, IDC_DETAIL, options.detail);
      FillLevels(dialog, IDC_DISTANT, options.distant);
      FillLevels(dialog, IDC_SHADOW, options.shadow);
      std::wstring note =
          L"Saved in " + JoinPath(config->workingDir, L"neuz.ini");
      SetDlgItemTextW(dialog, IDC_SETTINGS_NOTE, note.c_str());
      return TRUE;
    }
    case WM_COMMAND:
      if (LOWORD(wParam) == IDOK) {
        const LauncherConfig *config = reinterpret_cast<const LauncherConfig *>(
            GetWindowLongPtrW(dialog, DWLP_USER));
        GraphicsOptions options;
        LoadGraphicsOptions(config->workingDir, options);
        LRESULT item =
            SendDlgItemMessageW(dialog, IDC_RESOLUTION, CB_GETCURSEL, 0, 0);
        if (item >= 0) {
          LRESULT size = SendDlgItemMessageW(dialog, IDC_RESOLUTION,
                                             CB_GETITEMDATA, item, 0);
          options.width = LOWORD(size);
          options.height = HIWORD(size);
        }
        options.fullscreen =
            IsDlgButtonChecked(dialog, IDC_FULLSCREEN) == BST_CHECKED;
        options.texture = Level(dialog, IDC_TEXTURE);
        options.view = Level(dialog, IDC_VIEW);
        options.detail = Level(dialog, IDC_DETAIL);
        options.distant = Level(dialog, IDC_DISTANT);
        options.shadow = Level(dialog, IDC_SHADOW);
        std::wstring error;
        if (!SaveGraphicsOptions(config->workingDir, options, error)) {
          MessageBoxW(dialog, error.c_str(), L"Graphics settings",
                      MB_ICONERROR);
          return TRUE;
        }
        EndDialog(dialog, IDOK);
        return TRUE;
      }
      if (LOWORD(wParam) == IDCANCEL) {
        EndDialog(dialog, IDCANCEL);
        return TRUE;
      }
      break;
    }
    return FALSE;
  }

  LauncherConfig config_;
  HWND window_ = nullptr;
  std::thread worker_;
  std::atomic<bool> cancel_{false};
  std::mutex mutex_;
  PatchProgress progress_;
  std::wstring newsError_;
  std::vector<NewsItem> news_;
  bool newsLoaded_ = false;
};

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
  int argc = 0;
  wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
  for (int i = 1; argv && i + 1 < argc; ++i)
    if (wcscmp(argv[i], L"--updated") == 0)
      FinishSelfUpdate(wcstoul(argv[i + 1], nullptr, 10));
  if (argv)
    LocalFree(argv);

  // one launcher at a time (two would patch the same files)
  HANDLE single = CreateMutexW(nullptr, TRUE, L"FlyffLauncher");
  if (single && GetLastError() == ERROR_ALREADY_EXISTS) {
    MessageBoxW(nullptr, L"The launcher is already running.", L"Flyff",
                MB_ICONINFORMATION);
    CloseHandle(single);
    return 0;
  }

  INITCOMMONCONTROLSEX controls = {sizeof(controls),
                                   ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
  InitCommonControlsEx(&controls);

  LauncherConfig config;
  LoadConfig(config);
  LauncherWindow window(config);
  DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_MAIN), nullptr,
                  LauncherWindow::Proc, reinterpret_cast<LPARAM>(&window));
  if (single) {
    ReleaseMutex(single);
    CloseHandle(single);
  }
  return 0;
}
