#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <string>
#include <vector>
#include "theme_manager.h"

struct TaskItem {
    HWND hWnd = nullptr;
    std::wstring title;
    HICON hIcon = nullptr;
    bool isFlashing = false;
    RECT rect = { 0 };
};

class TaskbarRenderer {
public:
    static void DrawTaskbarBackground(Gdiplus::Graphics& g, int width, int height, XPTheme theme, const ThemeColors& colors);
    static void DrawStartButton(Gdiplus::Graphics& g, int btnW, int height, bool isPressed, bool isHovered, XPTheme theme, const ThemeColors& colors);
    static void DrawTaskTile(Gdiplus::Graphics& g, const TaskItem& item, bool isActive, bool isHovered, XPTheme theme, const ThemeColors& colors);
    static void DrawTrayClockArea(Gdiplus::Graphics& g, int x, int y, int width, int height, const std::wstring& timeStr, XPTheme theme, const ThemeColors& colors);
    static Gdiplus::Bitmap* GetStartButtonBitmap(bool isPressed = false, bool isHovered = false);
};
