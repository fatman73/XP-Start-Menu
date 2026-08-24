#include <windows.h>
#include <gdiplus.h>
#include <shellapi.h>
#include "start_button.h"
#include "start_menu.h"
#include "theme_manager.h"
#include "taskbar_manager.h"
#include "taskbar_window.h"
#include "app_scanner.h"
#include "all_programs_menu.h"
#include "lang_manager.h"

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comctl32.lib")

#define WM_TRAYICON (WM_USER + 100)
#define ID_TRAY_TOGGLE 2001
#define ID_TRAY_THEME_LUNA 2002
#define ID_TRAY_THEME_SILVER 2003
#define ID_TRAY_THEME_OLIVE 2004
#define ID_TRAY_THEME_ROYALE 2005
#define ID_TRAY_THEME_ROYALE_BLUE 2006
#define ID_TRAY_THEME_ZUNE 2007
#define ID_TRAY_THEME_CLASSIC 2008
#define ID_TRAY_XP_TASKBAR 2009
#define ID_TRAY_AUTOSTART 2010
#define ID_TRAY_EXIT 2011
#define ID_TRAY_LANG_PL 2012
#define ID_TRAY_LANG_EN 2013

#define TIMER_TASKBAR_CHECK 501

static NOTIFYICONDATAW g_nid = { sizeof(g_nid) };
static HHOOK g_hKeyHook = nullptr;
static HWND g_hTrayWnd = nullptr;
static ULONG_PTR g_gdiplusToken = 0;
static bool g_winKeyDown = false;

// Global Low-Level Keyboard Hook to intercept Windows Key, Ctrl+Esc, and Ctrl+Alt+Q
static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT* pKbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        bool isWinKey = (pKbd->vkCode == VK_LWIN || pKbd->vkCode == VK_RWIN);
        bool isCtrlEsc = (pKbd->vkCode == VK_ESCAPE && (GetAsyncKeyState(VK_CONTROL) & 0x8000));
        bool isCtrlAltQ = (pKbd->vkCode == 'Q' && (GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState(VK_MENU) & 0x8000));

        if (isCtrlAltQ && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
            PostQuitMessage(0);
            return 1;
        }

        if (isWinKey) {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                g_winKeyDown = true;
                return 1;
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                if (g_winKeyDown) {
                    g_winKeyDown = false;
                    StartMenu::Get().Toggle();
                }
                return 1;
            }
        } else if (isCtrlEsc) {
            if (wParam == WM_KEYUP) {
                StartMenu::Get().Toggle();
            }
            return 1;
        } else {
            g_winKeyDown = false;
        }
    }
    return CallNextHookEx(g_hKeyHook, nCode, wParam, lParam);
}

// Autostart helper via HKCU\...\Run
static bool IsAutostartEnabled() {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        wchar_t path[MAX_PATH];
        DWORD size = sizeof(path);
        DWORD type = REG_SZ;
        LONG res = RegQueryValueExW(hKey, L"XPStartMenu", NULL, &type, (LPBYTE)path, &size);
        RegCloseKey(hKey);
        return (res == ERROR_SUCCESS);
    }
    return false;
}

static void ToggleAutostart(bool enable) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        if (enable) {
            wchar_t exePath[MAX_PATH];
            GetModuleFileNameW(NULL, exePath, MAX_PATH);
            std::wstring quotedPath = L"\"" + std::wstring(exePath) + L"\"";
            RegSetValueExW(hKey, L"XPStartMenu", 0, REG_SZ, (const BYTE*)quotedPath.c_str(), (DWORD)((quotedPath.length() + 1) * sizeof(wchar_t)));
        } else {
            RegDeleteValueW(hKey, L"XPStartMenu");
        }
        RegCloseKey(hKey);
    }
}

void ShowGlobalContextMenu(HWND hWnd, POINT pt) {
    HMENU hMenu = CreatePopupMenu();
    InsertMenuW(hMenu, 0, MF_BYPOSITION | MF_STRING | MF_DEFAULT, ID_TRAY_TOGGLE, LangManager::Get().GetString(StringId::ToggleStartMenu));
    InsertMenuW(hMenu, 1, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);

    HMENU hThemeMenu = CreatePopupMenu();
    XPTheme currentTheme = ThemeManager::Get().GetCurrentTheme();
    InsertMenuW(hThemeMenu, 0, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::LunaBlue ? MF_CHECKED : 0), ID_TRAY_THEME_LUNA, L"1. Windows XP Luna (Blue)");
    InsertMenuW(hThemeMenu, 1, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::LunaSilver ? MF_CHECKED : 0), ID_TRAY_THEME_SILVER, L"2. Windows XP Silver");
    InsertMenuW(hThemeMenu, 2, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::LunaOlive ? MF_CHECKED : 0), ID_TRAY_THEME_OLIVE, L"3. Windows XP Olive Green");
    InsertMenuW(hThemeMenu, 3, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::Royale ? MF_CHECKED : 0), ID_TRAY_THEME_ROYALE, L"4. Windows XP Royale (Energy Blue)");
    InsertMenuW(hThemeMenu, 4, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::RoyaleBlue ? MF_CHECKED : 0), ID_TRAY_THEME_ROYALE_BLUE, L"5. Windows XP Royale Blue (Media Center)");
    InsertMenuW(hThemeMenu, 5, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::Zune ? MF_CHECKED : 0), ID_TRAY_THEME_ZUNE, L"6. Windows XP Zune");
    InsertMenuW(hThemeMenu, 6, MF_BYPOSITION | MF_STRING | (currentTheme == XPTheme::Classic ? MF_CHECKED : 0), ID_TRAY_THEME_CLASSIC, L"7. Windows Classic (2000)");
    
    InsertMenuW(hMenu, 2, MF_BYPOSITION | MF_POPUP, (UINT_PTR)hThemeMenu, LangManager::Get().GetString(StringId::ThemesMenu));

    HMENU hLangMenu = CreatePopupMenu();
    AppLanguage currentLang = LangManager::Get().GetCurrentLanguage();
    InsertMenuW(hLangMenu, 0, MF_BYPOSITION | MF_STRING | (currentLang == AppLanguage::Polish ? MF_CHECKED : 0), ID_TRAY_LANG_PL, L"Polski (Polish)");
    InsertMenuW(hLangMenu, 1, MF_BYPOSITION | MF_STRING | (currentLang == AppLanguage::English ? MF_CHECKED : 0), ID_TRAY_LANG_EN, L"English (Angielski)");

    InsertMenuW(hMenu, 3, MF_BYPOSITION | MF_POPUP, (UINT_PTR)hLangMenu, LangManager::Get().GetString(StringId::LanguageMenu));
    InsertMenuW(hMenu, 4, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);

    bool xpTaskbar = TaskbarWindow::Get().IsVisible();
    InsertMenuW(hMenu, 5, MF_BYPOSITION | MF_STRING | (xpTaskbar ? MF_CHECKED : 0), ID_TRAY_XP_TASKBAR, LangManager::Get().GetString(StringId::XPTaskbarOption));
    InsertMenuW(hMenu, 6, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);

    bool autostart = IsAutostartEnabled();
    InsertMenuW(hMenu, 7, MF_BYPOSITION | MF_STRING | (autostart ? MF_CHECKED : 0), ID_TRAY_AUTOSTART, LangManager::Get().GetString(StringId::AutostartOption));
    InsertMenuW(hMenu, 8, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);

    InsertMenuW(hMenu, 9, MF_BYPOSITION | MF_STRING, ID_TRAY_EXIT, LangManager::Get().GetString(StringId::ExitOption));

    SetForegroundWindow(hWnd);
    int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hWnd, NULL);

    auto updateTheme = [](XPTheme theme) {
        ThemeManager::Get().SetTheme(theme);
        StartButton::Get().UpdatePosition();
        InvalidateRect(StartMenu::Get().GetHWND(), NULL, FALSE);
        InvalidateRect(TaskbarWindow::Get().GetHWND(), NULL, FALSE);
    };

    auto updateLang = [](AppLanguage lang) {
        LangManager::Get().SetLanguage(lang);
        InvalidateRect(StartMenu::Get().GetHWND(), NULL, FALSE);
        InvalidateRect(TaskbarWindow::Get().GetHWND(), NULL, FALSE);
        InvalidateRect(StartButton::Get().GetHWND(), NULL, FALSE);
        AllProgramsMenu::Get().HideAll();
    };

    if (cmd == ID_TRAY_TOGGLE) {
        StartMenu::Get().Toggle();
    } else if (cmd == ID_TRAY_THEME_LUNA) {
        updateTheme(XPTheme::LunaBlue);
    } else if (cmd == ID_TRAY_THEME_SILVER) {
        updateTheme(XPTheme::LunaSilver);
    } else if (cmd == ID_TRAY_THEME_OLIVE) {
        updateTheme(XPTheme::LunaOlive);
    } else if (cmd == ID_TRAY_THEME_ROYALE) {
        updateTheme(XPTheme::Royale);
    } else if (cmd == ID_TRAY_THEME_ROYALE_BLUE) {
        updateTheme(XPTheme::RoyaleBlue);
    } else if (cmd == ID_TRAY_THEME_ZUNE) {
        updateTheme(XPTheme::Zune);
    } else if (cmd == ID_TRAY_THEME_CLASSIC) {
        updateTheme(XPTheme::Classic);
    } else if (cmd == ID_TRAY_LANG_PL) {
        updateLang(AppLanguage::Polish);
    } else if (cmd == ID_TRAY_LANG_EN) {
        updateLang(AppLanguage::English);
    } else if (cmd == ID_TRAY_XP_TASKBAR) {
        TaskbarWindow::Get().SetVisible(!xpTaskbar);
    } else if (cmd == ID_TRAY_AUTOSTART) {
        ToggleAutostart(!autostart);
    } else if (cmd == ID_TRAY_EXIT) {
        PostQuitMessage(0);
    }

    DestroyMenu(hLangMenu);
    DestroyMenu(hThemeMenu);
    DestroyMenu(hMenu);
}

static LRESULT CALLBACK HiddenTrayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TRAYICON: {
            if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) {
                POINT pt;
                GetCursorPos(&pt);
                ShowGlobalContextMenu(hWnd, pt);
            } else if (lParam == WM_LBUTTONUP) {
                StartMenu::Get().Toggle();
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == TIMER_TASKBAR_CHECK) {
                if (TaskbarWindow::Get().IsVisible()) {
                    TaskbarWindow::Get().BringToTop();
                }
            }
            return 0;
        }
        case WM_SETTINGCHANGE:
        case WM_DISPLAYCHANGE: {
            TaskbarWindow::Get().UpdatePosition();
            return 0;
        }
        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 1. Single instance check
    HANDLE hMutex = CreateMutexW(NULL, TRUE, L"XPStartMenu_SingleInstance_Mutex_Fatma");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        MessageBoxW(NULL, L"Program XP Start Menu jest już uruchomiony (sprawdź zasobnik systemowy).", L"XP Start Menu", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    // 2. Initialize COM & GDI+
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, NULL);

    // 3. Create hidden window for Tray messages
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = HiddenTrayWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"XPHiddenTrayWindowClass";
    RegisterClassExW(&wc);

    g_hTrayWnd = CreateWindowExW(
        0, L"XPHiddenTrayWindowClass", L"XPStartMenuTray",
        0, 0, 0, 0, 0, HWND_MESSAGE, NULL, hInstance, NULL
    );

    // 4. Create Tray Icon
    auto CreateXPTrayIcon = []() -> HICON {
        HDC hdc = GetDC(NULL);
        HDC memDC = CreateCompatibleDC(hdc);

        BITMAPINFO bmi = { 0 };
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 16;
        bmi.bmiHeader.biHeight = -16;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* pBits = nullptr;
        HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
        HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, hBmp);

        {
            Gdiplus::Graphics g(memDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.Clear(Gdiplus::Color(0, 0, 0, 0));

            // Draw miniature Windows XP Flag
            ThemeManager::DrawWindowsXPFlag(g, 0.0f, 0.0f, 16.0f);
        }

        HBITMAP hMask = CreateBitmap(16, 16, 1, 1, NULL);

        ICONINFO ii = { 0 };
        ii.fIcon = TRUE;
        ii.hbmColor = hBmp;
        ii.hbmMask = hMask;
        HICON hIcon = CreateIconIndirect(&ii);

        DeleteObject(hMask);
        SelectObject(memDC, oldBmp);
        DeleteObject(hBmp);
        DeleteDC(memDC);
        ReleaseDC(NULL, hdc);
        return hIcon;
    };

    g_nid.hWnd = g_hTrayWnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = CreateXPTrayIcon();
    wcscpy_s(g_nid.szTip, L"Menu Start Windows XP (Aktywne)");
    Shell_NotifyIconW(NIM_ADD, &g_nid);

    // 5. Initial app scan (populates left pane programs and icons)
    AppScanner::Get().ScanAllApps();

    // 6. Create Menu and XP Taskbar overlay windows
    StartMenu::Get().Create();
    TaskbarWindow::Get().Create();
    TaskbarWindow::Get().SetVisible(true);

    // 7. Install Low-Level Keyboard Hook
    g_hKeyHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hInstance, 0);

    // 8. Set taskbar polling timer (1 sec)
    SetTimer(g_hTrayWnd, TIMER_TASKBAR_CHECK, 1000, NULL);

    // 9. Main message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // 10. Clean up everything safely
    TaskbarWindow::Get().Destroy();

    if (g_hKeyHook) {
        UnhookWindowsHookEx(g_hKeyHook);
        g_hKeyHook = nullptr;
    }

    Shell_NotifyIconW(NIM_DELETE, &g_nid);
    if (g_nid.hIcon) DestroyIcon(g_nid.hIcon);

    StartButton::Get().Destroy();
    AllProgramsMenu::Get().HideAll();

    Gdiplus::GdiplusShutdown(g_gdiplusToken);
    CoUninitialize();

    if (hMutex) {
        ReleaseMutex(hMutex);
        CloseHandle(hMutex);
    }

    return 0;
}
