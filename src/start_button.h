#pragma once
#include <windows.h>
#include <gdiplus.h>

class StartButton {
public:
    static StartButton& Get() {
        static StartButton instance;
        return instance;
    }

    bool Create();
    void Destroy();
    void UpdatePosition();
    void SetMenuVisible(bool visible);
    bool IsMenuVisible() const { return m_menuVisible; }
    HWND GetHWND() const { return m_hWnd; }
    RECT GetScreenRect() const;
    void BringToTop();
    void Redraw();
    UINT GetTaskbarEdge() const { return m_taskbarEdge; }
    RECT GetTaskbarRect() const { return m_taskbarRect; }

private:
    StartButton();
    ~StartButton();

    static LRESULT CALLBACK ButtonWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void RenderLayeredButton();
    void OnMouseMove(int x, int y);
    void OnMouseLeave();
    void OnLButtonDown(int x, int y);
    void OnLButtonUp(int x, int y);

    HWND m_hWnd = nullptr;
    bool m_isHovered = false;
    bool m_isPressed = false;
    bool m_menuVisible = false;
    bool m_trackingMouse = false;

    UINT m_taskbarEdge = ABE_BOTTOM;
    RECT m_taskbarRect = { 0 };

    int m_btnWidth = 108;
    int m_shieldWidth = 230;
    int m_btnHeight = 36;
    bool m_enableSearchShield = true;
};
