#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shellscalingapi.h>
#include <sherrors.h>
#include <strsafe.h>

#include <bit>

#include "resource.h"

namespace {

constexpr wchar_t AppName[] = L"Binly";
constexpr wchar_t WindowClass[] = L"Binly.TrayWindow";
constexpr wchar_t InstanceName[] = L"Local\\Binly.07AAC341-8BD3-44F8-929B-E371CAD0E418";
constexpr wchar_t RunKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t RunValue[] = L"Binly";
constexpr wchar_t ThemeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

constexpr UINT TrayMessage = WM_APP + 1;
constexpr UINT BinChangedMessage = WM_APP + 2;
constexpr UINT IconId = 1;
constexpr UINT_PTR UpdateTimer = 1;
constexpr UINT_PTR FallbackTimer = 2;
constexpr UINT_PTR StartupTimer = 3;
constexpr UINT UpdateDelayMs = 250;
constexpr UINT FallbackIntervalMs = 60'000;
constexpr UINT StartupRetryMs = 1'000;
constexpr unsigned StartupAttempts = 10;
constexpr LONGLONG BytesPerMiB = 1024 * 1024;

enum MenuCommand : UINT {
    OpenBin = 1,
    EmptyBin,
    ToggleStartup,
    Quit,
};

struct BinInfo {
    bool available = false;
    LONGLONG items = 0;
    LONGLONG bytes = 0;
};

BinInfo QueryBin()
{
    SHQUERYRBINFO info{};
    info.cbSize = sizeof(info);
    if (SHQueryRecycleBinW(nullptr, &info) == S_OK) {
        return {true, info.i64NumItems, info.i64Size};
    }
    return {};
}

const wchar_t* ItemLabel(LONGLONG count, bool russian)
{
    if (!russian) {
        return count == 1 ? L"item" : L"items";
    }

    const auto lastTwo = count % 100;
    const auto last = count % 10;
    if (lastTwo >= 11 && lastTwo <= 14) {
        return L"объектов";
    }
    if (last == 1) {
        return L"объект";
    }
    return last >= 2 && last <= 4 ? L"объекта" : L"объектов";
}

void FormatTip(const BinInfo& bin, bool russian, wchar_t (&tip)[128])
{
    if (!bin.available) {
        StringCchCopyW(tip, ARRAYSIZE(tip),
                       russian ? L"Состояние корзины недоступно" : L"Recycle Bin status unavailable");
    } else if (bin.items == 0) {
        StringCchCopyW(tip, ARRAYSIZE(tip),
                       russian ? L"Корзина пуста" : L"Recycle Bin is empty");
    } else {
        const auto whole = bin.bytes / BytesPerMiB;
        const auto fraction = ((bin.bytes % BytesPerMiB) * 10 + BytesPerMiB / 2) / BytesPerMiB;
        StringCchPrintfW(tip, ARRAYSIZE(tip),
                        russian ? L"Корзина: %lld %ls · %lld,%lld МБ"
                                : L"Recycle Bin: %lld %ls · %lld.%lld MB",
                        bin.items, ItemLabel(bin.items, russian), whole + fraction / 10, fraction % 10);
    }
}

bool IsStartupEnabled()
{
    DWORD bytes = 0;
    return RegGetValueW(HKEY_CURRENT_USER, RunKey, RunValue, RRF_RT_REG_SZ,
                       nullptr, nullptr, &bytes) == ERROR_SUCCESS;
}

bool SetStartupEnabled(bool enabled)
{
    RegDeleteKeyValueW(HKEY_CURRENT_USER, RunKey, L"LouanBin");
    if (!enabled) {
        const LSTATUS status = RegDeleteKeyValueW(HKEY_CURRENT_USER, RunKey, RunValue);
        return status == ERROR_SUCCESS || status == ERROR_FILE_NOT_FOUND;
    }

    // The Run key supports a command line of at most MAX_PATH characters.
    wchar_t command[MAX_PATH + 1] = {L'"'};
    const DWORD pathCapacity = ARRAYSIZE(command) - 2;
    const DWORD length = GetModuleFileNameW(nullptr, command + 1, pathCapacity);
    if (length == 0 || length >= pathCapacity) {
        return false;
    }
    command[length + 1] = L'"';
    command[length + 2] = L'\0';

    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, RunKey, 0, nullptr, 0,
                        KEY_SET_VALUE, nullptr, &key, nullptr) != ERROR_SUCCESS) {
        return false;
    }
    const LSTATUS status = RegSetValueExW(key, RunValue, 0, REG_SZ,
                                         reinterpret_cast<const BYTE*>(command),
                                         (length + 3) * sizeof(wchar_t));
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

bool UseDarkIcon()
{
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0)
        && (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        const COLORREF background = GetSysColor(COLOR_BTNFACE);
        return 299 * GetRValue(background) + 587 * GetGValue(background)
                   + 114 * GetBValue(background) >= 128'000;
    }

    DWORD light = 0;
    DWORD size = sizeof(light);
    return RegGetValueW(HKEY_CURRENT_USER, ThemeKey, L"SystemUsesLightTheme", RRF_RT_REG_DWORD,
                       nullptr, &light, &size) == ERROR_SUCCESS && light != 0;
}

int TrayIconSize(HWND appWindow)
{
    const HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    const HWND target = taskbar ? taskbar : appWindow;

    // GetDpiForWindow is available from Windows 10 version 1607.
    using DpiForWindow = UINT (WINAPI*)(HWND);
    static const auto getDpi = std::bit_cast<DpiForWindow>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = getDpi ? getDpi(target) : 0;
    if (dpi == 0) {
        UINT dpiY = 0;
        const HMONITOR monitor = MonitorFromWindow(target, MONITOR_DEFAULTTOPRIMARY);
        if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY))) {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }
    }
    return MulDiv(16, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
}

class Tray {
public:
    explicit Tray(HINSTANCE instance) : instance_(instance) {}

    int Run()
    {
        taskbarCreated_ = RegisterWindowMessageW(L"TaskbarCreated");
        WNDCLASSW cls{};
        cls.lpfnWndProc = WindowProc;
        cls.hInstance = instance_;
        cls.lpszClassName = WindowClass;

        // A hidden top-level window receives broadcasts, including TaskbarCreated.
        if (!taskbarCreated_ || !RegisterClassW(&cls)
            || !CreateWindowExW(WS_EX_TOOLWINDOW, WindowClass, AppName, WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, instance_, this)) {
            return 1;
        }

        SHGetKnownFolderIDList(FOLDERID_RecycleBinFolder, 0, nullptr, &binFolder_);
        Subscribe();
        Refresh();
        SetTimer(window_, FallbackTimer, FallbackIntervalMs, nullptr);
        if (!added_) {
            SetTimer(window_, StartupTimer, StartupRetryMs, nullptr);
        }

        MSG message{};
        BOOL result;
        while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (result == -1) {
            DestroyWindow(window_);
            return 1;
        }
        return static_cast<int>(message.wParam);
    }

private:
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        if (message == WM_NCCREATE) {
            const auto create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
            auto* self = static_cast<Tray*>(create->lpCreateParams);
            self->window_ = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        }
        auto* self = reinterpret_cast<Tray*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        return self ? self->Dispatch(message, wParam, lParam)
                    : DefWindowProcW(hwnd, message, wParam, lParam);
    }

    LRESULT Dispatch(UINT message, WPARAM wParam, LPARAM lParam)
    {
        if (message == taskbarCreated_) {
            Unsubscribe();
            Subscribe();
            Refresh(true);
            return 0;
        }

        switch (message) {
        case TrayMessage:
            OnTrayMessage(wParam, lParam);
            return 0;
        case BinChangedMessage: {
            PIDLIST_ABSOLUTE* items = nullptr;
            LONG event = 0;
            const HANDLE change = SHChangeNotification_Lock(
                reinterpret_cast<HANDLE>(wParam), static_cast<DWORD>(lParam), &items, &event);
            if (change) {
                SHChangeNotification_Unlock(change);
                ScheduleRefresh();
            }
            return 0;
        }
        case WM_TIMER:
            OnTimer(wParam);
            return 0;
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
        case WM_SYSCOLORCHANGE:
        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE:
        case WM_DEVICECHANGE:
            ScheduleRefresh();
            break;
        case WM_DESTROY:
            Cleanup();
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window_, message, wParam, lParam);
    }

    void Subscribe()
    {
        if (binFolder_ && !subscription_) {
            const SHChangeNotifyEntry entry{binFolder_, TRUE};
            subscription_ = SHChangeNotifyRegister(window_, SHCNRF_ShellLevel | SHCNRF_NewDelivery,
                                                   SHCNE_ALLEVENTS, BinChangedMessage, 1, &entry);
        }
    }

    void Unsubscribe()
    {
        if (subscription_) {
            SHChangeNotifyDeregister(subscription_);
            subscription_ = 0;
        }
    }

    void ScheduleRefresh()
    {
        if (!refreshPending_) {
            refreshPending_ = SetTimer(window_, UpdateTimer, UpdateDelayMs, nullptr) != 0;
        }
    }

    void OnTimer(WPARAM timer)
    {
        switch (timer) {
        case UpdateTimer:
            KillTimer(window_, UpdateTimer);
            refreshPending_ = false;
            Refresh();
            break;
        case FallbackTimer:
            Subscribe();
            Refresh(true);
            break;
        case StartupTimer:
            Refresh();
            if (added_ || ++startupRetries_ == StartupAttempts) {
                KillTimer(window_, StartupTimer);
            }
            break;
        }
    }

    NOTIFYICONDATAW Notification() const
    {
        NOTIFYICONDATAW info{};
        info.cbSize = sizeof(info);
        info.hWnd = window_;
        info.uID = IconId;
        return info;
    }

    void Refresh(bool checkPresence = false)
    {
        const BinInfo bin = QueryBin();
        const bool full = bin.available && bin.items > 0;
        const bool dark = UseDarkIcon();
        const int resource = dark ? (full ? IDI_FULL_DARK : IDI_EMPTY_DARK)
                                  : (full ? IDI_FULL_LIGHT : IDI_EMPTY_LIGHT);
        const int size = TrayIconSize(window_);

        NOTIFYICONDATAW info = Notification();
        FormatTip(bin, russian_, info.szTip);
        const bool iconChanged = resource != iconResource_ || size != iconSize_;
        const bool tipChanged = lstrcmpW(info.szTip, tip_) != 0;
        if (added_ && !iconChanged && !tipChanged && !checkPresence) {
            return;
        }

        if (iconChanged) {
            const HICON replacement = static_cast<HICON>(LoadImageW(
                instance_, MAKEINTRESOURCEW(resource), IMAGE_ICON, size, size, 0));
            if (replacement) {
                if (icon_) {
                    DestroyIcon(icon_);
                }
                icon_ = replacement;
                iconResource_ = resource;
                iconSize_ = size;
            }
        }
        if (!icon_) {
            return;
        }

        info.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
        info.uCallbackMessage = TrayMessage;
        info.hIcon = icon_;
        if (!added_ || !Shell_NotifyIconW(NIM_MODIFY, &info)) {
            added_ = Shell_NotifyIconW(NIM_ADD, &info) != FALSE;
            if (added_) {
                info.uVersion = NOTIFYICON_VERSION_4;
                version4_ = Shell_NotifyIconW(NIM_SETVERSION, &info) != FALSE;
            }
        }
        if (added_) {
            StringCchCopyW(tip_, ARRAYSIZE(tip_), info.szTip);
        }
    }

    void OnTrayMessage(WPARAM coordinates, LPARAM eventAndId)
    {
        const UINT id = version4_ ? HIWORD(eventAndId) : static_cast<UINT>(coordinates);
        if (!added_ || id != IconId || busy_) {
            return;
        }

        const UINT event = LOWORD(eventAndId);
        // Version 4 sends a selection event alongside raw mouse messages.
        const bool activated = version4_ ? (event == NIN_SELECT || event == NIN_KEYSELECT)
                                         : event == WM_LBUTTONUP;
        if (activated) {
            Open();
        } else if ((version4_ && event == WM_CONTEXTMENU)
                   || (!version4_ && event == WM_RBUTTONUP)) {
            ShowMenu();
        } else if (event == NIN_POPUPOPEN) {
            ScheduleRefresh();
        }
    }

    void Open() const
    {
        if (reinterpret_cast<INT_PTR>(ShellExecuteW(window_, L"open",
              L"shell:RecycleBinFolder", nullptr, nullptr, SW_SHOWNORMAL)) <= 32) {
            ShowError(russian_ ? L"Не удалось открыть корзину." : L"Could not open the Recycle Bin.");
        }
    }

    void Empty()
    {
        const BinInfo current = QueryBin();
        if (current.available && current.items > 0) {
            // Flags zero preserve Explorer's confirmation and progress dialogs.
            const HRESULT result = SHEmptyRecycleBinW(window_, nullptr, 0);
            if (FAILED(result) && result != HRESULT_FROM_WIN32(ERROR_CANCELLED)
                && result != COPYENGINE_E_USER_CANCELLED && result != E_ABORT) {
                ShowError(russian_ ? L"Не удалось очистить корзину." : L"Could not empty the Recycle Bin.");
            }
        }
        Refresh();
    }

    void ShowError(const wchar_t* text) const
    {
        MessageBoxW(window_, text, AppName, MB_OK | MB_ICONERROR);
    }

    POINT MenuAnchor() const
    {
        POINT point{};
        const BOOL hasCursor = GetCursorPos(&point);
        NOTIFYICONIDENTIFIER icon{};
        icon.cbSize = sizeof(icon);
        icon.hWnd = window_;
        icon.uID = IconId;
        RECT rect{};
        if (SUCCEEDED(Shell_NotifyIconGetRect(&icon, &rect))
            && (!hasCursor || !PtInRect(&rect, point))) {
            point = {rect.left, rect.top};
        }
        return point;
    }

    void ShowMenu()
    {
        const BinInfo bin = QueryBin();
        const bool startup = IsStartupEnabled();
        const HMENU menu = CreatePopupMenu();
        if (!menu) {
            return;
        }

        const UINT emptyFlags = bin.available && bin.items > 0 ? MF_STRING : MF_STRING | MF_GRAYED;
        const UINT startupFlags = startup ? MF_STRING | MF_CHECKED : MF_STRING;
        const bool complete =
            AppendMenuW(menu, MF_STRING, OpenBin, russian_ ? L"Открыть корзину" : L"Open Recycle Bin")
            && AppendMenuW(menu, emptyFlags, EmptyBin, russian_ ? L"Очистить корзину" : L"Empty Recycle Bin")
            && AppendMenuW(menu, MF_SEPARATOR, 0, nullptr)
            && AppendMenuW(menu, startupFlags, ToggleStartup, russian_ ? L"Запускать вместе с Windows" : L"Start with Windows")
            && AppendMenuW(menu, MF_SEPARATOR, 0, nullptr)
            && AppendMenuW(menu, MF_STRING, Quit, russian_ ? L"Отключить значок" : L"Hide tray icon");

        UINT command = 0;
        busy_ = true;
        if (complete) {
            const POINT anchor = MenuAnchor();
            const UINT alignment = GetSystemMetrics(SM_MENUDROPALIGNMENT) ? TPM_RIGHTALIGN : TPM_LEFTALIGN;
            SetForegroundWindow(window_);
            command = TrackPopupMenuEx(menu, alignment | TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
                                       anchor.x, anchor.y, window_, nullptr);
            PostMessageW(window_, WM_NULL, 0, 0);
        }
        DestroyMenu(menu);

        switch (command) {
        case OpenBin:
            Open();
            break;
        case EmptyBin:
            Empty();
            break;
        case ToggleStartup:
            if (!SetStartupEnabled(!startup)) {
                ShowError(russian_ ? L"Не удалось изменить настройку автозапуска."
                                   : L"Could not change the startup setting.");
            }
            break;
        case Quit:
            DestroyWindow(window_);
            return;
        default: {
            NOTIFYICONDATAW info = Notification();
            Shell_NotifyIconW(NIM_SETFOCUS, &info);
            break;
        }
        }
        busy_ = false;
    }

    void Cleanup()
    {
        KillTimer(window_, UpdateTimer);
        KillTimer(window_, StartupTimer);
        KillTimer(window_, FallbackTimer);
        Unsubscribe();
        CoTaskMemFree(binFolder_);
        if (added_) {
            NOTIFYICONDATAW info = Notification();
            Shell_NotifyIconW(NIM_DELETE, &info);
        }
        if (icon_) {
            DestroyIcon(icon_);
        }
    }

    HINSTANCE instance_;
    const bool russian_ = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN;
    HWND window_ = nullptr;
    UINT taskbarCreated_ = 0;
    PIDLIST_ABSOLUTE binFolder_ = nullptr;
    ULONG subscription_ = 0;
    HICON icon_ = nullptr;
    int iconResource_ = 0;
    int iconSize_ = 0;
    wchar_t tip_[128]{};
    unsigned startupRetries_ = 0;
    bool added_ = false;
    bool version4_ = false;
    bool refreshPending_ = false;
    bool busy_ = false;
};

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int)
{
    const HANDLE mutex = CreateMutexW(nullptr, FALSE, InstanceName);
    const DWORD error = GetLastError();
    if (!mutex) {
        return 1;
    }
    if (error == ERROR_ALREADY_EXISTS) {
        CloseHandle(mutex);
        return 0;
    }

    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    int status = 1;
    if (SUCCEEDED(initialized)) {
        Tray tray(instance);
        status = tray.Run();
        CoUninitialize();
    }

    CloseHandle(mutex);
    return status;
}
