#pragma once
#include <windows.h>
#include <gdiplus.h>

class ShutdownDialog {
public:
    static void Show(HWND hParent);

private:
    ShutdownDialog(HWND hParent);
    ~ShutdownDialog();

    static LRESULT CALLBACK OverlayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK DialogWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void CreateWindows();
    void OnPaint(HDC hdc);
    void OnMouseMove(int x, int y);
    void OnLButtonDown(int x, int y);
    void OnLButtonUp(int x, int y);
    void OnKeyDown(WPARAM key);

    void ExecuteAction(int action); // 1 = StandBy, 2 = TurnOff, 3 = Restart, 0 = Cancel

    HWND m_hParent = nullptr;
    HWND m_hOverlay = nullptr;
    HWND m_hDlg = nullptr;

    int m_hoverButton = -1; // 0 = StandBy, 1 = TurnOff, 2 = Restart, 3 = Cancel
    int m_pressedButton = -1;
    bool m_trackingMouse = false;
};
