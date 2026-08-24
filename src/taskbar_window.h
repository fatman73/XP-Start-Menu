#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <vector>
#include <string>
#include "taskbar_renderer.h"

struct PinnedAppItem {
    std::wstring name;
    std::wstring path;
    HICON hIcon = nullptr;
    RECT rect = { 0 };
};

class TaskbarWindow {
public:
    static TaskbarWindow& Get() {
        static TaskbarWindow instance;
        return instance;
    }

    bool Create();
    void Destroy();
    void SetVisible(bool visible);
    bool IsVisible() const { return m_isVisible; }
    void UpdatePosition();
    void RefreshTaskList();
    void BringToTop();
    HWND GetHWND() const { return m_hWnd; }

private:
    TaskbarWindow();
    ~TaskbarWindow();

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    void LoadPinnedApps();
    void RenderLayeredTaskbar();
    void OnMouseMove(int x, int y);
    void OnMouseLeave();
    void OnLButtonDown(int x, int y);
    void OnLButtonUp(int x, int y);
    void OnRButtonUp(int x, int y);

    bool IsTaskWindow(HWND hWnd);
    int GetTrayStartX(int screenW);

    HWND m_hWnd = nullptr;
    bool m_isVisible = false;
    bool m_trackingMouse = false;
    bool m_isStartHovered = false;
    bool m_isStartPressed = false;
    int m_hoveredIndex = -1;
    int m_hoveredPinnedIndex = -1;

    int m_barHeight = 40;
    int m_startBtnW = 112;

    std::vector<PinnedAppItem> m_pinnedApps;
    std::vector<TaskItem> m_tasks;
    UINT m_wmShellHook = 0;
};
