#include "shutdown_dialog.h"
#include "theme_manager.h"
#include "lang_manager.h"
#include <powrprof.h>
#pragma comment(lib, "powrprof.lib")

using namespace Gdiplus;

static ShutdownDialog* g_pCurrentDialog = nullptr;

void ShutdownDialog::Show(HWND hParent) {
    ShutdownDialog dlg(hParent);
    dlg.CreateWindows();

    // Modal message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            dlg.ExecuteAction(0); // Cancel
            break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);

        if (!IsWindow(dlg.m_hDlg)) {
            break;
        }
    }
}

ShutdownDialog::ShutdownDialog(HWND hParent) : m_hParent(hParent) {
    g_pCurrentDialog = this;
}

ShutdownDialog::~ShutdownDialog() {
    if (m_hDlg && IsWindow(m_hDlg)) DestroyWindow(m_hDlg);
    if (m_hOverlay && IsWindow(m_hOverlay)) DestroyWindow(m_hOverlay);
    g_pCurrentDialog = nullptr;
}

LRESULT CALLBACK ShutdownDialog::OverlayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONDOWN) {
        if (g_pCurrentDialog) {
            g_pCurrentDialog->ExecuteAction(0);
        }
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK ShutdownDialog::DialogWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (!g_pCurrentDialog) return DefWindowProc(hWnd, msg, wParam, lParam);

    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            g_pCurrentDialog->OnPaint(hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            g_pCurrentDialog->OnMouseMove(x, y);
            return 0;
        }
        case WM_MOUSELEAVE: {
            g_pCurrentDialog->m_trackingMouse = false;
            g_pCurrentDialog->m_hoverButton = -1;
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            g_pCurrentDialog->OnLButtonDown(x, y);
            return 0;
        }
        case WM_LBUTTONUP: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            g_pCurrentDialog->OnLButtonUp(x, y);
            return 0;
        }
        case WM_KEYDOWN: {
            g_pCurrentDialog->OnKeyDown(wParam);
            return 0;
        }
        case WM_CLOSE: {
            g_pCurrentDialog->ExecuteAction(0);
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void ShutdownDialog::CreateWindows() {
    HINSTANCE hInstance = GetModuleHandle(NULL);

    // Register overlay class
    WNDCLASSEXW wco = { sizeof(wco) };
    wco.lpfnWndProc = OverlayWndProc;
    wco.hInstance = hInstance;
    wco.lpszClassName = L"XPShutdownOverlayClass";
    wco.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassExW(&wco);

    // Register dialog class
    WNDCLASSEXW wcd = { sizeof(wcd) };
    wcd.lpfnWndProc = DialogWndProc;
    wcd.hInstance = hInstance;
    wcd.lpszClassName = L"XPShutdownDialogClass";
    wcd.hbrBackground = NULL;
    wcd.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassExW(&wcd);

    // Full screen overlay with 65% black opacity
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    m_hOverlay = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"XPShutdownOverlayClass",
        L"",
        WS_POPUP | WS_VISIBLE,
        0, 0, screenW, screenH,
        NULL, NULL, hInstance, NULL
    );
    SetLayeredWindowAttributes(m_hOverlay, 0, 160, LWA_ALPHA);

    // Dialog window in screen center
    int dlgW = 420;
    int dlgH = 220;
    int dlgX = (screenW - dlgW) / 2;
    int dlgY = (screenH - dlgH) / 2;

    m_hDlg = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_DLGMODALFRAME,
        L"XPShutdownDialogClass",
        L"Wyłącz komputer",
        WS_POPUP | WS_VISIBLE,
        dlgX, dlgY, dlgW, dlgH,
        m_hOverlay, NULL, hInstance, NULL
    );

    SetForegroundWindow(m_hDlg);
    SetFocus(m_hDlg);
}

void ShutdownDialog::OnPaint(HDC hdc) {
    RECT rc;
    GetClientRect(m_hDlg, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    // Double buffering
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

    Graphics g(memDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

    const auto& colors = ThemeManager::Get().Colors();

    // 1. Header (Dark blue gradient with XP logo)
    int headerH = 45;
    RectF headerRect(0, 0, (float)width, (float)headerH);
    LinearGradientBrush headBrush(headerRect, colors.headerGradTop, colors.headerGradBottom, LinearGradientModeVertical);
    g.FillRectangle(&headBrush, headerRect);

    // Header Title
    FontFamily ff(L"Tahoma");
    Font titleFont(&ff, 12, FontStyleBold, UnitPixel);
    SolidBrush whiteBrush(Color(255, 255, 255, 255));
    g.DrawString(LangManager::Get().GetString(StringId::ShutdownTitle), -1, &titleFont, PointF(14.0f, 13.0f), &whiteBrush);

    // Windows XP Flag in top right
    ThemeManager::DrawWindowsXPFlag(g, (float)width - 45.0f, 10.0f, 26.0f);

    // Orange divider line
    Pen orgPen(colors.orangeDivider, 2.0f);
    g.DrawLine(&orgPen, 0.0f, (float)headerH, (float)width, (float)headerH);

    // 2. Body Area (Soft Luna Blue)
    RectF bodyRect(0, (float)headerH, (float)width, (float)(height - headerH));
    SolidBrush bodyBrush(colors.rightPaneBg);
    g.FillRectangle(&bodyBrush, bodyRect);

    // Draw 3 Big Buttons:
    // 0: Standby (x=50), 1: Turn Off (x=170), 2: Restart (x=290)
    struct BtnInfo {
        int id;
        float x;
        const wchar_t* title;
    };
    BtnInfo btns[3] = {
        { 0, 50.0f,  LangManager::Get().GetString(StringId::StandBy) },
        { 1, 175.0f, LangManager::Get().GetString(StringId::TurnOff) },
        { 2, 300.0f, LangManager::Get().GetString(StringId::Restart) }
    };

    Font btnFont(&ff, 11, FontStyleRegular, UnitPixel);
    StringFormat centerFormat;
    centerFormat.SetAlignment(StringAlignmentCenter);
    centerFormat.SetLineAlignment(StringAlignmentNear);

    for (int i = 0; i < 3; ++i) {
        float bx = btns[i].x;
        float by = (float)headerH + 20.0f;
        float bsize = 48.0f;

        // Hover highlight circle
        if (m_hoverButton == btns[i].id) {
            RectF glowRect(bx - 6, by - 6, bsize + 12, bsize + 12);
            SolidBrush glowBrush(Color(70, 255, 255, 255));
            g.FillEllipse(&glowBrush, glowRect);
            Pen glowPen(Color(180, 255, 255, 255), 1.5f);
            g.DrawEllipse(&glowPen, glowRect);
        }

        // Draw Icon
        if (btns[i].id == 0) {
            ThemeManager::DrawStandbyIcon(g, bx, by, bsize);
        } else if (btns[i].id == 1) {
            ThemeManager::DrawPowerIcon(g, bx, by, bsize);
        } else if (btns[i].id == 2) {
            ThemeManager::DrawRestartIcon(g, bx, by, bsize);
        }

        // Text
        RectF textRect(bx - 35.0f, by + bsize + 10.0f, bsize + 70.0f, 35.0f);
        SolidBrush textBrush(colors.rightPaneText);
        g.DrawString(btns[i].title, -1, &btnFont, textRect, &centerFormat, &textBrush);
    }

    // 3. Cancel Button at bottom right
    float canW = 85.0f;
    float canH = 26.0f;
    float canX = (float)width - canW - 20.0f;
    float canY = (float)height - canH - 12.0f;

    RectF canRect(canX, canY, canW, canH);
    LinearGradientBrush canBrush(canRect, 
        (m_hoverButton == 3) ? Color(255, 255, 255, 255) : Color(255, 245, 245, 245),
        (m_hoverButton == 3) ? Color(255, 230, 235, 245) : Color(255, 215, 220, 230),
        LinearGradientModeVertical);
    ThemeManager::FillRoundedRect(g, canBrush, canX, canY, canW, canH, 3.0f);
    Pen canPen(Color(255, 0, 60, 150), 1.0f);
    ThemeManager::DrawRoundedRect(g, canPen, canX, canY, canW, canH, 3.0f);

    StringFormat canFormat;
    canFormat.SetAlignment(StringAlignmentCenter);
    canFormat.SetLineAlignment(StringAlignmentCenter);
    SolidBrush canTextBrush(Color(255, 0, 0, 0));
    g.DrawString(LangManager::Get().GetString(StringId::Cancel), -1, &btnFont, canRect, &canFormat, &canTextBrush);

    // Outer Dialog Border
    Pen outBorder(colors.outerBorder, 1.5f);
    g.DrawRectangle(&outBorder, 0, 0, width - 1, height - 1);

    // Copy to screen
    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void ShutdownDialog::OnMouseMove(int x, int y) {
    if (!m_trackingMouse) {
        TRACKMOUSEEVENT tme = { sizeof(tme) };
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = m_hDlg;
        TrackMouseEvent(&tme);
        m_trackingMouse = true;
    }

    int oldHover = m_hoverButton;
    m_hoverButton = -1;

    // Check 3 round buttons
    float by = 65.0f;
    float bsize = 48.0f;
    float xs[3] = { 50.0f, 175.0f, 300.0f };
    for (int i = 0; i < 3; ++i) {
        if (x >= xs[i] - 15 && x <= xs[i] + bsize + 15 && y >= by && y <= by + bsize + 30) {
            m_hoverButton = i;
            break;
        }
    }

    // Check Cancel button
    RECT rc;
    GetClientRect(m_hDlg, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (x >= width - 105 && x <= width - 20 && y >= height - 38 && y <= height - 12) {
        m_hoverButton = 3;
    }

    if (oldHover != m_hoverButton) {
        InvalidateRect(m_hDlg, NULL, FALSE);
    }
}

void ShutdownDialog::OnLButtonDown(int x, int y) {
    m_pressedButton = m_hoverButton;
}

void ShutdownDialog::OnLButtonUp(int x, int y) {
    if (m_hoverButton != -1 && m_hoverButton == m_pressedButton) {
        ExecuteAction(m_hoverButton);
    }
    m_pressedButton = -1;
}

void ShutdownDialog::OnKeyDown(WPARAM key) {
    if (key == VK_ESCAPE) {
        ExecuteAction(0);
    } else if (key == 'S' || key == 's') {
        ExecuteAction(0); // Standby
    } else if (key == 'W' || key == 'w' || key == 'U' || key == 'u') {
        ExecuteAction(1); // Turn off
    } else if (key == 'R' || key == 'r') {
        ExecuteAction(2); // Restart
    }
}

void ShutdownDialog::ExecuteAction(int action) {
    // Destroy dialog and overlay first
    if (m_hDlg && IsWindow(m_hDlg)) DestroyWindow(m_hDlg);
    if (m_hOverlay && IsWindow(m_hOverlay)) DestroyWindow(m_hOverlay);

    if (action == 0 && m_hoverButton != 3) {
        // StandBy
        SetSuspendState(FALSE, TRUE, FALSE);
    } else if (action == 1) {
        // Turn Off
        ShellExecuteW(NULL, L"open", L"shutdown.exe", L"/s /t 0", NULL, SW_HIDE);
    } else if (action == 2) {
        // Restart
        ShellExecuteW(NULL, L"open", L"shutdown.exe", L"/r /t 0", NULL, SW_HIDE);
    }
    // action == 3 or Cancel simply closes
}
