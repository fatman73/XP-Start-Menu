#include "all_programs_menu.h"
#include "theme_manager.h"
#include <algorithm>

using namespace Gdiplus;

static const int ITEM_HEIGHT = 28;
static const int MENU_WIDTH = 260;
static const UINT_PTR TIMER_SUBMENU = 101;

AllProgramsMenu::AllProgramsMenu() {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = MenuWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"XPAllProgramsMenuClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    RegisterClassExW(&wc);
}

AllProgramsMenu::~AllProgramsMenu() {
    HideAll();
}

bool AllProgramsMenu::IsVisible() const {
    return !m_levels.empty() && m_levels[0].hWnd && IsWindow(m_levels[0].hWnd) && IsWindowVisible(m_levels[0].hWnd);
}

void AllProgramsMenu::HideAll() {
    for (auto& level : m_levels) {
        if (level.hWnd && IsWindow(level.hWnd)) {
            DestroyWindow(level.hWnd);
        }
    }
    m_levels.clear();
}

void AllProgramsMenu::Hide() {
    HideAll();
}

void AllProgramsMenu::Show(HWND hParent, int x, int y, int height, const std::vector<AppItem>& items, int level) {
    m_hParent = hParent;

    // Truncate any levels above this level
    while ((int)m_levels.size() > level) {
        if (m_levels.back().hWnd && IsWindow(m_levels.back().hWnd)) {
            DestroyWindow(m_levels.back().hWnd);
        }
        m_levels.pop_back();
    }

    if (items.empty()) return;

    int totalH = (int)items.size() * ITEM_HEIGHT + 6;
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int screenW = GetSystemMetrics(SM_CXSCREEN);

    if (totalH > screenH - 50) totalH = screenH - 50;

    int menuY = y;
    if (menuY + totalH > screenH - 10) {
        menuY = screenH - totalH - 10;
    }
    if (menuY < 10) menuY = 10;

    int menuX = x;
    if (menuX + MENU_WIDTH > screenW - 10) {
        // Pop to left
        menuX = x - MENU_WIDTH;
    }

    MenuLevel lvl;
    lvl.items = items;
    lvl.hoverIndex = -1;
    lvl.scrollOffset = 0;
    lvl.x = menuX;
    lvl.y = menuY;
    lvl.w = MENU_WIDTH;
    lvl.h = totalH;

    lvl.hWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        L"XPAllProgramsMenuClass",
        L"",
        WS_POPUP | WS_VISIBLE,
        menuX, menuY, MENU_WIDTH, totalH,
        hParent, NULL, GetModuleHandle(NULL), this
    );

    m_levels.push_back(lvl);
    InvalidateRect(lvl.hWnd, NULL, FALSE);
}

LRESULT CALLBACK AllProgramsMenu::MenuWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    AllProgramsMenu& menu = AllProgramsMenu::Get();

    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            menu.OnPaint(hWnd, hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            menu.OnMouseMove(hWnd, x, y);
            return 0;
        }
        case WM_MOUSELEAVE: {
            menu.OnMouseLeave(hWnd);
            return 0;
        }
        case WM_LBUTTONUP: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            menu.OnLButtonUp(hWnd, x, y);
            return 0;
        }
        case WM_TIMER: {
            menu.OnTimer(hWnd, wParam);
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void AllProgramsMenu::OnPaint(HWND hWnd, HDC hdc) {
    int lvlIdx = -1;
    for (size_t i = 0; i < m_levels.size(); ++i) {
        if (m_levels[i].hWnd == hWnd) {
            lvlIdx = (int)i;
            break;
        }
    }
    if (lvlIdx == -1) return;

    const auto& lvl = m_levels[lvlIdx];
    RECT rc;
    GetClientRect(hWnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

    Graphics g(memDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

    const auto& colors = ThemeManager::Get().Colors();

    // 1. Background (White)
    SolidBrush bgBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&bgBrush, 0, 0, width, height);

    // Left decorative bar (Luna soft gray/blue margin for icons)
    SolidBrush gutterBrush(Color(255, 245, 247, 252));
    g.FillRectangle(&gutterBrush, 1, 1, 28, height - 2);

    FontFamily ff(L"Tahoma");
    Font itemFont(&ff, 11, FontStyleRegular, UnitPixel);

    StringFormat textFormat;
    textFormat.SetLineAlignment(StringAlignmentCenter);
    textFormat.SetTrimming(StringTrimmingEllipsisCharacter);
    textFormat.SetFormatFlags(StringFormatFlagsNoWrap);

    // 2. Render Items
    for (size_t i = 0; i < lvl.items.size(); ++i) {
        const auto& item = lvl.items[i];
        float itemY = 3.0f + (float)i * ITEM_HEIGHT;
        if (itemY + ITEM_HEIGHT > height) break;

        bool isHover = (lvl.hoverIndex == (int)i);

        if (isHover) {
            RectF hovRect(2.0f, itemY, (float)width - 4.0f, (float)ITEM_HEIGHT);
            LinearGradientBrush hovBrush(hovRect, colors.leftPaneHoverBg, colors.leftPaneHoverBorder, LinearGradientModeVertical);
            g.FillRectangle(&hovBrush, hovRect);
            Pen hovPen(colors.leftPaneHoverBorder, 1.0f);
            g.DrawRectangle(&hovPen, hovRect.X, hovRect.Y, hovRect.Width, hovRect.Height);
        }

        // Draw Icon using true 32-bit alpha transparency (no black background)
        float iconX = 6.0f;
        float iconY = itemY + (ITEM_HEIGHT - 20.0f) / 2.0f;
        if (item.hIcon) {
            ThemeManager::DrawAlphaIcon(g, item.hIcon, iconX, iconY, 20.0f);
        } else if (item.isFolder) {
            ThemeManager::DrawYellowFolderIcon(g, iconX, iconY, 20.0f);
        } else {
            ThemeManager::DrawAppIconFallback(g, iconX, iconY, 20.0f, item.name);
        }

        // Text
        RectF textRect(34.0f, itemY, (float)width - 55.0f, (float)ITEM_HEIGHT);
        SolidBrush textBrush(isHover ? colors.leftPaneHoverText : colors.leftPaneText);
        g.DrawString(item.name.c_str(), -1, &itemFont, textRect, &textFormat, &textBrush);

        // Arrow for subfolders `▶`
        if (item.isFolder) {
            Font arrowFont(&ff, 9, FontStyleRegular, UnitPixel);
            RectF arrowRect((float)width - 20.0f, itemY, 16.0f, (float)ITEM_HEIGHT);
            g.DrawString(L"▶", -1, &arrowFont, arrowRect, &textFormat, &textBrush);
        }
    }

    // Outer Border
    Pen outPen(colors.outerBorder, 1.0f);
    g.DrawRectangle(&outPen, 0, 0, width - 1, height - 1);

    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void AllProgramsMenu::OnMouseMove(HWND hWnd, int x, int y) {
    int lvlIdx = -1;
    for (size_t i = 0; i < m_levels.size(); ++i) {
        if (m_levels[i].hWnd == hWnd) {
            lvlIdx = (int)i;
            break;
        }
    }
    if (lvlIdx == -1) return;

    if (!m_trackingMouse) {
        TRACKMOUSEEVENT tme = { sizeof(tme) };
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = hWnd;
        TrackMouseEvent(&tme);
        m_trackingMouse = true;
    }

    auto& lvl = m_levels[lvlIdx];
    int newHover = (y - 3) / ITEM_HEIGHT;
    if (newHover < 0 || newHover >= (int)lvl.items.size()) {
        newHover = -1;
    }

    if (newHover != lvl.hoverIndex) {
        lvl.hoverIndex = newHover;
        InvalidateRect(hWnd, NULL, FALSE);

        // Reset and set submenu timer
        KillTimer(hWnd, TIMER_SUBMENU);
        m_pendingSubmenuIndex = newHover;
        m_activeLevel = lvlIdx;
        SetTimer(hWnd, TIMER_SUBMENU, 250, NULL);
    }
}

void AllProgramsMenu::OnMouseLeave(HWND hWnd) {
    m_trackingMouse = false;
    for (auto& lvl : m_levels) {
        if (lvl.hWnd == hWnd) {
            // Keep hover if submenu is active
        }
    }
}

void AllProgramsMenu::OnTimer(HWND hWnd, UINT_PTR timerId) {
    if (timerId == TIMER_SUBMENU) {
        KillTimer(hWnd, TIMER_SUBMENU);

        if (m_activeLevel < (int)m_levels.size() && m_pendingSubmenuIndex >= 0) {
            auto& lvl = m_levels[m_activeLevel];
            if (m_pendingSubmenuIndex < (int)lvl.items.size()) {
                const auto& item = lvl.items[m_pendingSubmenuIndex];
                if (item.isFolder && !item.children.empty()) {
                    // Spawn child submenu
                    RECT rc;
                    GetWindowRect(hWnd, &rc);
                    int subX = rc.right - 2;
                    int subY = rc.top + 3 + m_pendingSubmenuIndex * ITEM_HEIGHT;
                    Show(m_hParent, subX, subY, 300, item.children, m_activeLevel + 1);
                } else {
                    // Close submenus above this level
                    while ((int)m_levels.size() > m_activeLevel + 1) {
                        if (m_levels.back().hWnd && IsWindow(m_levels.back().hWnd)) {
                            DestroyWindow(m_levels.back().hWnd);
                        }
                        m_levels.pop_back();
                    }
                }
            }
        }
    }
}

void AllProgramsMenu::OnLButtonUp(HWND hWnd, int x, int y) {
    int lvlIdx = -1;
    for (size_t i = 0; i < m_levels.size(); ++i) {
        if (m_levels[i].hWnd == hWnd) {
            lvlIdx = (int)i;
            break;
        }
    }
    if (lvlIdx == -1) return;

    auto& lvl = m_levels[lvlIdx];
    int clickedIdx = (y - 3) / ITEM_HEIGHT;
    if (clickedIdx >= 0 && clickedIdx < (int)lvl.items.size()) {
        const auto& item = lvl.items[clickedIdx];
        if (item.isFolder) {
            // Expand immediate
            RECT rc;
            GetWindowRect(hWnd, &rc);
            int subX = rc.right - 2;
            int subY = rc.top + 3 + clickedIdx * ITEM_HEIGHT;
            Show(m_hParent, subX, subY, 300, item.children, lvlIdx + 1);
        } else {
            // Launch app and hide everything
            AppScanner::LaunchApp(item);
            HideAll();
            // Send close message to parent Start menu
            if (m_hParent && IsWindow(m_hParent)) {
                PostMessage(m_hParent, WM_CLOSE, 0, 0);
            }
        }
    }
}
