#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <string>

enum class XPTheme {
    LunaBlue,       // Iconic Green Start button on Luna Blue
    LunaSilver,     // Glossy Silver Start button
    LunaOlive,      // Glossy Olive Green Start button
    Royale,         // Vibrant Green Start button on Energy Blue
    RoyaleBlue,     // Ocean Blue Start button on Royale Blue
    Zune,           // Glossy Orange Start button on Dark Charcoal
    Classic         // Classic Windows 98/2000 Beveled Start Button
};

struct ThemeColors {
    // Header
    Gdiplus::Color headerGradTop;
    Gdiplus::Color headerGradBottom;
    Gdiplus::Color headerText;
    Gdiplus::Color orangeDivider;
    
    // Left Pane (Programs)
    Gdiplus::Color leftPaneBg;
    Gdiplus::Color leftPaneText;
    Gdiplus::Color leftPaneSubtext;
    Gdiplus::Color leftPaneHoverBg;
    Gdiplus::Color leftPaneHoverBorder;
    Gdiplus::Color leftPaneHoverText;
    Gdiplus::Color leftPaneDivider;
    
    // Right Pane (Places / System)
    Gdiplus::Color rightPaneBg;
    Gdiplus::Color rightPaneText;
    Gdiplus::Color rightPaneSubtext;
    Gdiplus::Color rightPaneHoverBg;
    Gdiplus::Color rightPaneHoverBorder;
    Gdiplus::Color rightPaneHoverText;
    Gdiplus::Color rightPaneDivider;
    
    // Footer / Bottom
    Gdiplus::Color footerGradTop;
    Gdiplus::Color footerGradBottom;
    Gdiplus::Color footerText;
    Gdiplus::Color footerHoverBg;
    Gdiplus::Color footerHoverBorder;
    
    // Start Button
    Gdiplus::Color startBtnTop;
    Gdiplus::Color startBtnMid;
    Gdiplus::Color startBtnBottom;
    Gdiplus::Color startBtnBorder;
    Gdiplus::Color startBtnHoverTop;
    Gdiplus::Color startBtnHoverBottom;
    Gdiplus::Color startBtnPressedTop;
    Gdiplus::Color startBtnPressedBottom;
    Gdiplus::Color startBtnText;
    Gdiplus::Color startBtnTextShadow;
    
    // Outer border & shadow
    Gdiplus::Color outerBorder;
    Gdiplus::Color cornerRadiusColor;
};

class ThemeManager {
public:
    static ThemeManager& Get() {
        static ThemeManager instance;
        return instance;
    }

    void SetTheme(XPTheme theme);
    XPTheme GetCurrentTheme() const { return m_currentTheme; }
    const ThemeColors& Colors() const { return m_colors; }
    
    std::wstring GetThemeName(XPTheme theme) const;

    // GDI+ drawing helper routines
    static void DrawRoundedRect(Gdiplus::Graphics& g, const Gdiplus::Pen& pen, float x, float y, float w, float h, float radius);
    static void DrawTopRoundedBorder(Gdiplus::Graphics& g, const Gdiplus::Pen& pen, float x, float y, float w, float h, float radius);
    static void DrawBottomRoundedBorder(Gdiplus::Graphics& g, const Gdiplus::Pen& pen, float x, float y, float w, float h, float radius);
    static void FillRoundedRect(Gdiplus::Graphics& g, const Gdiplus::Brush& brush, float x, float y, float w, float h, float radius);
    static void FillTopRoundedRect(Gdiplus::Graphics& g, const Gdiplus::Brush& brush, float x, float y, float w, float h, float radius);
    static void FillBottomRoundedRect(Gdiplus::Graphics& g, const Gdiplus::Brush& brush, float x, float y, float w, float h, float radius);
    
    // Draw iconic Windows XP flag logo with 3D wave bevels
    static void DrawWindowsXPFlag(Gdiplus::Graphics& g, float x, float y, float size);
    
    // Draw classic XP user avatar frame
    static void DrawUserAvatarFrame(Gdiplus::Graphics& g, float x, float y, float size, HBITMAP hUserBmp = nullptr);

    // Draw the iconic Green 3D Shiny Arrow Button `▶`
    static void DrawGreenArrowButton(Gdiplus::Graphics& g, float x, float y, float size, bool isHovered = false);

    // Draw Right Pane Authentic XP Icons
    static void DrawMyDocumentsIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawMyPicturesIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawMyMusicIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawMyComputerIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawRecentDocsIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawControlPanelIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawDefaultProgramsIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawPrintersIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawSearchIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawHelpIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawRunIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawLogOffSquareIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawTurnOffSquareIcon(Gdiplus::Graphics& g, float x, float y, float size);

    // Draw crisp 32-bit ARGB icons with true per-pixel alpha transparency (no black borders)
    static void DrawAlphaIcon(Gdiplus::Graphics& g, HICON hIcon, float x, float y, float size);
    static void DrawYellowFolderIcon(Gdiplus::Graphics& g, float x, float y, float size);

    // Draw Left Pane Fallback Application Icons
    static void DrawAppIconFallback(Gdiplus::Graphics& g, float x, float y, float size, const std::wstring& appName);

    // Draw XP dialog power icons
    static void DrawPowerIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawLogOffIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawRestartIcon(Gdiplus::Graphics& g, float x, float y, float size);
    static void DrawStandbyIcon(Gdiplus::Graphics& g, float x, float y, float size);

private:
    ThemeManager();
    XPTheme m_currentTheme = XPTheme::LunaBlue;
    ThemeColors m_colors;
    void ApplyThemeColors();
};
