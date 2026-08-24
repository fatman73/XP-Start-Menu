#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <vector>
#include "app_scanner.h"

class AllProgramsMenu {
public:
    static AllProgramsMenu& Get() {
        static AllProgramsMenu instance;
        return instance;
    }

    void Show(HWND hParent, int x, int y, int height, const std::vector<AppItem>& items, int level = 0);
    void Hide();
    void HideAll();
    bool IsVisible() const;

private:
    AllProgramsMenu();
    ~AllProgramsMenu();

    static LRESULT CALLBACK MenuWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void OnPaint(HWND hWnd, HDC hdc);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnLButtonUp(HWND hWnd, int x, int y);
    void OnMouseLeave(HWND hWnd);
    void OnTimer(HWND hWnd, UINT_PTR timerId);

    struct MenuLevel {
        HWND hWnd = nullptr;
        std::vector<AppItem> items;
        int hoverIndex = -1;
        int scrollOffset = 0;
        int x = 0, y = 0, w = 0, h = 0;
    };

    std::vector<MenuLevel> m_levels;
    HWND m_hParent = nullptr;
    int m_activeLevel = 0;
    int m_pendingSubmenuIndex = -1;
    bool m_trackingMouse = false;
};
