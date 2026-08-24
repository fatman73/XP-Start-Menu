#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <vector>
#include <string>
#include "app_scanner.h"

enum class MenuItemType {
    LeftPinnedInternet,
    LeftPinnedEmail,
    LeftFrequentApp,
    LeftAllPrograms,
    LeftSearchResult,
    RightDocuments,
    RightRecentDocs,
    RightPictures,
    RightMusic,
    RightComputer,
    RightControlPanel,
    RightDefaultPrograms,
    RightPrinters,
    RightHelp,
    RightSearch,
    RightRun,
    FooterLogOff,
    FooterTurnOff
};

struct HitZone {
    RECT rect;
    MenuItemType type;
    int index; // For indexed items
};

class StartMenu {
public:
    static StartMenu& Get() {
        static StartMenu instance;
        return instance;
    }

    bool Create();
    void Show();
    void Hide();
    void Toggle();
    bool IsVisible() const;

    HWND GetHWND() const { return m_hWnd; }

private:
    StartMenu();
    ~StartMenu();

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void OnPaint(HDC hdc);
    void OnMouseMove(int x, int y);
    void OnMouseLeave();
    void OnLButtonDown(int x, int y);
    void OnLButtonUp(int x, int y);
    void OnChar(wchar_t ch);
    void OnKeyDown(WPARAM key);
    void OnActivate(WPARAM wParam);

    void PositionMenu();
    void ExecuteItem(const HitZone& zone);
    std::vector<AppItem> GetRecentDocuments();

    HWND m_hWnd = nullptr;
    bool m_isVisible = false;
    bool m_trackingMouse = false;

    // Search state
    std::wstring m_searchQuery;
    std::vector<AppItem> m_searchResults;
    bool m_isSearching = false;

    // Hover tracking
    int m_hoverZoneIndex = -1;
    int m_pressedZoneIndex = -1;
    std::vector<HitZone> m_hitZones;

    // Layout dimensions (Authentic XP proportions)
    int m_menuW = 380;
    int m_menuH = 460;
    int m_headerH = 54;
    int m_footerH = 40;
    int m_leftPaneW = 185;
};
