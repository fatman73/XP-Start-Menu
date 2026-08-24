#include "start_button.h"
#include "theme_manager.h"
#include "start_menu.h"
#include "taskbar_window.h"
#include <shellapi.h>

using namespace Gdiplus;

StartButton::StartButton() {}

StartButton::~StartButton() {
    Destroy();
}

RECT StartButton::GetScreenRect() const {
    RECT rc = { 0 };
    if (m_hWnd && IsWindow(m_hWnd)) {
        GetWindowRect(m_hWnd, &rc);
        rc.right = rc.left + m_btnWidth;
    }
    return rc;
}

void StartButton::BringToTop() {
    if (m_hWnd && IsWindow(m_hWnd)) {
        SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

void StartButton::Redraw() {
    RenderLayeredButton();
}

bool StartButton::Create() {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = ButtonWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"XPStartButtonClass";
    wc.hCursor = LoadCursor(NULL, IDC_HAND);
    wc.hbrBackground = NULL;
    RegisterClassExW(&wc);

    HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", NULL);

    // Layered window with per-pixel alpha transparency
    m_hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        L"XPStartButtonClass",
        L"Start",
        WS_POPUP | WS_VISIBLE,
        0, 0, m_btnWidth, m_btnHeight,
        hTaskbar, NULL, GetModuleHandle(NULL), NULL
    );

    UpdatePosition();
    return (m_hWnd != nullptr);
}

void StartButton::Destroy() {
    if (m_hWnd) {
        DestroyWindow(m_hWnd);
        m_hWnd = nullptr;
    }
}

extern void ShowGlobalContextMenu(HWND hWnd, POINT pt);

void StartButton::UpdatePosition() {
    if (!m_hWnd) return;

    m_enableSearchShield = true;
    APPBARDATA abd = { sizeof(abd) };
    if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
        m_taskbarEdge = abd.uEdge;
        m_taskbarRect = abd.rc;

        int x = abd.rc.left;
        int y = abd.rc.top;
        int h = abd.rc.bottom - abd.rc.top;
        int w = abd.rc.right - abd.rc.left;

        if (m_taskbarEdge == ABE_TOP) {
            // Taskbar at the top of the screen
            x = abd.rc.left;
            y = abd.rc.top;
            if (h < 40) h = 40;
            m_btnHeight = h;
            m_btnWidth = (ThemeManager::Get().GetCurrentTheme() == XPTheme::Classic) ? 75 : (int)(h * 2.65f);
            if (m_btnWidth < 105 && ThemeManager::Get().GetCurrentTheme() != XPTheme::Classic) m_btnWidth = 105;
        } else if (m_taskbarEdge == ABE_BOTTOM) {
            // Taskbar at the bottom of the screen
            x = abd.rc.left;
            y = abd.rc.top;
            if (h < 40) h = 40;
            m_btnHeight = h;
            m_btnWidth = (ThemeManager::Get().GetCurrentTheme() == XPTheme::Classic) ? 75 : (int)(h * 2.65f);
            if (m_btnWidth < 105 && ThemeManager::Get().GetCurrentTheme() != XPTheme::Classic) m_btnWidth = 105;
        } else if (m_taskbarEdge == ABE_LEFT) {
            x = abd.rc.left;
            y = abd.rc.top;
            m_btnWidth = w > 40 ? w : 48;
            m_btnHeight = 40;
        } else if (m_taskbarEdge == ABE_RIGHT) {
            x = abd.rc.left;
            y = abd.rc.top;
            m_btnWidth = w > 40 ? w : 48;
            m_btnHeight = 40;
        }

        m_shieldWidth = m_btnWidth + 125;
        int windowW = m_enableSearchShield ? m_shieldWidth : m_btnWidth;
        SetWindowPos(m_hWnd, HWND_TOPMOST, x, y, windowW, m_btnHeight, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    } else {
        int screenH = GetSystemMetrics(SM_CYSCREEN);
        m_taskbarEdge = ABE_BOTTOM;
        m_btnHeight = 40;
        m_btnWidth = 108;
        m_shieldWidth = m_btnWidth + 125;
        int windowW = m_enableSearchShield ? m_shieldWidth : m_btnWidth;
        SetWindowPos(m_hWnd, HWND_TOPMOST, 0, screenH - 40, windowW, 40, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    }

    RenderLayeredButton();
}

void StartButton::SetMenuVisible(bool visible) {
    m_menuVisible = visible;
    RenderLayeredButton();
}

LRESULT CALLBACK StartButton::ButtonWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    StartButton& btn = StartButton::Get();

    switch (msg) {
        case WM_WINDOWPOSCHANGING: {
            WINDOWPOS* pwp = (WINDOWPOS*)lParam;
            pwp->hwndInsertAfter = HWND_TOPMOST;
            return 0;
        }
        case WM_MOUSEMOVE: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            btn.OnMouseMove(x, y);
            return 0;
        }
        case WM_MOUSELEAVE: {
            btn.OnMouseLeave();
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            btn.OnLButtonDown(x, y);
            return 0;
        }
        case WM_LBUTTONUP: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            btn.OnLButtonUp(x, y);
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT screenPt;
            GetCursorPos(&screenPt);
            ShowGlobalContextMenu(hWnd, screenPt);
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void StartButton::OnMouseMove(int x, int y) {
    if (!m_trackingMouse) {
        TRACKMOUSEEVENT tme = { sizeof(tme) };
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = m_hWnd;
        TrackMouseEvent(&tme);
        m_trackingMouse = true;
    }

    bool wasHovered = m_isHovered;
    m_isHovered = (x < m_btnWidth);
    if (m_isHovered != wasHovered) {
        RenderLayeredButton();
    }
}

void StartButton::OnMouseLeave() {
    m_trackingMouse = false;
    m_isHovered = false;
    m_isPressed = false;
    RenderLayeredButton();
}

void StartButton::OnLButtonDown(int x, int y) {
    if (x < m_btnWidth) {
        m_isPressed = true;
        RenderLayeredButton();
    }
}

void StartButton::OnLButtonUp(int x, int y) {
    if (m_isPressed && x < m_btnWidth) {
        m_isPressed = false;
        RenderLayeredButton();
        StartMenu::Get().Toggle();
    } else {
        m_isPressed = false;
        RenderLayeredButton();
    }
}

void StartButton::RenderLayeredButton() {
    if (!m_hWnd) return;

    bool xpBar = TaskbarWindow::Get().IsVisible();
    int totalWidth = (m_enableSearchShield && !xpBar) ? m_shieldWidth : m_btnWidth;
    int height = m_btnHeight;

    HDC hdcScreen = GetDC(NULL);
    HDC memDC = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = totalWidth;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits = nullptr;
    HBITMAP hBmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, hBmp);

    {
        Graphics g(memDC);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

        // 1. Clear background to transparent
        g.Clear(Color(0, 0, 0, 0));

        // 2. Draw Taskbar Search Shield (smoothly covers sticking out search box with exact Windows taskbar background color)
        if (m_enableSearchShield && totalWidth > m_btnWidth) {
            bool isLight = false;
            DWORD lightVal = 0, szVal = sizeof(lightVal);
            if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"SystemUsesLightTheme", RRF_RT_REG_DWORD, NULL, &lightVal, &szVal) == ERROR_SUCCESS) {
                isLight = (lightVal != 0);
            }
            Color taskbarBg = isLight ? Color(255, 243, 243, 243) : Color(255, 28, 28, 28);
            SolidBrush shieldBrush(taskbarBg);
            g.FillRectangle(&shieldBrush, (float)m_btnWidth - 8.0f, 0.0f, (float)(totalWidth - m_btnWidth + 8.0f), (float)height);
        }

        bool active = (m_isPressed || m_menuVisible);
        XPTheme currentTheme = ThemeManager::Get().GetCurrentTheme();
        const auto& colors = ThemeManager::Get().Colors();

        if (currentTheme == XPTheme::Classic) {
            // Windows Classic 98/2000 Beveled Rectangular Button (8th button in reference image)
            float bx = 2.0f;
            float by = 3.0f;
            float bw = (float)m_btnWidth - 4.0f;
            float bh = (float)height - 6.0f;

            SolidBrush btnBg(Color(255, 212, 208, 200));
            g.FillRectangle(&btnBg, bx, by, bw, bh);

            // Bevel edges
            Pen lightPen(active ? Color(255, 64, 64, 64) : Color(255, 255, 255, 255), 1.0f);
            Pen darkPen(active ? Color(255, 255, 255, 255) : Color(255, 128, 128, 128), 1.0f);
            Pen blackPen(active ? Color(255, 128, 128, 128) : Color(255, 0, 0, 0), 1.0f);

            // Top & Left
            g.DrawLine(&lightPen, bx, by, bx + bw - 1, by);
            g.DrawLine(&lightPen, bx, by, bx, by + bh - 1);
            // Bottom & Right
            g.DrawLine(&darkPen, bx + 1, by + bh - 1, bx + bw - 1, by + bh - 1);
            g.DrawLine(&darkPen, bx + bw - 1, by + 1, bx + bw - 1, by + bh - 1);
            g.DrawLine(&blackPen, bx, by + bh, bx + bw, by + bh);
            g.DrawLine(&blackPen, bx + bw, by, bx + bw, by + bh);

            // Flag and "Start"
            float flagSize = 16.0f;
            float flagX = bx + 4.0f + (active ? 1.0f : 0.0f);
            float flagY = by + (bh - flagSize) / 2.0f + (active ? 1.0f : 0.0f);
            ThemeManager::DrawWindowsXPFlag(g, flagX, flagY, flagSize);

            FontFamily ff(L"Tahoma");
            Font font(&ff, 11, FontStyleBold, UnitPixel);
            SolidBrush textBrush(Color(255, 0, 0, 0));
            float textX = flagX + flagSize + 4.0f;
            float textY = by + (bh - font.GetHeight(&g)) / 2.0f + (active ? 1.0f : 0.0f);
            g.DrawString(L"Start", -1, &font, PointF(textX, textY), &textBrush);

        } else {
            // Authentic Windows XP Luna / Royale / Zune Start Button
            float w = (float)m_btnWidth - 3.0f;
            float h = (float)height - 2.0f;
            float r = h * 0.48f; // Rounded right side

            GraphicsPath btnPath;
            btnPath.StartFigure();
            btnPath.AddLine(0.0f, 1.0f, w - r, 1.0f);
            btnPath.AddArc(w - r * 2.0f, 1.0f, r * 2.0f, h, 270, 90);
            btnPath.AddArc(w - r * 2.0f, 1.0f, r * 2.0f, h, 0, 90);
            btnPath.AddLine(w - r, h + 1.0f, 0.0f, h + 1.0f);
            btnPath.CloseFigure();

            // 1. Theme Gradient
            Color topCol, botCol;
            if (active) {
                topCol = colors.startBtnPressedTop;
                botCol = colors.startBtnPressedBottom;
            } else if (m_isHovered) {
                topCol = colors.startBtnHoverTop;
                botCol = colors.startBtnHoverBottom;
            } else {
                topCol = colors.startBtnTop;
                botCol = colors.startBtnBottom;
            }

            LinearGradientBrush bgBrush(PointF(0, 0.0f), PointF(0, (float)height), topCol, botCol);
            g.FillPath(&bgBrush, &btnPath);

            // 2. Authentic 3D Glass Dome Gloss (softly embedded inside the button body without edge artifacts)
            if (!active) {
                GraphicsPath glossPath;
                float gw = w - r * 0.4f;
                float gh = h * 0.45f;
                glossPath.StartFigure();
                glossPath.AddLine(0.0f, 3.5f, gw - 8.0f, 3.5f);
                glossPath.AddBezier(gw - 8.0f, 3.5f, gw, gh * 0.35f, gw - 4.0f, gh, 0.0f, gh);
                glossPath.CloseFigure();

                LinearGradientBrush glossBrush(PointF(0, 3.5f), PointF(0, gh), 
                    m_isHovered ? Color(130, 255, 255, 255) : Color(90, 255, 255, 255), 
                    Color(0, 255, 255, 255));
                g.FillPath(&glossBrush, &glossPath);
            }

            // 3. Dark Outer Border (matches theme dark edge)
            Pen outerPen(colors.startBtnBorder, 1.0f);
            g.DrawPath(&outerPen, &btnPath);

            // 5. Windows XP 4-color wave flag logo
            float flagSize = (float)height * 0.64f;
            if (flagSize > 25.0f) flagSize = 25.0f;
            float flagX = 7.0f;
            float flagY = ((float)height - flagSize) / 2.0f + (active ? 1.0f : 0.0f);
            ThemeManager::DrawWindowsXPFlag(g, flagX, flagY, flagSize);

            // 6. "start" Text
            FontFamily ff(L"Franklin Gothic Medium");
            Font* pFont = new Font(&ff, (float)(height * 0.42f), FontStyleBold | FontStyleItalic, UnitPixel);
            if (pFont->GetLastStatus() != Ok) {
                delete pFont;
                FontFamily ffAlt(L"Segoe UI");
                pFont = new Font(&ffAlt, (float)(height * 0.40f), FontStyleBold | FontStyleItalic, UnitPixel);
            }

            float textX = flagX + flagSize + 5.0f;
            float textY = ((float)height - pFont->GetHeight(&g)) / 2.0f + (active ? 1.0f : 0.0f);

            // Text Shadow
            SolidBrush shadowBrush(colors.startBtnTextShadow);
            g.DrawString(L"start", -1, pFont, PointF(textX + 1.2f, textY + 1.2f), &shadowBrush);

            // Main Text
            SolidBrush textBrush(colors.startBtnText);
            g.DrawString(L"start", -1, pFont, PointF(textX, textY), &textBrush);

            delete pFont;
        }
    }

    RECT rc;
    GetWindowRect(m_hWnd, &rc);
    POINT ptDst = { rc.left, rc.top };
    POINT ptSrc = { 0, 0 };
    SIZE size = { totalWidth, height };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

    UpdateLayeredWindow(m_hWnd, hdcScreen, &ptDst, &size, memDC, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(memDC, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(memDC);
    ReleaseDC(NULL, hdcScreen);
}
