#include "taskbar_window.h"
#include "start_button.h"
#include "start_menu.h"
#include "theme_manager.h"
#include "app_scanner.h"
#include "lang_manager.h"
#include <dwmapi.h>
#include <shlobj.h>
#include <filesystem>

namespace fs = std::filesystem;

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "shell32.lib")

#define TIMER_TASKBAR_CLOCK 101

extern void ShowGlobalContextMenu(HWND hWnd, POINT pt);

TaskbarWindow::TaskbarWindow() {}

TaskbarWindow::~TaskbarWindow() {
    Destroy();
}

void TaskbarWindow::LoadPinnedApps() {
    m_pinnedApps.clear();
    wchar_t appData[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, appData))) {
        std::wstring taskbarPath = std::wstring(appData) + L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
        if (fs::exists(taskbarPath)) {
            for (const auto& entry : fs::directory_iterator(taskbarPath)) {
                if (entry.path().extension() == L".lnk") {
                    PinnedAppItem item;
                    item.name = entry.path().stem().wstring();
                    item.path = entry.path().wstring();
                    item.hIcon = AppScanner::ExtractAppIcon(item.path, false, 16);
                    m_pinnedApps.push_back(item);
                }
            }
        }
    }
}

int TaskbarWindow::GetTrayStartX(int screenW) {
    HWND hTray = FindWindowW(L"Shell_TrayWnd", NULL);
    if (hTray) {
        HWND hNotify = FindWindowExW(hTray, NULL, L"TrayNotifyWnd", NULL);
        if (hNotify) {
            RECT rcNotify;
            GetWindowRect(hNotify, &rcNotify);
            if (rcNotify.left > 200 && rcNotify.left < screenW) {
                return rcNotify.left;
            }
        }
    }
    return screenW - 240;
}

bool TaskbarWindow::IsTaskWindow(HWND hWnd) {
    if (!IsWindow(hWnd) || !IsWindowVisible(hWnd)) return false;
    if (GetWindow(hWnd, GW_OWNER) != NULL) return false;

    LONG exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) return false;

    if (hWnd == m_hWnd || hWnd == StartMenu::Get().GetHWND() || hWnd == StartButton::Get().GetHWND()) {
        return false;
    }

    wchar_t cls[64];
    GetClassNameW(hWnd, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        return false;
    }

    int cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
        if (!IsIconic(hWnd)) return false;
    }

    wchar_t title[256];
    if (GetWindowTextW(hWnd, title, 256) <= 0) return false;

    return true;
}

void TaskbarWindow::RefreshTaskList() {
    if (!m_hWnd) return;

    std::vector<TaskItem> newTasks;

    struct EnumContext {
        TaskbarWindow* self;
        std::vector<TaskItem>* tasks;
    } ctx = { this, &newTasks };

    EnumWindows([](HWND hWnd, LPARAM lParam) -> BOOL {
        EnumContext* pCtx = (EnumContext*)lParam;
        if (pCtx->self->IsTaskWindow(hWnd)) {
            TaskItem item;
            item.hWnd = hWnd;

            wchar_t title[256] = { 0 };
            GetWindowTextW(hWnd, title, 256);
            item.title = title;

            HICON hIcon = nullptr;
            SendMessageTimeoutW(hWnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 50, (PDWORD_PTR)&hIcon);
            if (!hIcon) SendMessageTimeoutW(hWnd, WM_GETICON, ICON_SMALL, 0, SMTO_ABORTIFHUNG, 50, (PDWORD_PTR)&hIcon);
            if (!hIcon) hIcon = (HICON)GetClassLongPtrW(hWnd, GCLP_HICONSM);
            if (!hIcon) hIcon = (HICON)GetClassLongPtrW(hWnd, GCLP_HICON);
            item.hIcon = hIcon;

            pCtx->tasks->push_back(item);
        }
        return TRUE;
    }, (LPARAM)&ctx);

    // Calculate layout
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int overlayWidth = GetTrayStartX(screenW);

    int curX = m_startBtnW + 4;

    // 1. Layout pinned icons (compact Quick Launch style: 22px each)
    for (size_t i = 0; i < m_pinnedApps.size(); ++i) {
        m_pinnedApps[i].rect = { curX, 4, curX + 22, m_barHeight - 4 };
        curX += 23;
    }

    if (!m_pinnedApps.empty()) {
        curX += 6; // separator spacing
    }

    // 2. Layout running tasks across remaining space (leaving 75px for right fade transition)
    int fadeTransitionWidth = 75;
    int availW = overlayWidth - curX - fadeTransitionWidth;
    if (availW < 50) availW = overlayWidth - curX - 10;

    int count = (int)newTasks.size();
    if (count > 0) {
        int tileW = availW / count;
        if (tileW > 150) tileW = 150;
        if (tileW < 28) tileW = 28;

        for (int i = 0; i < count; ++i) {
            newTasks[i].rect = { curX, 3, curX + tileW, m_barHeight - 3 };
            curX += tileW + 3;
        }
    }

    m_tasks = newTasks;
    RenderLayeredTaskbar();
}

bool TaskbarWindow::Create() {
    if (m_hWnd) return true;

    HINSTANCE hInstance = GetModuleHandle(NULL);

    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"XPTaskbarWindowClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    RegisterClassExW(&wc);

    LoadPinnedApps();

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    RECT workArea = { 0 };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    int h = screenH - workArea.bottom;
    if (h < 40) h = 48;

    m_barHeight = h;
    m_startBtnW = (ThemeManager::Get().GetCurrentTheme() == XPTheme::Classic) ? 75 : (int)((float)h * (177.0f / 60.0f));

    int overlayWidth = GetTrayStartX(screenW);
    HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", NULL);

    m_hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        L"XPTaskbarWindowClass",
        L"XPTaskbar",
        WS_POPUP | WS_VISIBLE,
        0, screenH - m_barHeight, overlayWidth, m_barHeight,
        hTaskbar, NULL, hInstance, NULL
    );

    if (!m_hWnd) return false;

    // Register Shell Hook to listen to window lifecycle events
    RegisterShellHookWindow(m_hWnd);
    m_wmShellHook = RegisterWindowMessageW(L"SHELLHOOK");

    SetTimer(m_hWnd, TIMER_TASKBAR_CLOCK, 500, NULL);
    UpdatePosition();
    return true;
}

void TaskbarWindow::Destroy() {
    if (m_hWnd) {
        DeregisterShellHookWindow(m_hWnd);
        KillTimer(m_hWnd, TIMER_TASKBAR_CLOCK);
        DestroyWindow(m_hWnd);
        m_hWnd = nullptr;
    }
}

void TaskbarWindow::BringToTop() {
    if (m_hWnd && m_isVisible) {
        SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

void TaskbarWindow::SetVisible(bool visible) {
    m_isVisible = visible;
    if (m_hWnd) {
        if (visible) {
            ShowWindow(m_hWnd, SW_SHOW);
            UpdatePosition();
            RefreshTaskList();
            BringToTop();
        } else {
            ShowWindow(m_hWnd, SW_HIDE);
        }
    }
}

void TaskbarWindow::UpdatePosition() {
    if (!m_hWnd) return;

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    RECT workArea = { 0 };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    int h = screenH - workArea.bottom;
    if (h < 40) {
        APPBARDATA abd = { sizeof(abd) };
        if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
            h = abd.rc.bottom - abd.rc.top;
        }
    }
    if (h < 40) h = 48;

    m_barHeight = h;
    m_startBtnW = (ThemeManager::Get().GetCurrentTheme() == XPTheme::Classic) ? 75 : (int)((float)h * (177.0f / 60.0f));

    int y = screenH - m_barHeight;
    int overlayWidth = GetTrayStartX(screenW);

    SetWindowPos(m_hWnd, HWND_TOPMOST, 0, y, overlayWidth, m_barHeight, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    RenderLayeredTaskbar();
}

void TaskbarWindow::RenderLayeredTaskbar() {
    if (!m_hWnd || !m_isVisible) return;

    RECT rc;
    GetWindowRect(m_hWnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 0 || height <= 0) return;

    HDC hdcScreen = GetDC(NULL);
    HDC memDC = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits = nullptr;
    HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, hBmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        XPTheme theme = ThemeManager::Get().GetCurrentTheme();
        const auto& colors = ThemeManager::Get().Colors();

        // 1. Draw Taskbar Background from 0 to width
        TaskbarRenderer::DrawTaskbarBackground(g, width, height, theme, colors);

        // 2. Draw Start Button seamlessly at the left (0 to m_startBtnW)
        bool isStartActive = (m_isStartPressed || StartMenu::Get().IsVisible());
        TaskbarRenderer::DrawStartButton(g, m_startBtnW, height, isStartActive, m_isStartHovered, theme, colors);

        // 3. Draw Pinned App Icons (Quick Launch)
        for (size_t i = 0; i < m_pinnedApps.size(); ++i) {
            const auto& pApp = m_pinnedApps[i];
            float px = (float)pApp.rect.left;
            float py = (float)pApp.rect.top;
            float pw = (float)(pApp.rect.right - pApp.rect.left);
            float ph = (float)(pApp.rect.bottom - pApp.rect.top);

            bool isHov = (m_hoveredPinnedIndex == (int)i);
            if (isHov) {
                // Draw 3D hover highlight box around pinned icon
                Gdiplus::SolidBrush hovBg(Gdiplus::Color(80, 255, 255, 255));
                g.FillRectangle(&hovBg, px, py, pw, ph);
                Gdiplus::Pen hovPen(Gdiplus::Color(180, 255, 255, 255), 1.0f);
                g.DrawRectangle(&hovPen, px, py, pw, ph);
            }

            if (pApp.hIcon) {
                float ix = px + (pw - 16.0f) / 2.0f;
                float iy = py + (ph - 16.0f) / 2.0f;
                ThemeManager::DrawAlphaIcon(g, pApp.hIcon, ix, iy, 16.0f);
            }
        }

        // Quick Launch separator dots
        if (!m_pinnedApps.empty()) {
            float sepX = (float)m_pinnedApps.back().rect.right + 3.0f;
            Gdiplus::Pen dotPen(Gdiplus::Color(160, 255, 255, 255), 1.0f);
            Gdiplus::Pen darkDotPen(Gdiplus::Color(100, 0, 0, 0), 1.0f);
            for (float dy = 6.0f; dy < (float)height - 6.0f; dy += 4.0f) {
                g.DrawLine(&dotPen, sepX, dy, sepX, dy + 1.0f);
                g.DrawLine(&darkDotPen, sepX + 1.0f, dy, sepX + 1.0f, dy + 1.0f);
            }
        }

        // 4. Draw Task Tiles
        HWND activeWnd = GetForegroundWindow();
        for (int i = 0; i < (int)m_tasks.size(); ++i) {
            bool isActive = (m_tasks[i].hWnd == activeWnd);
            bool isHovered = (m_hoveredIndex == i);
            TaskbarRenderer::DrawTaskTile(g, m_tasks[i], isActive, isHovered, theme, colors);
        }
    }

    POINT ptDst = { rc.left, rc.top };
    POINT ptSrc = { 0, 0 };
    SIZE size = { width, height };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

    UpdateLayeredWindow(m_hWnd, hdcScreen, &ptDst, &size, memDC, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDC, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDC);
    ReleaseDC(NULL, hdcScreen);
}

void TaskbarWindow::OnMouseMove(int x, int y) {
    if (!m_trackingMouse) {
        TRACKMOUSEEVENT tme = { sizeof(tme) };
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = m_hWnd;
        TrackMouseEvent(&tme);
        m_trackingMouse = true;
    }

    bool oldStartHov = m_isStartHovered;
    int oldPinnedHov = m_hoveredPinnedIndex;
    int oldHov = m_hoveredIndex;

    m_isStartHovered = (x < m_startBtnW);
    m_hoveredPinnedIndex = -1;
    m_hoveredIndex = -1;

    if (!m_isStartHovered) {
        // Check pinned apps
        POINT pt = { x, y };
        for (size_t i = 0; i < m_pinnedApps.size(); ++i) {
            if (PtInRect(&m_pinnedApps[i].rect, pt)) {
                m_hoveredPinnedIndex = (int)i;
                break;
            }
        }

        // Check running tasks
        if (m_hoveredPinnedIndex == -1) {
            for (int i = 0; i < (int)m_tasks.size(); ++i) {
                if (PtInRect(&m_tasks[i].rect, pt)) {
                    m_hoveredIndex = i;
                    break;
                }
            }
        }
    }

    if (m_isStartHovered != oldStartHov || m_hoveredPinnedIndex != oldPinnedHov || m_hoveredIndex != oldHov) {
        RenderLayeredTaskbar();
    }
}

void TaskbarWindow::OnMouseLeave() {
    m_trackingMouse = false;
    m_isStartHovered = false;
    m_isStartPressed = false;
    m_hoveredPinnedIndex = -1;
    m_hoveredIndex = -1;
    RenderLayeredTaskbar();
}

void TaskbarWindow::OnLButtonDown(int x, int y) {
    // 1. Clicked on Start Button
    if (x < m_startBtnW) {
        m_isStartPressed = true;
        StartMenu::Get().Toggle();
        RenderLayeredTaskbar();
        return;
    }

    POINT pt = { x, y };

    // 2. Clicked on a Pinned App
    for (size_t i = 0; i < m_pinnedApps.size(); ++i) {
        if (PtInRect(&m_pinnedApps[i].rect, pt)) {
            ShellExecuteW(NULL, L"open", m_pinnedApps[i].path.c_str(), NULL, NULL, SW_SHOWNORMAL);
            return;
        }
    }

    // 3. Clicked on a Task Tile
    for (int i = 0; i < (int)m_tasks.size(); ++i) {
        if (PtInRect(&m_tasks[i].rect, pt)) {
            HWND targetWnd = m_tasks[i].hWnd;
            HWND fg = GetForegroundWindow();

            if (targetWnd == fg) {
                ShowWindow(targetWnd, SW_MINIMIZE);
            } else {
                if (IsIconic(targetWnd)) {
                    ShowWindow(targetWnd, SW_RESTORE);
                }
                SetForegroundWindow(targetWnd);
            }

            RefreshTaskList();
            return;
        }
    }
}

void TaskbarWindow::OnLButtonUp(int x, int y) {
    if (m_isStartPressed) {
        m_isStartPressed = false;
        RenderLayeredTaskbar();
    }
}

void TaskbarWindow::OnRButtonUp(int x, int y) {
    // 1. Check if right clicked on a task tile
    POINT screenPt;
    GetCursorPos(&screenPt);
    POINT pt = { x, y };

    for (int i = 0; i < (int)m_tasks.size(); ++i) {
        if (PtInRect(&m_tasks[i].rect, pt)) {
            HWND targetWnd = m_tasks[i].hWnd;

            HMENU hMenu = CreatePopupMenu();
            InsertMenuW(hMenu, 0, MF_BYPOSITION | MF_STRING, 1, LangManager::Get().GetString(StringId::Restore));
            InsertMenuW(hMenu, 1, MF_BYPOSITION | MF_STRING, 2, LangManager::Get().GetString(StringId::Minimize));
            InsertMenuW(hMenu, 2, MF_BYPOSITION | MF_STRING, 3, LangManager::Get().GetString(StringId::Maximize));
            InsertMenuW(hMenu, 3, MF_BYPOSITION | MF_SEPARATOR, 0, NULL);
            InsertMenuW(hMenu, 4, MF_BYPOSITION | MF_STRING, 4, LangManager::Get().GetString(StringId::Close));

            SetForegroundWindow(m_hWnd);
            int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x, screenPt.y, 0, m_hWnd, NULL);
            DestroyMenu(hMenu);

            if (cmd == 1) {
                ShowWindow(targetWnd, SW_RESTORE);
                SetForegroundWindow(targetWnd);
            } else if (cmd == 2) {
                ShowWindow(targetWnd, SW_MINIMIZE);
            } else if (cmd == 3) {
                ShowWindow(targetWnd, SW_MAXIMIZE);
                SetForegroundWindow(targetWnd);
            } else if (cmd == 4) {
                PostMessageW(targetWnd, WM_CLOSE, 0, 0);
            }

            RefreshTaskList();
            return;
        }
    }

    // 2. Right clicked on Start button, pinned apps or empty taskbar area: show global context menu
    ShowGlobalContextMenu(m_hWnd, screenPt);
}

LRESULT CALLBACK TaskbarWindow::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    TaskbarWindow& self = TaskbarWindow::Get();

    if (msg == self.m_wmShellHook && self.m_wmShellHook != 0) {
        switch (wParam) {
            case HSHELL_WINDOWCREATED:
            case HSHELL_WINDOWDESTROYED:
            case HSHELL_WINDOWACTIVATED:
            case HSHELL_RUDEAPPACTIVATED:
            case HSHELL_REDRAW:
            case HSHELL_FLASH:
                self.RefreshTaskList();
                break;
        }
        return 0;
    }

    switch (msg) {
        case WM_TIMER: {
            if (wParam == TIMER_TASKBAR_CLOCK) {
                self.RefreshTaskList();
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            self.OnMouseMove((short)LOWORD(lParam), (short)HIWORD(lParam));
            return 0;
        case WM_MOUSELEAVE:
            self.OnMouseLeave();
            return 0;
        case WM_LBUTTONDOWN:
            self.OnLButtonDown((short)LOWORD(lParam), (short)HIWORD(lParam));
            return 0;
        case WM_LBUTTONUP:
            self.OnLButtonUp((short)LOWORD(lParam), (short)HIWORD(lParam));
            return 0;
        case WM_RBUTTONUP:
            self.OnRButtonUp((short)LOWORD(lParam), (short)HIWORD(lParam));
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            self.UpdatePosition();
            self.RefreshTaskList();
            return 0;
        case WM_DESTROY:
            self.Destroy();
            return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}
