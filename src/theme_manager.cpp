#include "theme_manager.h"
#include <gdiplus.h>
#include <cmath>

using namespace Gdiplus;

ThemeManager::ThemeManager() {
    ApplyThemeColors();
}

void ThemeManager::SetTheme(XPTheme theme) {
    m_currentTheme = theme;
    ApplyThemeColors();
}

std::wstring ThemeManager::GetThemeName(XPTheme theme) const {
    switch (theme) {
        case XPTheme::LunaBlue:   return L"Windows XP Luna (Niebieski)";
        case XPTheme::LunaSilver: return L"Windows XP Srebrny (Silver)";
        case XPTheme::LunaOlive:  return L"Windows XP Oliwkowy (Olive Green)";
        case XPTheme::Royale:     return L"Windows XP Royale (Energy Blue)";
        case XPTheme::RoyaleBlue: return L"Windows XP Royale Blue (Media Center)";
        case XPTheme::Zune:       return L"Windows XP Zune (Pomarańczowo-Czarny)";
        case XPTheme::Classic:    return L"Windows Classic (Styl Windows 2000)";
        default: return L"Luna Blue";
    }
}

void ThemeManager::ApplyThemeColors() {
    switch (m_currentTheme) {
        case XPTheme::LunaBlue:
        default:
            // Header (Deep Luna Blue gradient)
            m_colors.headerGradTop = Color(255, 31, 92, 223);       // #1f5cdf
            m_colors.headerGradBottom = Color(255, 62, 137, 232);    // #3e89e8
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 235, 120, 20);      // #eb7814

            // Left Pane (White)
            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 110, 110, 110);
            m_colors.leftPaneHoverBg = Color(255, 47, 100, 217);     // Rich Blue selection bar
            m_colors.leftPaneHoverBorder = Color(255, 25, 70, 175);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 215, 215, 215);

            // Right Pane (Luna light cyan/slate blue)
            m_colors.rightPaneBg = Color(255, 214, 230, 251);        // #d6e6fb
            m_colors.rightPaneText = Color(255, 0, 19, 107);         // #00136b
            m_colors.rightPaneSubtext = Color(255, 60, 90, 140);
            m_colors.rightPaneHoverBg = Color(255, 47, 100, 217);
            m_colors.rightPaneHoverBorder = Color(255, 25, 70, 175);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 160, 195, 235);

            // Footer
            m_colors.footerGradTop = Color(255, 62, 137, 232);
            m_colors.footerGradBottom = Color(255, 18, 64, 186);
            m_colors.footerText = Color(255, 255, 255, 255);
            m_colors.footerHoverBg = Color(80, 255, 255, 255);
            m_colors.footerHoverBorder = Color(160, 255, 255, 255);

            // Start Button (Classic Green)
            m_colors.startBtnTop = Color(255, 67, 169, 42);
            m_colors.startBtnMid = Color(255, 56, 139, 31);
            m_colors.startBtnBottom = Color(255, 38, 105, 20);
            m_colors.startBtnBorder = Color(255, 14, 52, 10);
            m_colors.startBtnHoverTop = Color(255, 102, 203, 56);
            m_colors.startBtnHoverBottom = Color(255, 46, 125, 23);
            m_colors.startBtnPressedTop = Color(255, 28, 85, 18);
            m_colors.startBtnPressedBottom = Color(255, 52, 138, 32);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 10, 50, 12);

            m_colors.outerBorder = Color(255, 0, 46, 158);
            m_colors.cornerRadiusColor = Color(255, 0, 46, 158);
            break;

        case XPTheme::LunaSilver:
            m_colors.headerGradTop = Color(255, 185, 190, 200);
            m_colors.headerGradBottom = Color(255, 220, 225, 235);
            m_colors.headerText = Color(255, 20, 20, 20);
            m_colors.orangeDivider = Color(255, 235, 120, 20);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 120, 120, 120);
            m_colors.leftPaneHoverBg = Color(255, 180, 150, 100);
            m_colors.leftPaneHoverBorder = Color(255, 150, 120, 70);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 220, 220, 220);

            m_colors.rightPaneBg = Color(255, 232, 234, 240);
            m_colors.rightPaneText = Color(255, 20, 20, 50);
            m_colors.rightPaneSubtext = Color(255, 90, 95, 110);
            m_colors.rightPaneHoverBg = Color(255, 180, 150, 100);
            m_colors.rightPaneHoverBorder = Color(255, 150, 120, 70);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 200, 205, 215);

            m_colors.footerGradTop = Color(255, 220, 225, 235);
            m_colors.footerGradBottom = Color(255, 160, 165, 175);
            m_colors.footerText = Color(255, 20, 20, 20);
            m_colors.footerHoverBg = Color(60, 0, 0, 0);
            m_colors.footerHoverBorder = Color(120, 0, 0, 0);

            // Silver button from image
            m_colors.startBtnTop = Color(255, 225, 232, 242);
            m_colors.startBtnMid = Color(255, 185, 195, 208);
            m_colors.startBtnBottom = Color(255, 140, 150, 165);
            m_colors.startBtnBorder = Color(255, 95, 105, 120);
            m_colors.startBtnHoverTop = Color(255, 245, 250, 255);
            m_colors.startBtnHoverBottom = Color(255, 175, 185, 200);
            m_colors.startBtnPressedTop = Color(255, 130, 140, 155);
            m_colors.startBtnPressedBottom = Color(255, 195, 205, 220);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 40, 45, 55);

            m_colors.outerBorder = Color(255, 120, 125, 135);
            m_colors.cornerRadiusColor = Color(255, 120, 125, 135);
            break;

        case XPTheme::LunaOlive:
            m_colors.headerGradTop = Color(255, 145, 165, 100);
            m_colors.headerGradBottom = Color(255, 180, 200, 130);
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 235, 120, 20);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 100, 110, 90);
            m_colors.leftPaneHoverBg = Color(255, 125, 155, 75);
            m_colors.leftPaneHoverBorder = Color(255, 95, 125, 55);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 215, 220, 210);

            m_colors.rightPaneBg = Color(255, 232, 240, 220);
            m_colors.rightPaneText = Color(255, 30, 60, 10);
            m_colors.rightPaneSubtext = Color(255, 80, 100, 60);
            m_colors.rightPaneHoverBg = Color(255, 125, 155, 75);
            m_colors.rightPaneHoverBorder = Color(255, 95, 125, 55);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 185, 205, 165);

            m_colors.footerGradTop = Color(255, 180, 200, 130);
            m_colors.footerGradBottom = Color(255, 115, 135, 75);
            m_colors.footerText = Color(255, 255, 255, 255);
            m_colors.footerHoverBg = Color(80, 255, 255, 255);
            m_colors.footerHoverBorder = Color(160, 255, 255, 255);

            // Olive button from image
            m_colors.startBtnTop = Color(255, 175, 198, 92);
            m_colors.startBtnMid = Color(255, 138, 165, 62);
            m_colors.startBtnBottom = Color(255, 96, 126, 35);
            m_colors.startBtnBorder = Color(255, 62, 85, 20);
            m_colors.startBtnHoverTop = Color(255, 195, 218, 112);
            m_colors.startBtnHoverBottom = Color(255, 120, 150, 48);
            m_colors.startBtnPressedTop = Color(255, 85, 115, 30);
            m_colors.startBtnPressedBottom = Color(255, 140, 170, 65);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 35, 55, 10);

            m_colors.outerBorder = Color(255, 90, 115, 55);
            m_colors.cornerRadiusColor = Color(255, 90, 115, 55);
            break;

        case XPTheme::Royale:
            // Energy Blue (Vibrant Green Button on Light Blue Taskbar)
            m_colors.headerGradTop = Color(255, 25, 95, 210);
            m_colors.headerGradBottom = Color(255, 65, 145, 245);
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 240, 135, 30);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 110, 110, 110);
            m_colors.leftPaneHoverBg = Color(255, 35, 110, 230);
            m_colors.leftPaneHoverBorder = Color(255, 15, 75, 185);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 220, 220, 220);

            m_colors.rightPaneBg = Color(255, 218, 235, 255);
            m_colors.rightPaneText = Color(255, 10, 30, 120);
            m_colors.rightPaneSubtext = Color(255, 60, 90, 150);
            m_colors.rightPaneHoverBg = Color(255, 35, 110, 230);
            m_colors.rightPaneHoverBorder = Color(255, 15, 75, 185);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 175, 205, 245);

            m_colors.footerGradTop = Color(255, 65, 145, 245);
            m_colors.footerGradBottom = Color(255, 15, 65, 165);
            m_colors.footerText = Color(255, 255, 255, 255);
            m_colors.footerHoverBg = Color(80, 255, 255, 255);
            m_colors.footerHoverBorder = Color(160, 255, 255, 255);

            // Vibrant Emerald Green Button from image (4th button)
            m_colors.startBtnTop = Color(255, 95, 205, 52);
            m_colors.startBtnMid = Color(255, 65, 172, 32);
            m_colors.startBtnBottom = Color(255, 38, 128, 18);
            m_colors.startBtnBorder = Color(255, 18, 68, 10);
            m_colors.startBtnHoverTop = Color(255, 125, 235, 78);
            m_colors.startBtnHoverBottom = Color(255, 52, 155, 25);
            m_colors.startBtnPressedTop = Color(255, 30, 98, 15);
            m_colors.startBtnPressedBottom = Color(255, 62, 162, 28);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 10, 48, 10);

            m_colors.outerBorder = Color(255, 15, 65, 165);
            m_colors.cornerRadiusColor = Color(255, 15, 65, 165);
            break;

        case XPTheme::RoyaleBlue:
            // Ocean Blue Start Button (5th button)
            m_colors.headerGradTop = Color(255, 15, 55, 150);
            m_colors.headerGradBottom = Color(255, 45, 110, 215);
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 240, 135, 30);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 110, 110, 110);
            m_colors.leftPaneHoverBg = Color(255, 30, 90, 200);
            m_colors.leftPaneHoverBorder = Color(255, 15, 60, 150);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 220, 220, 220);

            m_colors.rightPaneBg = Color(255, 215, 232, 252);
            m_colors.rightPaneText = Color(255, 10, 30, 120);
            m_colors.rightPaneSubtext = Color(255, 60, 90, 150);
            m_colors.rightPaneHoverBg = Color(255, 30, 90, 200);
            m_colors.rightPaneHoverBorder = Color(255, 15, 60, 150);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 170, 200, 240);

            m_colors.footerGradTop = Color(255, 45, 110, 215);
            m_colors.footerGradBottom = Color(255, 10, 38, 120);
            m_colors.footerText = Color(255, 255, 255, 255);
            m_colors.footerHoverBg = Color(80, 255, 255, 255);
            m_colors.footerHoverBorder = Color(160, 255, 255, 255);

            // Deep Blue Button
            m_colors.startBtnTop = Color(255, 55, 135, 235);
            m_colors.startBtnMid = Color(255, 28, 88, 195);
            m_colors.startBtnBottom = Color(255, 12, 52, 145);
            m_colors.startBtnBorder = Color(255, 8, 32, 105);
            m_colors.startBtnHoverTop = Color(255, 85, 165, 255);
            m_colors.startBtnHoverBottom = Color(255, 25, 95, 210);
            m_colors.startBtnPressedTop = Color(255, 10, 45, 130);
            m_colors.startBtnPressedBottom = Color(255, 42, 105, 200);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 5, 20, 75);

            m_colors.outerBorder = Color(255, 10, 38, 120);
            m_colors.cornerRadiusColor = Color(255, 10, 38, 120);
            break;

        case XPTheme::Zune:
            // Zune Dark (Glossy Orange Button on Dark Charcoal - 6th button)
            m_colors.headerGradTop = Color(255, 45, 45, 48);
            m_colors.headerGradBottom = Color(255, 28, 28, 30);
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 245, 115, 25);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 110, 110, 110);
            m_colors.leftPaneHoverBg = Color(255, 235, 105, 20);
            m_colors.leftPaneHoverBorder = Color(255, 195, 75, 10);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 220, 220, 220);

            m_colors.rightPaneBg = Color(255, 238, 238, 242);
            m_colors.rightPaneText = Color(255, 25, 25, 30);
            m_colors.rightPaneSubtext = Color(255, 90, 90, 100);
            m_colors.rightPaneHoverBg = Color(255, 235, 105, 20);
            m_colors.rightPaneHoverBorder = Color(255, 195, 75, 10);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 205, 205, 215);

            m_colors.footerGradTop = Color(255, 45, 45, 48);
            m_colors.footerGradBottom = Color(255, 20, 20, 22);
            m_colors.footerText = Color(255, 255, 255, 255);
            m_colors.footerHoverBg = Color(80, 255, 255, 255);
            m_colors.footerHoverBorder = Color(160, 255, 255, 255);

            // Glossy Orange Button from image
            m_colors.startBtnTop = Color(255, 255, 138, 42);
            m_colors.startBtnMid = Color(255, 235, 98, 22);
            m_colors.startBtnBottom = Color(255, 185, 58, 12);
            m_colors.startBtnBorder = Color(255, 125, 35, 5);
            m_colors.startBtnHoverTop = Color(255, 255, 165, 70);
            m_colors.startBtnHoverBottom = Color(255, 210, 75, 18);
            m_colors.startBtnPressedTop = Color(255, 165, 45, 8);
            m_colors.startBtnPressedBottom = Color(255, 225, 90, 20);
            m_colors.startBtnText = Color(255, 255, 255, 255);
            m_colors.startBtnTextShadow = Color(220, 60, 15, 2);

            m_colors.outerBorder = Color(255, 25, 25, 28);
            m_colors.cornerRadiusColor = Color(255, 25, 25, 28);
            break;

        case XPTheme::Classic:
            // Classic Windows 2000 (8th button in image)
            m_colors.headerGradTop = Color(255, 10, 36, 106);
            m_colors.headerGradBottom = Color(255, 166, 202, 240);
            m_colors.headerText = Color(255, 255, 255, 255);
            m_colors.orangeDivider = Color(255, 212, 208, 200);

            m_colors.leftPaneBg = Color(255, 255, 255, 255);
            m_colors.leftPaneText = Color(255, 0, 0, 0);
            m_colors.leftPaneSubtext = Color(255, 100, 100, 100);
            m_colors.leftPaneHoverBg = Color(255, 10, 36, 106);
            m_colors.leftPaneHoverBorder = Color(255, 10, 36, 106);
            m_colors.leftPaneHoverText = Color(255, 255, 255, 255);
            m_colors.leftPaneDivider = Color(255, 212, 208, 200);

            m_colors.rightPaneBg = Color(255, 212, 208, 200);
            m_colors.rightPaneText = Color(255, 0, 0, 0);
            m_colors.rightPaneSubtext = Color(255, 80, 80, 80);
            m_colors.rightPaneHoverBg = Color(255, 10, 36, 106);
            m_colors.rightPaneHoverBorder = Color(255, 10, 36, 106);
            m_colors.rightPaneHoverText = Color(255, 255, 255, 255);
            m_colors.rightPaneDivider = Color(255, 128, 128, 128);

            m_colors.footerGradTop = Color(255, 212, 208, 200);
            m_colors.footerGradBottom = Color(255, 212, 208, 200);
            m_colors.footerText = Color(255, 0, 0, 0);
            m_colors.footerHoverBg = Color(40, 0, 0, 0);
            m_colors.footerHoverBorder = Color(100, 0, 0, 0);

            // Beveled Gray Button
            m_colors.startBtnTop = Color(255, 212, 208, 200);
            m_colors.startBtnMid = Color(255, 212, 208, 200);
            m_colors.startBtnBottom = Color(255, 212, 208, 200);
            m_colors.startBtnBorder = Color(255, 0, 0, 0);
            m_colors.startBtnHoverTop = Color(255, 225, 222, 215);
            m_colors.startBtnHoverBottom = Color(255, 225, 222, 215);
            m_colors.startBtnPressedTop = Color(255, 195, 190, 180);
            m_colors.startBtnPressedBottom = Color(255, 195, 190, 180);
            m_colors.startBtnText = Color(255, 0, 0, 0);
            m_colors.startBtnTextShadow = Color(0, 0, 0, 0);

            m_colors.outerBorder = Color(255, 0, 0, 0);
            m_colors.cornerRadiusColor = Color(255, 0, 0, 0);
            break;
    }
}

void ThemeManager::DrawRoundedRect(Graphics& g, const Pen& pen, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
    g.DrawPath(&pen, &path);
}

void ThemeManager::DrawTopRoundedBorder(Graphics& g, const Pen& pen, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddLine(x, y + h, x, y + radius);
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddLine(x + w, y + radius, x + w, y + h);
    g.DrawPath(&pen, &path);
}

void ThemeManager::DrawBottomRoundedBorder(Graphics& g, const Pen& pen, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddLine(x, y, x + w, y);
    path.AddLine(x + w, y, x + w, y + h - radius);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.AddLine(x, y + h - radius, x, y);
    g.DrawPath(&pen, &path);
}

void ThemeManager::FillRoundedRect(Graphics& g, const Brush& brush, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
    g.FillPath(&brush, &path);
}

void ThemeManager::FillTopRoundedRect(Graphics& g, const Brush& brush, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddLine(x + w, y + h, x, y + h);
    path.CloseFigure();
    g.FillPath(&brush, &path);
}

void ThemeManager::FillBottomRoundedRect(Graphics& g, const Brush& brush, float x, float y, float w, float h, float radius) {
    GraphicsPath path;
    float d = radius * 2.0f;
    path.AddLine(x, y, x + w, y);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
    g.FillPath(&brush, &path);
}

void ThemeManager::DrawWindowsXPFlag(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;

    // Soft drop shadow for authentic XP look
    float shOff = 1.0f * s;
    SolidBrush shBrush(Color(70, 0, 0, 0));

    // Precise mathematical bezier wave matching Windows XP Luna Start Button flag
    auto makeTile = [&](float px, float py, float w, float h) -> GraphicsPath* {
        GraphicsPath* path = new GraphicsPath();
        path->StartFigure();
        // Top wave: starts dipping, rises to crest, dips down
        path->AddBezier(px, py + 1.2f*s, px + w*0.35f, py - 1.0f*s, px + w*0.7f, py + 1.6f*s, px + w, py + 0.2f*s);
        // Right slanted edge with slight rounding
        path->AddBezier(px + w, py + 0.2f*s, px + w - 0.5f*s, py + h*0.5f, px + w - 1.2f*s, py + h*0.8f, px + w - 1.5f*s, py + h + 0.2f*s);
        // Bottom wave
        path->AddBezier(px + w - 1.5f*s, py + h + 0.2f*s, px + w*0.7f - 1.5f*s, py + h + 1.6f*s, px + w*0.35f - 1.5f*s, py + h - 1.0f*s, px - 1.5f*s, py + h + 1.2f*s);
        // Left slanted edge
        path->AddBezier(px - 1.5f*s, py + h + 1.2f*s, px - 1.0f*s, py + h*0.6f, px - 0.5f*s, py + h*0.3f, px, py + 1.2f*s);
        path->CloseFigure();
        return path;
    };

    float w1 = 9.2f * s;
    float h1 = 8.2f * s;
    float gapX = 2.4f * s;
    float gapY = 2.0f * s;

    // 1. RED TILE (Top-Left)
    float rX = x + 2.0f * s;
    float rY = y + 2.5f * s;
    GraphicsPath* pRed = makeTile(rX, rY, w1, h1);
    GraphicsPath* pRedSh = makeTile(rX + shOff, rY + shOff, w1, h1);
    g.FillPath(&shBrush, pRedSh);
    delete pRedSh;
    LinearGradientBrush brRed(PointF(rX, rY - 2*s), PointF(rX + w1, rY + h1), Color(255, 255, 95, 50), Color(255, 205, 20, 10));
    g.FillPath(&brRed, pRed);

    // 2. GREEN TILE (Top-Right)
    float gX = rX + w1 + gapX;
    float gY = y + 1.2f * s;
    GraphicsPath* pGreen = makeTile(gX, gY, w1, h1);
    GraphicsPath* pGreenSh = makeTile(gX + shOff, gY + shOff, w1, h1);
    g.FillPath(&shBrush, pGreenSh);
    delete pGreenSh;
    LinearGradientBrush brGreen(PointF(gX, gY - 2*s), PointF(gX + w1, gY + h1), Color(255, 140, 220, 40), Color(255, 55, 150, 15));
    g.FillPath(&brGreen, pGreen);

    // 3. BLUE TILE (Bottom-Left)
    float bX = x + 0.6f * s;
    float bY = rY + h1 + gapY;
    GraphicsPath* pBlue = makeTile(bX, bY, w1, h1);
    GraphicsPath* pBlueSh = makeTile(bX + shOff, bY + shOff, w1, h1);
    g.FillPath(&shBrush, pBlueSh);
    delete pBlueSh;
    LinearGradientBrush brBlue(PointF(bX, bY - 2*s), PointF(bX + w1, bY + h1), Color(255, 45, 155, 255), Color(255, 5, 70, 195));
    g.FillPath(&brBlue, pBlue);

    // 4. YELLOW TILE (Bottom-Right)
    float yX = bX + w1 + gapX;
    float yY = gY + h1 + gapY;
    GraphicsPath* pYellow = makeTile(yX, yY, w1, h1);
    GraphicsPath* pYellowSh = makeTile(yX + shOff, yY + shOff, w1, h1);
    g.FillPath(&shBrush, pYellowSh);
    delete pYellowSh;
    LinearGradientBrush brYellow(PointF(yX, yY - 2*s), PointF(yX + w1, yY + h1), Color(255, 255, 225, 45), Color(255, 230, 145, 10));
    g.FillPath(&brYellow, pYellow);

    // Authentic Windows XP 3D Translucent White Gleams along the top-left boundary of each tile
    Pen glossPen(Color(210, 255, 255, 255), 1.2f * s);
    glossPen.SetStartCap(LineCapRound);
    glossPen.SetEndCap(LineCapRound);

    g.DrawBezier(&glossPen, rX + 0.5f*s, rY + 1.2f*s, rX + w1*0.35f, rY - 0.8f*s, rX + w1*0.7f, rY + 1.4f*s, rX + w1 - 0.5f*s, rY + 0.2f*s);
    g.DrawBezier(&glossPen, gX + 0.5f*s, gY + 1.2f*s, gX + w1*0.35f, gY - 0.8f*s, gX + w1*0.7f, gY + 1.4f*s, gX + w1 - 0.5f*s, gY + 0.2f*s);
    g.DrawBezier(&glossPen, bX + 0.5f*s, bY + 1.2f*s, bX + w1*0.35f, bY - 0.8f*s, bX + w1*0.7f, bY + 1.4f*s, bX + w1 - 0.5f*s, bY + 0.2f*s);
    g.DrawBezier(&glossPen, yX + 0.5f*s, yY + 1.2f*s, yX + w1*0.35f, yY - 0.8f*s, yX + w1*0.7f, yY + 1.4f*s, yX + w1 - 0.5f*s, yY + 0.2f*s);

    // Fine dark outline
    Pen borderPen(Color(90, 0, 0, 0), 0.7f * s);
    g.DrawPath(&borderPen, pRed);
    g.DrawPath(&borderPen, pGreen);
    g.DrawPath(&borderPen, pBlue);
    g.DrawPath(&borderPen, pYellow);

    delete pRed;
    delete pGreen;
    delete pBlue;
    delete pYellow;

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawAppIconFallback(Graphics& g, float x, float y, float size, const std::wstring& appName) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    std::wstring nameLower = appName;
    for (auto& ch : nameLower) ch = towlower(ch);

    float s = size / 24.0f;

    if (nameLower.find(L"paint") != std::wstring::npos) {
        // Paint palette with rainbow spots and brush
        GraphicsPath pal;
        pal.AddEllipse(x + 2*s, y + 2*s, 19*s, 19*s);
        LinearGradientBrush palBr(PointF(x, y), PointF(x + size, y + size), Color(255, 245, 215, 150), Color(255, 205, 160, 85));
        g.FillPath(&palBr, &pal);
        Pen palPen(Color(255, 145, 100, 40), 1.0f);
        g.DrawPath(&palPen, &pal);

        // Thumb hole
        SolidBrush hole(Color(255, 255, 255, 255));
        g.FillEllipse(&hole, x + 14*s, y + 13*s, 4*s, 4*s);
        g.DrawEllipse(&palPen, x + 14*s, y + 13*s, 4*s, 4*s);

        // Paint blobs
        SolidBrush redB(Color(255, 235, 40, 30));
        g.FillEllipse(&redB, x + 4*s, y + 6*s, 4*s, 4*s);
        SolidBrush blueB(Color(255, 30, 110, 235));
        g.FillEllipse(&blueB, x + 8*s, y + 4*s, 4*s, 4*s);
        SolidBrush grnB(Color(255, 50, 195, 40));
        g.FillEllipse(&grnB, x + 13*s, y + 5*s, 4*s, 4*s);
        SolidBrush yelB(Color(255, 255, 210, 20));
        g.FillEllipse(&yelB, x + 5*s, y + 12*s, 4*s, 4*s);

        // Brush
        Pen brPen(Color(255, 110, 65, 20), 2.0f*s);
        g.DrawLine(&brPen, x + 18*s, y + 4*s, x + 12*s, y + 14*s);
        SolidBrush tipBr(Color(255, 235, 40, 30));
        g.FillEllipse(&tipBr, x + 11*s, y + 13*s, 3*s, 3*s);

    } else if (nameLower.find(L"word") != std::wstring::npos || nameLower.find(L"docs") != std::wstring::npos) {
        // Microsoft Word Blue Icon `W`
        RectF docRect(x + 3*s, y + 2*s, 18*s, 20*s);
        LinearGradientBrush docBr(docRect, Color(255, 30, 100, 215), Color(255, 15, 60, 150), LinearGradientModeVertical);
        FillRoundedRect(g, docBr, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);
        Pen docPen(Color(255, 10, 45, 115), 1.0f);
        DrawRoundedRect(g, docPen, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);

        FontFamily ff(L"Segoe UI");
        Font wFont(&ff, 13*s, FontStyleBold, UnitPixel);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        SolidBrush wBrush(Color(255, 255, 255, 255));
        g.DrawString(L"W", -1, &wFont, docRect, &sf, &wBrush);

    } else if (nameLower.find(L"excel") != std::wstring::npos || nameLower.find(L"sheets") != std::wstring::npos) {
        // Microsoft Excel Green Icon `X`
        RectF docRect(x + 3*s, y + 2*s, 18*s, 20*s);
        LinearGradientBrush docBr(docRect, Color(255, 35, 160, 75), Color(255, 18, 105, 45), LinearGradientModeVertical);
        FillRoundedRect(g, docBr, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);
        Pen docPen(Color(255, 10, 70, 30), 1.0f);
        DrawRoundedRect(g, docPen, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);

        FontFamily ff(L"Segoe UI");
        Font xFont(&ff, 13*s, FontStyleBold, UnitPixel);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        SolidBrush wBrush(Color(255, 255, 255, 255));
        g.DrawString(L"X", -1, &xFont, docRect, &sf, &wBrush);

    } else if (nameLower.find(L"powerpoint") != std::wstring::npos || nameLower.find(L"slides") != std::wstring::npos) {
        // Microsoft PowerPoint Orange Icon `P`
        RectF docRect(x + 3*s, y + 2*s, 18*s, 20*s);
        LinearGradientBrush docBr(docRect, Color(255, 235, 90, 40), Color(255, 185, 55, 20), LinearGradientModeVertical);
        FillRoundedRect(g, docBr, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);
        Pen docPen(Color(255, 130, 35, 10), 1.0f);
        DrawRoundedRect(g, docPen, docRect.X, docRect.Y, docRect.Width, docRect.Height, 2*s);

        FontFamily ff(L"Segoe UI");
        Font pFont(&ff, 13*s, FontStyleBold, UnitPixel);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);
        SolidBrush wBrush(Color(255, 255, 255, 255));
        g.DrawString(L"P", -1, &pFont, docRect, &sf, &wBrush);

    } else if (nameLower.find(L"kalkulator") != std::wstring::npos || nameLower.find(L"calc") != std::wstring::npos) {
        // Pocket Calculator
        RectF calcRect(x + 3*s, y + 2*s, 18*s, 20*s);
        LinearGradientBrush calcBr(calcRect, Color(255, 75, 140, 230), Color(255, 30, 80, 185), LinearGradientModeVertical);
        FillRoundedRect(g, calcBr, calcRect.X, calcRect.Y, calcRect.Width, calcRect.Height, 2*s);
        Pen calcPen(Color(255, 15, 50, 130), 1.0f);
        DrawRoundedRect(g, calcPen, calcRect.X, calcRect.Y, calcRect.Width, calcRect.Height, 2*s);

        // Screen
        RectF scr(x + 5*s, y + 4*s, 14*s, 5*s);
        SolidBrush scrBr(Color(255, 210, 235, 210));
        g.FillRectangle(&scrBr, scr);
        Pen scrPen(Color(255, 100, 130, 100), 0.8f);
        g.DrawRectangle(&scrPen, scr.X, scr.Y, scr.Width, scr.Height);

        // Keypad buttons
        SolidBrush btnB(Color(255, 245, 245, 250));
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                g.FillRectangle(&btnB, x + 5*s + c*4.5f*s, y + 10.5f*s + r*3.2f*s, 3.5f*s, 2.3f*s);
            }
        }

    } else if (nameLower.find(L"notatnik") != std::wstring::npos || nameLower.find(L"notepad") != std::wstring::npos) {
        // Notepad with spiral & pencil
        RectF padRect(x + 4*s, y + 2*s, 16*s, 20*s);
        SolidBrush padBg(Color(255, 255, 255, 240));
        g.FillRectangle(&padBg, padRect);
        Pen padPen(Color(255, 180, 190, 200), 1.0f);
        g.DrawRectangle(&padPen, padRect.X, padRect.Y, padRect.Width, padRect.Height);

        SolidBrush topHdr(Color(255, 70, 135, 230));
        g.FillRectangle(&topHdr, x + 4*s, y + 2*s, 16*s, 4*s);

        // Lines
        Pen linePen(Color(255, 180, 210, 245), 0.8f);
        g.DrawLine(&linePen, x + 6*s, y + 9*s, x + 18*s, y + 9*s);
        g.DrawLine(&linePen, x + 6*s, y + 12*s, x + 18*s, y + 12*s);
        g.DrawLine(&linePen, x + 6*s, y + 15*s, x + 18*s, y + 15*s);
        g.DrawLine(&linePen, x + 6*s, y + 18*s, x + 14*s, y + 18*s);

        // Yellow Pencil
        Pen pencilPen(Color(255, 245, 195, 30), 2.0f*s);
        g.DrawLine(&pencilPen, x + 19*s, y + 5*s, x + 12*s, y + 19*s);

    } else if (nameLower.find(L"ustawienia") != std::wstring::npos || nameLower.find(L"settings") != std::wstring::npos) {
        // Metallic Gears
        RectF gear1(x + 3*s, y + 3*s, 13*s, 13*s);
        LinearGradientBrush g1Br(gear1, Color(255, 130, 140, 160), Color(255, 75, 85, 105), LinearGradientModeForwardDiagonal);
        g.FillEllipse(&g1Br, gear1);
        SolidBrush c1Br(Color(255, 255, 255, 255));
        g.FillEllipse(&c1Br, x + 7*s, y + 7*s, 5*s, 5*s);

        RectF gear2(x + 10*s, y + 10*s, 11*s, 11*s);
        LinearGradientBrush g2Br(gear2, Color(255, 90, 155, 235), Color(255, 35, 90, 185), LinearGradientModeForwardDiagonal);
        g.FillEllipse(&g2Br, gear2);
        g.FillEllipse(&c1Br, x + 13.5f*s, y + 13.5f*s, 4*s, 4*s);

    } else if (nameLower.find(L"terminal") != std::wstring::npos || nameLower.find(L"poleceń") != std::wstring::npos || nameLower.find(L"cmd") != std::wstring::npos) {
        // Black Console `>_`
        RectF conRect(x + 2*s, y + 3*s, 20*s, 18*s);
        SolidBrush conBg(Color(255, 20, 20, 24));
        FillRoundedRect(g, conBg, conRect.X, conRect.Y, conRect.Width, conRect.Height, 2*s);
        Pen conPen(Color(255, 90, 95, 110), 1.0f);
        DrawRoundedRect(g, conPen, conRect.X, conRect.Y, conRect.Width, conRect.Height, 2*s);

        SolidBrush tbBr(Color(255, 60, 65, 80));
        g.FillRectangle(&tbBr, x + 2*s, y + 3*s, 20*s, 4*s);

        FontFamily ff(L"Consolas");
        Font cFont(&ff, 9*s, FontStyleBold, UnitPixel);
        SolidBrush grnBr(Color(255, 60, 240, 80));
        g.DrawString(L">_", -1, &cFont, PointF(x + 4*s, y + 8*s), &grnBr);

    } else {
        // Generic Classic XP Application Window
        RectF winRect(x + 3*s, y + 3*s, 18*s, 18*s);
        SolidBrush winBg(Color(255, 245, 248, 252));
        FillRoundedRect(g, winBg, winRect.X, winRect.Y, winRect.Width, winRect.Height, 2*s);
        Pen winPen(Color(255, 100, 120, 160), 1.0f);
        DrawRoundedRect(g, winPen, winRect.X, winRect.Y, winRect.Width, winRect.Height, 2*s);

        SolidBrush hdrBr(Color(255, 30, 95, 215));
        g.FillRectangle(&hdrBr, x + 3*s, y + 3*s, 18*s, 4.5f*s);

        SolidBrush btnRed(Color(255, 230, 60, 50));
        g.FillRectangle(&btnRed, x + 17*s, y + 4*s, 3*s, 2.5f*s);

        // Windows Logo inside
        ThemeManager::DrawWindowsXPFlag(g, x + 5*s, y + 8.5f*s, 12*s);
    }

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawUserAvatarFrame(Graphics& g, float x, float y, float size, HBITMAP hUserBmp) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    RectF shadowRect(x + 2, y + 2, size, size);
    SolidBrush shadowBrush(Color(60, 0, 0, 0));
    FillRoundedRect(g, shadowBrush, shadowRect.X, shadowRect.Y, shadowRect.Width, shadowRect.Height, 4.0f);

    SolidBrush frameBrush(Color(255, 255, 255, 255));
    FillRoundedRect(g, frameBrush, x, y, size, size, 4.0f);
    Pen framePen(Color(255, 200, 215, 235), 1.5f);
    DrawRoundedRect(g, framePen, x, y, size, size, 4.0f);

    float margin = 3.0f;
    RectF imgRect(x + margin, y + margin, size - margin * 2, size - margin * 2);

    if (hUserBmp) {
        Bitmap bmp(hUserBmp, NULL);
        g.DrawImage(&bmp, imgRect.X, imgRect.Y, imgRect.Width, imgRect.Height);
    } else {
        LinearGradientBrush bgBrush(imgRect, Color(255, 75, 145, 235), Color(255, 25, 75, 180), LinearGradientModeVertical);
        g.FillRectangle(&bgBrush, imgRect);

        // Chess Knight avatar
        GraphicsPath knight;
        float kx = imgRect.X + imgRect.Width * 0.2f;
        float ky = imgRect.Y + imgRect.Height * 0.15f;
        float kw = imgRect.Width * 0.6f;
        float kh = imgRect.Height * 0.7f;

        knight.StartFigure();
        knight.AddArc(kx + kw*0.2f, ky, kw*0.6f, kh*0.35f, 200, 140);
        knight.AddLine(kx + kw*0.85f, ky + kh*0.3f, kx + kw*0.95f, ky + kh*0.6f);
        knight.AddLine(kx + kw*0.95f, ky + kh*0.6f, kx + kw*0.65f, ky + kh*0.75f);
        knight.AddLine(kx + kw*0.8f, ky + kh*0.9f, kx + kw*0.15f, ky + kh*0.9f);
        knight.AddLine(kx + kw*0.25f, ky + kh*0.6f, kx + kw*0.05f, ky + kh*0.4f);
        knight.CloseFigure();

        SolidBrush knightBrush(Color(255, 255, 255, 255));
        g.FillPath(&knightBrush, &knight);
        Pen knightPen(Color(180, 20, 50, 120), 1.0f);
        g.DrawPath(&knightPen, &knight);
    }

    Pen innerPen(Color(100, 0, 0, 0), 1.0f);
    g.DrawRectangle(&innerPen, imgRect.X, imgRect.Y, imgRect.Width, imgRect.Height);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawGreenArrowButton(Graphics& g, float x, float y, float size, bool isHovered) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    RectF btnRect(x, y, size, size);
    float r = size * 0.25f;

    // Outer Shadow
    RectF shRect(x + 1, y + 1, size, size);
    SolidBrush shBrush(Color(50, 0, 0, 0));
    FillRoundedRect(g, shBrush, shRect.X, shRect.Y, shRect.Width, shRect.Height, r);

    // Green 3D Background Gradient
    Color topC = isHovered ? Color(255, 125, 225, 75) : Color(255, 85, 200, 48);
    Color botC = isHovered ? Color(255, 55, 160, 28)  : Color(255, 32, 125, 18);
    LinearGradientBrush bgBrush(btnRect, topC, botC, LinearGradientModeVertical);
    FillRoundedRect(g, bgBrush, x, y, size, size, r);

    // Top Gloss Arc
    RectF glossRect(x + 1.0f, y + 1.0f, size - 2.0f, size * 0.45f);
    LinearGradientBrush glossBrush(glossRect, Color(180, 255, 255, 255), Color(0, 255, 255, 255), LinearGradientModeVertical);
    FillRoundedRect(g, glossBrush, glossRect.X, glossRect.Y, glossRect.Width, glossRect.Height, r * 0.8f);

    // Dark Border
    Pen borderPen(Color(255, 18, 75, 12), 1.0f);
    DrawRoundedRect(g, borderPen, x, y, size, size, r);

    // White Arrow Triangle `▶`
    GraphicsPath arrow;
    float ax = x + size * 0.35f;
    float ay = y + size * 0.26f;
    float ah = size * 0.48f;
    float aw = size * 0.38f;

    arrow.StartFigure();
    arrow.AddLine(ax, ay, ax + aw, ay + ah * 0.5f);
    arrow.AddLine(ax + aw, ay + ah * 0.5f, ax, ay + ah);
    arrow.CloseFigure();

    SolidBrush arrowBrush(Color(255, 255, 255, 255));
    g.FillPath(&arrowBrush, &arrow);
    Pen arrowPen(Color(180, 10, 60, 10), 0.8f);
    g.DrawPath(&arrowPen, &arrow);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawMyDocumentsIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    GraphicsPath backFolder;
    backFolder.AddLine(x + 2*s, y + 7*s, x + 8*s, y + 7*s);
    backFolder.AddLine(x + 10*s, y + 5*s, x + 21*s, y + 5*s);
    backFolder.AddLine(x + 21*s, y + 19*s, x + 2*s, y + 19*s);
    backFolder.CloseFigure();
    LinearGradientBrush backBrush(PointF(x, y), PointF(x, y + size), Color(255, 245, 205, 80), Color(255, 215, 150, 30));
    g.FillPath(&backBrush, &backFolder);

    RectF docRect(x + 5*s, y + 2*s, 12*s, 14*s);
    SolidBrush docBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&docBrush, docRect);
    Pen docPen(Color(255, 120, 160, 210), 1.0f);
    g.DrawRectangle(&docPen, docRect.X, docRect.Y, docRect.Width, docRect.Height);
    SolidBrush blueHdr(Color(255, 60, 130, 220));
    g.FillRectangle(&blueHdr, x + 6*s, y + 3*s, 10*s, 3*s);

    GraphicsPath frontFolder;
    frontFolder.AddLine(x + 1*s, y + 10*s, x + 23*s, y + 10*s);
    frontFolder.AddLine(x + 21*s, y + 22*s, x + 1*s, y + 22*s);
    frontFolder.CloseFigure();
    LinearGradientBrush frontBrush(PointF(x, y + 10*s), PointF(x, y + 22*s), Color(255, 255, 225, 110), Color(255, 230, 165, 45));
    g.FillPath(&frontBrush, &frontFolder);
    Pen frontPen(Color(255, 180, 110, 15), 1.0f);
    g.DrawPath(&frontPen, &frontFolder);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawMyPicturesIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    DrawMyDocumentsIcon(g, x, y, size);

    RectF picRect(x + 6*s, y + 3*s, 13*s, 10*s);
    SolidBrush picBg(Color(255, 255, 255, 255));
    g.FillRectangle(&picBg, picRect);
    Pen picPen(Color(255, 160, 160, 160), 0.8f);
    g.DrawRectangle(&picPen, picRect.X, picRect.Y, picRect.Width, picRect.Height);

    SolidBrush skyBrush(Color(255, 100, 170, 240));
    g.FillRectangle(&skyBrush, x + 7*s, y + 4*s, 11*s, 5*s);
    SolidBrush sunBrush(Color(255, 255, 215, 0));
    g.FillEllipse(&sunBrush, x + 13*s, y + 5*s, 3*s, 3*s);
    SolidBrush hillBrush(Color(255, 80, 175, 40));
    g.FillEllipse(&hillBrush, x + 6*s, y + 7*s, 13*s, 5*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawMyMusicIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    DrawMyDocumentsIcon(g, x, y, size);

    RectF cdRect(x + 6*s, y + 2*s, 13*s, 13*s);
    LinearGradientBrush cdBrush(cdRect, Color(255, 240, 245, 255), Color(255, 190, 205, 225), LinearGradientModeForwardDiagonal);
    g.FillEllipse(&cdBrush, cdRect);
    Pen cdPen(Color(255, 130, 155, 185), 1.0f);
    g.DrawEllipse(&cdPen, cdRect);

    Pen glintPen(Color(180, 255, 130, 220), 1.5f);
    g.DrawArc(&glintPen, cdRect, 45, 60);

    RectF holeRect(x + 10.5f*s, y + 6.5f*s, 4*s, 4*s);
    SolidBrush holeBrush(Color(255, 214, 230, 251));
    g.FillEllipse(&holeBrush, holeRect);
    g.DrawEllipse(&cdPen, holeRect);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawMyComputerIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF monRect(x + 2*s, y + 2*s, 15*s, 13*s);
    LinearGradientBrush monBrush(monRect, Color(255, 240, 242, 248), Color(255, 185, 190, 205), LinearGradientModeVertical);
    FillRoundedRect(g, monBrush, monRect.X, monRect.Y, monRect.Width, monRect.Height, 2*s);
    Pen monPen(Color(255, 110, 115, 130), 1.0f);
    DrawRoundedRect(g, monPen, monRect.X, monRect.Y, monRect.Width, monRect.Height, 2*s);

    RectF scrRect(x + 4*s, y + 4*s, 11*s, 9*s);
    LinearGradientBrush scrBrush(scrRect, Color(255, 50, 140, 240), Color(255, 15, 75, 185), LinearGradientModeVertical);
    g.FillRectangle(&scrBrush, scrRect);

    SolidBrush standBrush(Color(255, 180, 185, 200));
    g.FillRectangle(&standBrush, x + 7*s, y + 15*s, 5*s, 3*s);
    g.FillRectangle(&standBrush, x + 5*s, y + 18*s, 9*s, 2*s);

    RectF pcRect(x + 16*s, y + 5*s, 6*s, 15*s);
    LinearGradientBrush pcBrush(pcRect, Color(255, 235, 238, 245), Color(255, 170, 175, 190), LinearGradientModeVertical);
    FillRoundedRect(g, pcBrush, pcRect.X, pcRect.Y, pcRect.Width, pcRect.Height, 1.5f*s);
    DrawRoundedRect(g, monPen, pcRect.X, pcRect.Y, pcRect.Width, pcRect.Height, 1.5f*s);

    SolidBrush driveBrush(Color(255, 130, 135, 145));
    g.FillRectangle(&driveBrush, x + 17*s, y + 7*s, 4*s, 1.5f*s);
    SolidBrush ledBrush(Color(255, 50, 220, 50));
    g.FillEllipse(&ledBrush, x + 18.5f*s, y + 15*s, 1.5f*s, 1.5f*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawRecentDocsIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF docRect(x + 4*s, y + 2*s, 12*s, 16*s);
    SolidBrush docBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&docBrush, docRect);
    Pen docPen(Color(255, 120, 140, 180), 1.0f);
    g.DrawRectangle(&docPen, docRect.X, docRect.Y, docRect.Width, docRect.Height);

    SolidBrush lineBrush(Color(255, 130, 170, 225));
    g.FillRectangle(&lineBrush, x + 6*s, y + 5*s, 8*s, 1.5f*s);
    g.FillRectangle(&lineBrush, x + 6*s, y + 8*s, 6*s, 1.5f*s);
    g.FillRectangle(&lineBrush, x + 6*s, y + 11*s, 7*s, 1.5f*s);

    RectF clkRect(x + 10*s, y + 10*s, 12*s, 12*s);
    LinearGradientBrush clkBrush(clkRect, Color(255, 255, 255, 255), Color(255, 210, 225, 245), LinearGradientModeVertical);
    g.FillEllipse(&clkBrush, clkRect);
    Pen clkPen(Color(255, 50, 110, 200), 1.2f);
    g.DrawEllipse(&clkPen, clkRect);

    Pen handPen(Color(255, 200, 30, 20), 1.0f);
    g.DrawLine(&handPen, x + 16*s, y + 16*s, x + 16*s, y + 12*s);
    g.DrawLine(&handPen, x + 16*s, y + 16*s, x + 19*s, y + 16*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawControlPanelIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF boardRect(x + 3*s, y + 3*s, 16*s, 18*s);
    LinearGradientBrush boardBrush(boardRect, Color(255, 75, 140, 230), Color(255, 30, 80, 185), LinearGradientModeVertical);
    FillRoundedRect(g, boardBrush, boardRect.X, boardRect.Y, boardRect.Width, boardRect.Height, 2*s);
    Pen boardPen(Color(255, 15, 50, 130), 1.0f);
    DrawRoundedRect(g, boardPen, boardRect.X, boardRect.Y, boardRect.Width, boardRect.Height, 2*s);

    RectF pprRect(x + 5*s, y + 6*s, 12*s, 13*s);
    SolidBrush pprBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&pprBrush, pprRect);

    SolidBrush clipBrush(Color(255, 210, 215, 225));
    FillRoundedRect(g, clipBrush, x + 8*s, y + 2*s, 6*s, 3*s, 1*s);

    Pen checkPen(Color(255, 220, 40, 30), 2.0f);
    g.DrawLine(&checkPen, x + 7*s, y + 13*s, x + 10*s, y + 16*s);
    g.DrawLine(&checkPen, x + 10*s, y + 16*s, x + 15*s, y + 9*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawDefaultProgramsIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF discRect(x + 2*s, y + 2*s, 20*s, 20*s);
    
    // 4 quadrants
    SolidBrush bBlue(Color(255, 45, 125, 235));
    SolidBrush bRed(Color(255, 235, 60, 40));
    SolidBrush bGrn(Color(255, 65, 185, 45));
    SolidBrush bYel(Color(255, 255, 200, 25));

    g.FillPie(&bRed, discRect.X, discRect.Y, discRect.Width, discRect.Height, 180, 90);
    g.FillPie(&bGrn, discRect.X, discRect.Y, discRect.Width, discRect.Height, 270, 90);
    g.FillPie(&bYel, discRect.X, discRect.Y, discRect.Width, discRect.Height, 0, 90);
    g.FillPie(&bBlue, discRect.X, discRect.Y, discRect.Width, discRect.Height, 90, 90);

    Pen discPen(Color(255, 110, 120, 140), 1.0f);
    g.DrawEllipse(&discPen, discRect);

    // Center hole
    RectF hole(x + 9*s, y + 9*s, 6*s, 6*s);
    SolidBrush holeBr(Color(255, 214, 230, 251));
    g.FillEllipse(&holeBr, hole);
    g.DrawEllipse(&discPen, hole);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawPrintersIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF prtRect(x + 3*s, y + 9*s, 18*s, 11*s);
    LinearGradientBrush prtBrush(prtRect, Color(255, 245, 247, 252), Color(255, 195, 200, 215), LinearGradientModeVertical);
    FillRoundedRect(g, prtBrush, prtRect.X, prtRect.Y, prtRect.Width, prtRect.Height, 2*s);
    Pen prtPen(Color(255, 120, 125, 140), 1.0f);
    DrawRoundedRect(g, prtPen, prtRect.X, prtRect.Y, prtRect.Width, prtRect.Height, 2*s);

    RectF topPpr(x + 6*s, y + 3*s, 12*s, 7*s);
    SolidBrush pprBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&pprBrush, topPpr);
    Pen pprPen(Color(255, 150, 155, 170), 0.8f);
    g.DrawRectangle(&pprPen, topPpr.X, topPpr.Y, topPpr.Width, topPpr.Height);

    SolidBrush slotBrush(Color(255, 60, 65, 75));
    g.FillRectangle(&slotBrush, x + 5*s, y + 13*s, 14*s, 2*s);
    SolidBrush outPpr(Color(255, 255, 255, 255));
    g.FillRectangle(&outPpr, x + 7*s, y + 14*s, 10*s, 5*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawSearchIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    Pen handlePen(Color(255, 220, 120, 20), 3.5f * s);
    handlePen.SetStartCap(LineCapRound);
    handlePen.SetEndCap(LineCapRound);
    g.DrawLine(&handlePen, x + 15*s, y + 15*s, x + 22*s, y + 22*s);

    RectF lensRect(x + 2*s, y + 2*s, 14*s, 14*s);
    LinearGradientBrush lensBrush(lensRect, Color(220, 230, 245, 255), Color(180, 140, 195, 245), LinearGradientModeForwardDiagonal);
    g.FillEllipse(&lensBrush, lensRect);
    Pen rimPen(Color(255, 150, 160, 180), 2.0f * s);
    g.DrawEllipse(&rimPen, lensRect);

    Pen glarePen(Color(220, 255, 255, 255), 1.2f * s);
    g.DrawArc(&glarePen, x + 4*s, y + 4*s, 10*s, 10*s, 200, 70);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawHelpIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF circRect(x + 2*s, y + 2*s, 20*s, 20*s);
    LinearGradientBrush circBrush(circRect, Color(255, 70, 145, 240), Color(255, 20, 70, 190), LinearGradientModeVertical);
    g.FillEllipse(&circBrush, circRect);

    RectF glossRect(x + 4*s, y + 3*s, 16*s, 9*s);
    LinearGradientBrush glossBrush(glossRect, Color(160, 255, 255, 255), Color(0, 255, 255, 255), LinearGradientModeVertical);
    g.FillEllipse(&glossBrush, glossRect);

    Pen rimPen(Color(255, 15, 55, 150), 1.2f);
    g.DrawEllipse(&rimPen, circRect);

    FontFamily ff(L"Tahoma");
    Font qFont(&ff, 13.0f * s, FontStyleBold, UnitPixel);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    SolidBrush whiteBrush(Color(255, 255, 255, 255));
    g.DrawString(L"?", -1, &qFont, circRect, &sf, &whiteBrush);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawRunIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    Pen speedPen(Color(255, 75, 155, 245), 1.5f * s);
    g.DrawLine(&speedPen, x + 1*s, y + 8*s, x + 7*s, y + 8*s);
    g.DrawLine(&speedPen, x + 2*s, y + 12*s, x + 8*s, y + 12*s);
    g.DrawLine(&speedPen, x + 1*s, y + 16*s, x + 7*s, y + 16*s);

    RectF dlgRect(x + 7*s, y + 5*s, 15*s, 14*s);
    SolidBrush dlgBg(Color(255, 245, 245, 250));
    g.FillRectangle(&dlgBg, dlgRect);
    Pen dlgPen(Color(255, 100, 110, 130), 1.0f);
    g.DrawRectangle(&dlgPen, dlgRect.X, dlgRect.Y, dlgRect.Width, dlgRect.Height);

    SolidBrush tbBrush(Color(255, 45, 110, 215));
    g.FillRectangle(&tbBrush, x + 8*s, y + 6*s, 13*s, 3*s);

    SolidBrush editBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&editBrush, x + 9*s, y + 11*s, 11*s, 4*s);
    Pen editPen(Color(255, 160, 165, 180), 0.8f);
    g.DrawRectangle(&editPen, x + 9*s, y + 11*s, 11*s, 4*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawLogOffSquareIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF sqRect(x + 1*s, y + 1*s, 22*s, 22*s);
    LinearGradientBrush sqBrush(sqRect, Color(255, 255, 185, 45), Color(255, 220, 120, 15), LinearGradientModeVertical);
    FillRoundedRect(g, sqBrush, sqRect.X, sqRect.Y, sqRect.Width, sqRect.Height, 3*s);
    Pen sqPen(Color(255, 180, 85, 10), 1.0f);
    DrawRoundedRect(g, sqPen, sqRect.X, sqRect.Y, sqRect.Width, sqRect.Height, 3*s);

    Pen keyPen(Color(255, 255, 255, 255), 1.8f * s);
    keyPen.SetStartCap(LineCapRound);
    keyPen.SetEndCap(LineCapRound);
    g.DrawEllipse(&keyPen, x + 5*s, y + 5*s, 7*s, 7*s);
    g.DrawLine(&keyPen, x + 11*s, y + 11*s, x + 18*s, y + 18*s);
    g.DrawLine(&keyPen, x + 15*s, y + 15*s, x + 17*s, y + 13*s);
    g.DrawLine(&keyPen, x + 17*s, y + 17*s, x + 19*s, y + 15*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawTurnOffSquareIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float s = size / 24.0f;
    RectF sqRect(x + 1*s, y + 1*s, 22*s, 22*s);
    LinearGradientBrush sqBrush(sqRect, Color(255, 255, 80, 65), Color(255, 195, 25, 20), LinearGradientModeVertical);
    FillRoundedRect(g, sqBrush, sqRect.X, sqRect.Y, sqRect.Width, sqRect.Height, 3*s);
    Pen sqPen(Color(255, 140, 20, 15), 1.0f);
    DrawRoundedRect(g, sqPen, sqRect.X, sqRect.Y, sqRect.Width, sqRect.Height, 3*s);

    Pen pwrPen(Color(255, 255, 255, 255), 2.0f * s);
    pwrPen.SetStartCap(LineCapRound);
    pwrPen.SetEndCap(LineCapRound);
    RectF arcRect(x + 6*s, y + 6*s, 12*s, 12*s);
    g.DrawArc(&pwrPen, arcRect, -50, 280);
    g.DrawLine(&pwrPen, x + 12*s, y + 5*s, x + 12*s, y + 11*s);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawPowerIcon(Graphics& g, float x, float y, float size) {
    DrawTurnOffSquareIcon(g, x, y, size);
}

void ThemeManager::DrawLogOffIcon(Graphics& g, float x, float y, float size) {
    DrawLogOffSquareIcon(g, x, y, size);
}

void ThemeManager::DrawRestartIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    RectF circleRect(x, y, size, size);
    LinearGradientBrush greenBrush(circleRect, Color(255, 110, 215, 60), Color(255, 45, 155, 25), LinearGradientModeVertical);
    g.FillEllipse(&greenBrush, circleRect);

    Pen borderPen(Color(255, 25, 110, 15), 1.2f);
    g.DrawEllipse(&borderPen, circleRect);

    Pen symPen(Color(255, 255, 255, 255), size * 0.11f);
    symPen.SetStartCap(LineCapRound);
    symPen.SetEndCap(LineCapRound);

    RectF arcRect(x + size*0.25f, y + size*0.25f, size*0.5f, size*0.5f);
    g.DrawArc(&symPen, arcRect, 45, 260);

    PointF p1(x + size*0.62f, y + size*0.20f);
    PointF p2(x + size*0.78f, y + size*0.32f);
    PointF p3(x + size*0.62f, y + size*0.44f);
    g.DrawLine(&symPen, p1, p2);
    g.DrawLine(&symPen, p2, p3);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawStandbyIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    RectF circleRect(x, y, size, size);
    LinearGradientBrush amberBrush(circleRect, Color(255, 255, 200, 50), Color(255, 215, 135, 15), LinearGradientModeVertical);
    g.FillEllipse(&amberBrush, circleRect);

    Pen borderPen(Color(255, 160, 95, 10), 1.2f);
    g.DrawEllipse(&borderPen, circleRect);

    GraphicsPath moon;
    float mx = x + size*0.28f;
    float my = y + size*0.25f;
    float ms = size * 0.48f;
    moon.AddArc(mx, my, ms, ms, 90, 180);
    moon.AddArc(mx + ms*0.2f, my + ms*0.1f, ms*0.75f, ms*0.8f, 270, -180);
    moon.CloseFigure();

    SolidBrush whiteBrush(Color(255, 255, 255, 255));
    g.FillPath(&whiteBrush, &moon);

    g.SetSmoothingMode(oldSM);
}

void ThemeManager::DrawAlphaIcon(Graphics& g, HICON hIcon, float x, float y, float size) {
    if (!hIcon) return;

    ICONINFO ii = { 0 };
    if (!GetIconInfo(hIcon, &ii)) {
        Bitmap bmp(hIcon);
        g.DrawImage(&bmp, x, y, size, size);
        return;
    }

    BITMAP bm = { 0 };
    GetObject(ii.hbmColor ? ii.hbmColor : ii.hbmMask, sizeof(bm), &bm);
    int w = bm.bmWidth;
    int h = ii.hbmColor ? bm.bmHeight : bm.bmHeight / 2;

    if (w <= 0 || h <= 0) {
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
        Bitmap bmp(hIcon);
        g.DrawImage(&bmp, x, y, size, size);
        return;
    }

    HDC hdcScreen = GetDC(NULL);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    DWORD* pPixels = nullptr;
    HBITMAP hDib = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, (void**)&pPixels, NULL, 0);
    HBITMAP hOld = (HBITMAP)SelectObject(hdcMem, hDib);

    memset(pPixels, 0, w * h * 4);
    DrawIconEx(hdcMem, 0, 0, hIcon, w, h, 0, NULL, DI_NORMAL);

    bool hasAlpha = false;
    for (int i = 0; i < w * h; ++i) {
        if ((pPixels[i] & 0xFF000000) != 0) {
            hasAlpha = true;
            break;
        }
    }

    if (!hasAlpha && ii.hbmMask) {
        HDC hdcMask = CreateCompatibleDC(hdcScreen);
        HBITMAP hOldMask = (HBITMAP)SelectObject(hdcMask, ii.hbmMask);
        for (int row = 0; row < h; ++row) {
            for (int col = 0; col < w; ++col) {
                COLORREF maskColor = GetPixel(hdcMask, col, row);
                int idx = row * w + col;
                if (maskColor == RGB(0, 0, 0)) {
                    pPixels[idx] |= 0xFF000000;
                } else {
                    pPixels[idx] = 0x00000000;
                }
            }
        }
        SelectObject(hdcMask, hOldMask);
        DeleteDC(hdcMask);
    }

    Bitmap alphaBmp(w, h, w * 4, PixelFormat32bppARGB, (BYTE*)pPixels);
    g.DrawImage(&alphaBmp, x, y, size, size);

    SelectObject(hdcMem, hOld);
    DeleteObject(hDib);
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdcScreen);

    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
}

void ThemeManager::DrawYellowFolderIcon(Graphics& g, float x, float y, float size) {
    SmoothingMode oldSM = g.GetSmoothingMode();
    g.SetSmoothingMode(SmoothingModeAntiAlias);

    float fx = x + size * 0.05f;
    float fy = y + size * 0.12f;
    float fw = size * 0.90f;
    float fh = size * 0.76f;

    // 1. Back flap / tab (Warm Golden Ochre)
    GraphicsPath backTab;
    backTab.StartFigure();
    backTab.AddLine(fx + 2.0f, fy + 4.0f, fx + fw * 0.45f, fy + 4.0f);
    backTab.AddLine(fx + fw * 0.52f, fy + 7.0f, fx + fw - 2.0f, fy + 7.0f);
    backTab.AddLine(fx + fw - 2.0f, fy + fh - 2.0f, fx + 2.0f, fy + fh - 2.0f);
    backTab.CloseFigure();

    LinearGradientBrush backBrush(PointF(fx, fy), PointF(fx, fy + fh), 
        Color(255, 248, 205, 100), Color(255, 215, 155, 45));
    g.FillPath(&backBrush, &backTab);
    Pen backPen(Color(255, 190, 130, 30), 1.0f);
    g.DrawPath(&backPen, &backTab);

    // 2. White Paper sheets inside
    RectF paperRect(fx + 3.0f, fy + 5.0f, fw - 6.0f, fh * 0.5f);
    SolidBrush paperBrush(Color(255, 255, 255, 255));
    g.FillRectangle(&paperBrush, paperRect);
    Pen paperPen(Color(255, 200, 205, 215), 1.0f);
    g.DrawRectangle(&paperPen, paperRect.X, paperRect.Y, paperRect.Width, paperRect.Height);

    // 3. Front Flap (Rich 3D Yellow XP Folder)
    GraphicsPath frontFlap;
    frontFlap.StartFigure();
    frontFlap.AddLine(fx, fy + fh * 0.32f, fx + fw, fy + fh * 0.32f);
    frontFlap.AddLine(fx + fw - 1.0f, fy + fh, fx + 1.0f, fy + fh);
    frontFlap.CloseFigure();

    LinearGradientBrush frontBrush(PointF(fx, fy + fh * 0.32f), PointF(fx, fy + fh),
        Color(255, 255, 235, 140), Color(255, 230, 160, 45));
    g.FillPath(&frontBrush, &frontFlap);

    // Top highlight on front flap
    Pen hlPen(Color(255, 255, 255, 220), 1.0f);
    g.DrawLine(&hlPen, fx + 1.0f, fy + fh * 0.32f + 1.0f, fx + fw - 1.0f, fy + fh * 0.32f + 1.0f);

    Pen frontPen(Color(255, 180, 120, 25), 1.0f);
    g.DrawPath(&frontPen, &frontFlap);

    g.SetSmoothingMode(oldSM);
}


