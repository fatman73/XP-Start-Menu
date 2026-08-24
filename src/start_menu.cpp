#include "start_menu.h"
#include "start_button.h"
#include "all_programs_menu.h"
#include "shutdown_dialog.h"
#include "theme_manager.h"
#include <shellapi.h>
#include <shlobj.h>
#include <filesystem>

using namespace Gdiplus;
namespace fs = std::filesystem;

StartMenu::StartMenu() {}

StartMenu::~StartMenu() {
    if (m_hWnd && IsWindow(m_hWnd)) {
        DestroyWindow(m_hWnd);
        m_hWnd = nullptr;
    }
}

bool StartMenu::Create() {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"XPStartMenuWindowClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    RegisterClassExW(&wc);

    m_hWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"XPStartMenuWindowClass",
        L"Start Menu",
        WS_POPUP,
        0, 0, m_menuW, m_menuH,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    return (m_hWnd != nullptr);
}

void StartMenu::PositionMenu() {
    if (!m_hWnd) return;

    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int screenW = GetSystemMetrics(SM_CXSCREEN);

    RECT workArea = { 0 };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    int barHeight = screenH - workArea.bottom;
    if (barHeight < 40) {
        APPBARDATA abd = { sizeof(abd) };
        if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
            barHeight = abd.rc.bottom - abd.rc.top;
        }
    }
    if (barHeight < 40) barHeight = 48;

    int menuX = 0;
    int menuY = screenH - barHeight - m_menuH;
    if (menuY < 0) menuY = 0;

    SetWindowPos(m_hWnd, HWND_TOPMOST, menuX, menuY, m_menuW, m_menuH, SWP_SHOWWINDOW);

    // Rounded top corners, flat perpendicular bottom touching taskbar & Start button
    HRGN hRgnTop = CreateRoundRectRgn(0, 0, m_menuW + 1, m_menuH + 1, 16, 16);
    HRGN hRgnBottom = CreateRectRgn(0, m_menuH / 2, m_menuW + 1, m_menuH + 1);
    HRGN hFinal = CreateRectRgn(0, 0, m_menuW, m_menuH);
    CombineRgn(hFinal, hRgnTop, hRgnBottom, RGN_OR);
    DeleteObject(hRgnTop);
    DeleteObject(hRgnBottom);
    SetWindowRgn(m_hWnd, hFinal, TRUE);
}

std::vector<AppItem> StartMenu::GetRecentDocuments() {
    std::vector<AppItem> recents;
    wchar_t recentPath[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_RECENT, NULL, 0, recentPath))) {
        if (fs::exists(recentPath)) {
            for (const auto& entry : fs::directory_iterator(recentPath)) {
                if (entry.is_regular_file()) {
                    AppItem item;
                    item.name = entry.path().stem().wstring();
                    item.path = entry.path().wstring();
                    item.isFolder = false;
                    item.isUWP = false;
                    item.hIcon = AppScanner::ExtractAppIcon(item.path, false, 16);
                    recents.push_back(item);
                    if (recents.size() >= 15) break;
                }
            }
        }
    }
    return recents;
}

void StartMenu::Show() {
    if (!m_hWnd) Create();

    m_searchQuery.clear();
    m_isSearching = false;
    m_searchResults.clear();
    m_hoverZoneIndex = -1;

    PositionMenu();
    ShowWindow(m_hWnd, SW_SHOW);
    SetForegroundWindow(m_hWnd);
    SetFocus(m_hWnd);
    m_isVisible = true;

    StartButton::Get().SetMenuVisible(true);
    InvalidateRect(m_hWnd, NULL, FALSE);
}

void StartMenu::Hide() {
    if (m_isVisible) {
        AllProgramsMenu::Get().HideAll();
        ShowWindow(m_hWnd, SW_HIDE);
        m_isVisible = false;
        StartButton::Get().SetMenuVisible(false);
    }
}

void StartMenu::Toggle() {
    if (m_isVisible) {
        Hide();
    } else {
        Show();
    }
}

bool StartMenu::IsVisible() const {
    return m_isVisible && m_hWnd && IsWindowVisible(m_hWnd);
}

LRESULT CALLBACK StartMenu::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    StartMenu& menu = StartMenu::Get();

    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            menu.OnPaint(hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            menu.OnMouseMove(x, y);
            return 0;
        }
        case WM_MOUSELEAVE: {
            menu.OnMouseLeave();
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            menu.OnLButtonDown(x, y);
            return 0;
        }
        case WM_LBUTTONUP: {
            int x = (short)LOWORD(lParam);
            int y = (short)HIWORD(lParam);
            menu.OnLButtonUp(x, y);
            return 0;
        }
        case WM_CHAR: {
            menu.OnChar((wchar_t)wParam);
            return 0;
        }
        case WM_KEYDOWN: {
            menu.OnKeyDown(wParam);
            return 0;
        }
        case WM_ACTIVATE: {
            menu.OnActivate(wParam);
            return 0;
        }
        case WM_CLOSE: {
            menu.Hide();
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void StartMenu::OnPaint(HDC hdc) {
    RECT rc;
    GetClientRect(m_hWnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

    Graphics g(memDC);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

    const auto& colors = ThemeManager::Get().Colors();
    m_hitZones.clear();

    FontFamily ff(L"Tahoma");
    Font titleFont(&ff, 14, FontStyleBold, UnitPixel);
    Font boldFont(&ff, 11, FontStyleBold, UnitPixel);
    Font regularFont(&ff, 11, FontStyleRegular, UnitPixel);
    Font arrowSmallFont(&ff, 8, FontStyleRegular, UnitPixel);

    StringFormat textFormat;
    textFormat.SetLineAlignment(StringAlignmentCenter);
    textFormat.SetTrimming(StringTrimmingEllipsisCharacter);
    textFormat.SetFormatFlags(StringFormatFlagsNoWrap);

    RECT btnRc = StartButton::Get().GetScreenRect();
    UINT edge = StartButton::Get().GetTaskbarEdge();
    bool isTopTaskbar = (edge == ABE_TOP || btnRc.top < 100);

    // ----------------------------------------------------
    // 1. TOP HEADER (Blue Luna gradient with User Avatar)
    // ----------------------------------------------------
    RectF headerRect(0, 0, (float)width, (float)m_headerH);
    LinearGradientBrush headBrush(headerRect, colors.headerGradTop, colors.headerGradBottom, LinearGradientModeVertical);
    if (isTopTaskbar) {
        // Flat top touching the taskbar at the top
        g.FillRectangle(&headBrush, 0.0f, 0.0f, (float)width, (float)m_headerH);
    } else {
        // Rounded top corners when taskbar is at the bottom
        ThemeManager::FillTopRoundedRect(g, headBrush, 0.0f, 0.0f, (float)width, (float)m_headerH, 8.0f);
    }

    // User Avatar Frame (Top Left)
    HBITMAP hAvatar = AppScanner::Get().GetUserAvatarBitmap();
    ThemeManager::DrawUserAvatarFrame(g, 9.0f, 6.0f, 42.0f, hAvatar);

    // User Name Text
    std::wstring userName = AppScanner::Get().GetUserDisplayName();
    SolidBrush whiteBrush(colors.headerText);
    g.DrawString(userName.c_str(), -1, &titleFont, PointF(58.0f, 18.0f), &whiteBrush);

    // Orange Divider Line below header
    Pen orgPen(colors.orangeDivider, 2.0f);
    g.DrawLine(&orgPen, 0.0f, (float)m_headerH, (float)width, (float)m_headerH);

    // ----------------------------------------------------
    // 2. LEFT PANE (White background)
    // ----------------------------------------------------
    int bodyH = height - m_headerH - m_footerH;
    int bodyY = m_headerH;
    RectF leftRect(0, (float)bodyY, (float)m_leftPaneW, (float)bodyH);
    SolidBrush leftBg(colors.leftPaneBg);
    g.FillRectangle(&leftBg, leftRect);

    float curY = (float)bodyY + 6.0f;

    if (m_isSearching) {
        // Render Search Results
        Font searchHdr(&ff, 10, FontStyleBold, UnitPixel);
        SolidBrush grayText(Color(255, 100, 100, 100));
        g.DrawString(L"Wyniki:", -1, &searchHdr, PointF(8.0f, curY), &grayText);
        curY += 18.0f;

        for (size_t i = 0; i < m_searchResults.size(); ++i) {
            const auto& app = m_searchResults[i];
            float itemH = 30.0f;
            if (curY + itemH > (float)(bodyY + bodyH - 35)) break;

            int zoneIdx = (int)m_hitZones.size();
            HitZone hz = { { 3, (int)curY, m_leftPaneW - 3, (int)(curY + itemH) }, MenuItemType::LeftSearchResult, (int)i };
            m_hitZones.push_back(hz);

            bool isHov = (m_hoverZoneIndex == zoneIdx);
            if (isHov) {
                RectF hovRect(3.0f, curY, (float)m_leftPaneW - 6.0f, itemH);
                LinearGradientBrush hovBrush(hovRect, colors.leftPaneHoverBg, colors.leftPaneHoverBorder, LinearGradientModeVertical);
                g.FillRectangle(&hovBrush, hovRect);
            }

            if (app.hIcon) {
                ThemeManager::DrawAlphaIcon(g, app.hIcon, 6.0f, curY + 3.0f, 24.0f);
            } else {
                ThemeManager::DrawAppIconFallback(g, 6.0f, curY + 3.0f, 24.0f, app.name);
            }

            RectF nameRect(34.0f, curY, (float)m_leftPaneW - 40.0f, itemH);
            SolidBrush tBrush(isHov ? colors.leftPaneHoverText : colors.leftPaneText);
            g.DrawString(app.name.c_str(), -1, &regularFont, nameRect, &textFormat, &tBrush);

            curY += itemH;
        }
    } else {
        // List of Left Programs (clean XP style)
        const auto& freqApps = AppScanner::Get().GetFrequentApps();
        for (size_t i = 0; i < freqApps.size(); ++i) {
            const auto& app = freqApps[i];
            float itemH = 32.0f;
            if (curY + itemH > (float)(bodyY + bodyH - 36)) break;

            int zoneIdx = (int)m_hitZones.size();
            HitZone hz = { { 3, (int)curY, m_leftPaneW - 3, (int)(curY + itemH) }, MenuItemType::LeftFrequentApp, (int)i };
            m_hitZones.push_back(hz);

            bool isHov = (m_hoverZoneIndex == zoneIdx);
            if (isHov) {
                RectF hovRect(3.0f, curY, (float)m_leftPaneW - 6.0f, itemH);
                LinearGradientBrush hovBrush(hovRect, colors.leftPaneHoverBg, colors.leftPaneHoverBorder, LinearGradientModeVertical);
                g.FillRectangle(&hovBrush, hovRect);
            }

            if (app.hIcon) {
                ThemeManager::DrawAlphaIcon(g, app.hIcon, 6.0f, curY + 4.0f, 24.0f);
            } else {
                ThemeManager::DrawAppIconFallback(g, 6.0f, curY + 4.0f, 24.0f, app.name);
            }

            RectF nameRect(34.0f, curY, (float)m_leftPaneW - 40.0f, itemH);
            SolidBrush tBrush(isHov ? colors.leftPaneHoverText : colors.leftPaneText);
            g.DrawString(app.name.c_str(), -1, (i < 2) ? &boldFont : &regularFont, nameRect, &textFormat, &tBrush);

            curY += itemH + 1.0f;
        }
    }

    // "All Programs" / "Wszystkie programy" Bar at bottom of Left Pane
    float allProgY = (float)(bodyY + bodyH - 32);

    // Subtle separator line above All Programs
    Pen apDivPen(colors.leftPaneDivider, 1.0f);
    g.DrawLine(&apDivPen, 7.0f, allProgY - 4.0f, (float)m_leftPaneW - 7.0f, allProgY - 4.0f);

    int apZoneIdx = (int)m_hitZones.size();
    HitZone apHz = { { 3, (int)allProgY, m_leftPaneW - 3, (int)(allProgY + 30) }, MenuItemType::LeftAllPrograms, 0 };
    m_hitZones.push_back(apHz);

    bool isApHov = (m_hoverZoneIndex == apZoneIdx || AllProgramsMenu::Get().IsVisible());
    if (isApHov) {
        RectF apRect(3.0f, allProgY, (float)m_leftPaneW - 6.0f, 30.0f);
        LinearGradientBrush apBrush(apRect, colors.leftPaneHoverBg, colors.leftPaneHoverBorder, LinearGradientModeVertical);
        g.FillRectangle(&apBrush, apRect);
    }

    RectF apTextRect(14.0f, allProgY, (float)m_leftPaneW - 42.0f, 30.0f);
    SolidBrush apTextBrush(isApHov ? colors.leftPaneHoverText : colors.leftPaneText);
    g.DrawString(L"All Programs", -1, &boldFont, apTextRect, &textFormat, &apTextBrush);

    // Single Green 3D Shiny Arrow for All Programs
    ThemeManager::DrawGreenArrowButton(g, (float)m_leftPaneW - 24.0f, allProgY + 6.0f, 18.0f, isApHov);

    // Vertical Divider separating Left and Right Panes
    Pen paneDivPen(colors.rightPaneDivider, 1.0f);
    g.DrawLine(&paneDivPen, (float)m_leftPaneW, (float)bodyY, (float)m_leftPaneW, (float)(bodyY + bodyH));

    // ----------------------------------------------------
    // 3. RIGHT PANE (Luna Soft Cyan-Blue background)
    // ----------------------------------------------------
    int rightPaneW = width - m_leftPaneW;
    RectF rightRect((float)m_leftPaneW + 1.0f, (float)bodyY, (float)rightPaneW, (float)bodyH);
    SolidBrush rightBg(colors.rightPaneBg);
    g.FillRectangle(&rightBg, rightRect);

    struct RightMenuItem {
        MenuItemType type;
        const wchar_t* title;
        bool hasArrow;
        bool isBold;
        bool isDividerAfter;
    };

    RightMenuItem rightItems[] = {
        { MenuItemType::RightDocuments,       L"My Documents",         false, true,  false },
        { MenuItemType::RightRecentDocs,      L"My Recent Documents",  true,  false, false },
        { MenuItemType::RightPictures,        L"My Pictures",          false, true,  false },
        { MenuItemType::RightMusic,           L"My Music",             false, true,  false },
        { MenuItemType::RightComputer,        L"My Computer",          false, true,  true  },
        
        { MenuItemType::RightControlPanel,    L"Control Panel",        false, false, false },
        { MenuItemType::RightDefaultPrograms, L"Default Programs",     false, false, false },
        { MenuItemType::RightPrinters,        L"Printers",             false, false, true  },
        
        { MenuItemType::RightHelp,            L"Help and Support",     false, false, false },
        { MenuItemType::RightSearch,          L"Search",               false, false, false },
        { MenuItemType::RightRun,             L"Run...",               false, false, false }
    };

    float rY = (float)bodyY + 5.0f;
    for (const auto& rItem : rightItems) {
        float rItemH = 24.0f;
        int zIdx = (int)m_hitZones.size();
        HitZone hz = { { m_leftPaneW + 2, (int)rY, width - 2, (int)(rY + rItemH) }, rItem.type, 0 };
        m_hitZones.push_back(hz);

        bool isHov = (m_hoverZoneIndex == zIdx);
        if (isHov) {
            RectF hovRect((float)m_leftPaneW + 2.0f, rY, (float)rightPaneW - 4.0f, rItemH);
            LinearGradientBrush hovBrush(hovRect, colors.rightPaneHoverBg, colors.rightPaneHoverBorder, LinearGradientModeVertical);
            g.FillRectangle(&hovBrush, hovRect);
        }

        // Draw Authentic XP Icon
        float iconX = (float)m_leftPaneW + 6.0f;
        float iconY = rY + 1.0f;
        float iconSize = 21.0f;

        switch (rItem.type) {
            case MenuItemType::RightDocuments:       ThemeManager::DrawMyDocumentsIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightRecentDocs:      ThemeManager::DrawRecentDocsIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightPictures:        ThemeManager::DrawMyPicturesIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightMusic:           ThemeManager::DrawMyMusicIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightComputer:        ThemeManager::DrawMyComputerIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightControlPanel:    ThemeManager::DrawControlPanelIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightDefaultPrograms: ThemeManager::DrawDefaultProgramsIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightPrinters:        ThemeManager::DrawPrintersIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightHelp:            ThemeManager::DrawHelpIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightSearch:          ThemeManager::DrawSearchIcon(g, iconX, iconY, iconSize); break;
            case MenuItemType::RightRun:             ThemeManager::DrawRunIcon(g, iconX, iconY, iconSize); break;
        }

        // Item Text
        RectF rTextRect((float)m_leftPaneW + 32.0f, rY, (float)rightPaneW - 48.0f, rItemH);
        SolidBrush rTextBrush(isHov ? colors.rightPaneHoverText : colors.rightPaneText);
        g.DrawString(rItem.title, -1, rItem.isBold ? &boldFont : &regularFont, rTextRect, &textFormat, &rTextBrush);

        // Small triangle arrow `▶` on right
        if (rItem.hasArrow) {
            RectF arrowRect((float)width - 15.0f, rY, 12.0f, rItemH);
            SolidBrush arrowBrush(isHov ? colors.rightPaneHoverText : Color(255, 0, 19, 107));
            g.DrawString(L"▶", -1, &arrowSmallFont, arrowRect, &textFormat, &arrowBrush);
        }

        rY += rItemH + 1.0f;

        if (rItem.isDividerAfter) {
            rY += 1.0f;
            Pen rDivPen(colors.rightPaneDivider, 1.0f);
            g.DrawLine(&rDivPen, (float)m_leftPaneW + 8.0f, rY, (float)width - 8.0f, rY);
            rY += 3.0f;
        }
    }

    // ----------------------------------------------------
    // 4. FOOTER BAR (Blue gradient with Log Off & Turn Off Computer)
    // ----------------------------------------------------
    float footY = (float)(height - m_footerH);
    RectF footRect(0, footY, (float)width, (float)m_footerH);
    LinearGradientBrush footBrush(footRect, colors.footerGradTop, colors.footerGradBottom, LinearGradientModeVertical);
    if (isTopTaskbar) {
        ThemeManager::FillBottomRoundedRect(g, footBrush, 0, footY, (float)width, (float)m_footerH, 8.0f);
    } else {
        // Flat perpendicular bottom touching the bottom taskbar
        g.FillRectangle(&footBrush, 0.0f, footY, (float)width, (float)m_footerH);
    }

    // Log Off Button (Orange Square with Key)
    float logOffW = 82.0f;
    float logOffX = (float)width - 232.0f;
    float btnY = footY + 8.0f;
    float btnH = 24.0f;

    int logOffZIdx = (int)m_hitZones.size();
    HitZone logOffHz = { { (int)logOffX, (int)btnY, (int)(logOffX + logOffW), (int)(btnY + btnH) }, MenuItemType::FooterLogOff, 0 };
    m_hitZones.push_back(logOffHz);

    bool isLogOffHov = (m_hoverZoneIndex == logOffZIdx);
    if (isLogOffHov) {
        SolidBrush hovBr(Color(60, 255, 255, 255));
        ThemeManager::FillRoundedRect(g, hovBr, logOffX - 2.0f, btnY - 2.0f, logOffW + 4.0f, btnH + 4.0f, 3.0f);
    }
    ThemeManager::DrawLogOffSquareIcon(g, logOffX, btnY, 22.0f);
    RectF logOffTextRect(logOffX + 25.0f, btnY, logOffW - 25.0f, btnH);
    SolidBrush whiteFootText(colors.footerText);
    g.DrawString(L"Log Off", -1, &regularFont, logOffTextRect, &textFormat, &whiteFootText);

    // Turn Off Computer Button (Red Square with Power)
    float turnOffW = 138.0f;
    float turnOffX = (float)width - 146.0f;

    int turnOffZIdx = (int)m_hitZones.size();
    HitZone turnOffHz = { { (int)turnOffX, (int)btnY, (int)(turnOffX + turnOffW), (int)(btnY + btnH) }, MenuItemType::FooterTurnOff, 0 };
    m_hitZones.push_back(turnOffHz);

    bool isTurnOffHov = (m_hoverZoneIndex == turnOffZIdx);
    if (isTurnOffHov) {
        SolidBrush hovBr(Color(60, 255, 255, 255));
        ThemeManager::FillRoundedRect(g, hovBr, turnOffX - 2.0f, btnY - 2.0f, turnOffW + 4.0f, btnH + 4.0f, 3.0f);
    }
    ThemeManager::DrawTurnOffSquareIcon(g, turnOffX, btnY, 22.0f);
    RectF turnOffTextRect(turnOffX + 25.0f, btnY, turnOffW - 25.0f, btnH);
    g.DrawString(L"Turn Off Computer", -1, &regularFont, turnOffTextRect, &textFormat, &whiteFootText);

    // Outer Border (Rounded top when taskbar at bottom, rounded bottom when taskbar at top)
    Pen outerPen(colors.outerBorder, 1.5f);
    if (isTopTaskbar) {
        ThemeManager::DrawBottomRoundedBorder(g, outerPen, 0.5f, 0.5f, (float)width - 1.0f, (float)height - 1.0f, 8.0f);
    } else {
        ThemeManager::DrawTopRoundedBorder(g, outerPen, 0.5f, 0.5f, (float)width - 1.0f, (float)height - 1.0f, 8.0f);
    }

    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

void StartMenu::OnMouseMove(int x, int y) {
    if (!m_trackingMouse) {
        TRACKMOUSEEVENT tme = { sizeof(tme) };
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = m_hWnd;
        TrackMouseEvent(&tme);
        m_trackingMouse = true;
    }

    int newHover = -1;
    for (size_t i = 0; i < m_hitZones.size(); ++i) {
        const auto& z = m_hitZones[i];
        if (x >= z.rect.left && x <= z.rect.right && y >= z.rect.top && y <= z.rect.bottom) {
            newHover = (int)i;
            break;
        }
    }

    if (newHover != m_hoverZoneIndex) {
        m_hoverZoneIndex = newHover;
        InvalidateRect(m_hWnd, NULL, FALSE);

        if (newHover >= 0) {
            const auto& zone = m_hitZones[newHover];
            if (zone.type == MenuItemType::LeftAllPrograms) {
                RECT rc;
                GetWindowRect(m_hWnd, &rc);
                const auto& tree = AppScanner::Get().GetAllProgramsTree();
                AllProgramsMenu::Get().Show(m_hWnd, rc.left + m_leftPaneW - 2, rc.top + m_headerH, m_menuH - m_headerH - m_footerH, tree, 0);
            } else if (zone.type == MenuItemType::RightRecentDocs) {
                RECT rc;
                GetWindowRect(m_hWnd, &rc);
                auto recents = GetRecentDocuments();
                if (!recents.empty()) {
                    AllProgramsMenu::Get().Show(m_hWnd, rc.right - 4, rc.top + zone.rect.top, 300, recents, 0);
                }
            } else if (AllProgramsMenu::Get().IsVisible() && zone.type != MenuItemType::LeftAllPrograms && zone.type != MenuItemType::RightRecentDocs) {
                AllProgramsMenu::Get().HideAll();
            }
        }
    }
}

void StartMenu::OnMouseLeave() {
    m_trackingMouse = false;
    m_hoverZoneIndex = -1;
    InvalidateRect(m_hWnd, NULL, FALSE);
}

void StartMenu::OnLButtonDown(int x, int y) {
    m_pressedZoneIndex = m_hoverZoneIndex;
}

void StartMenu::OnLButtonUp(int x, int y) {
    if (m_hoverZoneIndex != -1 && m_hoverZoneIndex == m_pressedZoneIndex) {
        ExecuteItem(m_hitZones[m_hoverZoneIndex]);
    }
    m_pressedZoneIndex = -1;
}

void StartMenu::ExecuteItem(const HitZone& zone) {
    switch (zone.type) {
        case MenuItemType::LeftFrequentApp: {
            Hide();
            const auto& apps = AppScanner::Get().GetFrequentApps();
            if (zone.index >= 0 && zone.index < (int)apps.size()) {
                AppScanner::LaunchApp(apps[zone.index]);
            }
            break;
        }
        case MenuItemType::LeftSearchResult: {
            Hide();
            if (zone.index >= 0 && zone.index < (int)m_searchResults.size()) {
                AppScanner::LaunchApp(m_searchResults[zone.index]);
            }
            break;
        }
        case MenuItemType::LeftAllPrograms: {
            RECT rc;
            GetWindowRect(m_hWnd, &rc);
            const auto& tree = AppScanner::Get().GetAllProgramsTree();
            AllProgramsMenu::Get().Show(m_hWnd, rc.left + m_leftPaneW - 2, rc.top + m_headerH, m_menuH - m_headerH - m_footerH, tree, 0);
            break;
        }
        case MenuItemType::RightDocuments: {
            Hide();
            wchar_t path[MAX_PATH];
            if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_MYDOCUMENTS, NULL, 0, path))) {
                AppScanner::LaunchPath(path);
            }
            break;
        }
        case MenuItemType::RightRecentDocs: {
            RECT rc;
            GetWindowRect(m_hWnd, &rc);
            auto recents = GetRecentDocuments();
            if (!recents.empty()) {
                AllProgramsMenu::Get().Show(m_hWnd, rc.right - 4, rc.top + zone.rect.top, 300, recents, 0);
            }
            break;
        }
        case MenuItemType::RightPictures: {
            Hide();
            wchar_t path[MAX_PATH];
            if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_MYPICTURES, NULL, 0, path))) {
                AppScanner::LaunchPath(path);
            }
            break;
        }
        case MenuItemType::RightMusic: {
            Hide();
            wchar_t path[MAX_PATH];
            if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_MYMUSIC, NULL, 0, path))) {
                AppScanner::LaunchPath(path);
            }
            break;
        }
        case MenuItemType::RightComputer: {
            Hide();
            AppScanner::LaunchPath(L"explorer.exe", L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}");
            break;
        }
        case MenuItemType::RightControlPanel: {
            Hide();
            AppScanner::LaunchPath(L"control.exe");
            break;
        }
        case MenuItemType::RightDefaultPrograms: {
            Hide();
            AppScanner::LaunchPath(L"ms-settings:defaultapps");
            break;
        }
        case MenuItemType::RightPrinters: {
            Hide();
            AppScanner::LaunchPath(L"ms-settings:printers");
            break;
        }
        case MenuItemType::RightHelp: {
            Hide();
            AppScanner::LaunchPath(L"ms-contact-support:");
            break;
        }
        case MenuItemType::RightSearch: {
            Hide();
            keybd_event(VK_LWIN, 0, 0, 0);
            keybd_event('S', 0, 0, 0);
            keybd_event('S', 0, KEYEVENTF_KEYUP, 0);
            keybd_event(VK_LWIN, 0, KEYEVENTF_KEYUP, 0);
            break;
        }
        case MenuItemType::RightRun: {
            Hide();
            keybd_event(VK_LWIN, 0, 0, 0);
            keybd_event('R', 0, 0, 0);
            keybd_event('R', 0, KEYEVENTF_KEYUP, 0);
            keybd_event(VK_LWIN, 0, KEYEVENTF_KEYUP, 0);
            break;
        }
        case MenuItemType::FooterLogOff: {
            Hide();
            int res = MessageBoxW(NULL, L"Czy na pewno chcesz się wylogować?", L"Wyloguj ze stanowiska", MB_YESNO | MB_ICONQUESTION);
            if (res == IDYES) {
                ExitWindowsEx(EWX_LOGOFF, 0);
            }
            break;
        }
        case MenuItemType::FooterTurnOff: {
            Hide();
            ShutdownDialog::Show(NULL);
            break;
        }
    }
}

void StartMenu::OnChar(wchar_t ch) {
    if (ch >= 32) {
        m_searchQuery += ch;
        m_isSearching = true;
        m_searchResults = AppScanner::Get().SearchApps(m_searchQuery);
        InvalidateRect(m_hWnd, NULL, FALSE);
    }
}

void StartMenu::OnKeyDown(WPARAM key) {
    if (key == VK_ESCAPE) {
        Hide();
    } else if (key == VK_BACK) {
        if (!m_searchQuery.empty()) {
            m_searchQuery.pop_back();
            if (m_searchQuery.empty()) {
                m_isSearching = false;
                m_searchResults.clear();
            } else {
                m_searchResults = AppScanner::Get().SearchApps(m_searchQuery);
            }
            InvalidateRect(m_hWnd, NULL, FALSE);
        }
    } else if (key == VK_RETURN) {
        if (m_isSearching && !m_searchResults.empty()) {
            Hide();
            AppScanner::LaunchApp(m_searchResults[0]);
        }
    }
}

void StartMenu::OnActivate(WPARAM wParam) {
    if (LOWORD(wParam) == WA_INACTIVE) {
        HWND hActive = GetForegroundWindow();
        if (hActive != m_hWnd && hActive != StartButton::Get().GetHWND() && !AllProgramsMenu::Get().IsVisible()) {
            Hide();
        }
    }
}
