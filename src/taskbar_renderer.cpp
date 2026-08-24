#include "taskbar_renderer.h"

using namespace Gdiplus;

void TaskbarRenderer::DrawTaskbarBackground(Graphics& g, int width, int height, XPTheme theme, const ThemeColors& colors) {
    // Determine Windows 11 taskbar background color
    bool isLight = false;
    DWORD lightVal = 0, szVal = sizeof(lightVal);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"SystemUsesLightTheme", RRF_RT_REG_DWORD, NULL, &lightVal, &szVal) == ERROR_SUCCESS) {
        isLight = (lightVal != 0);
    }
    Color win11Bg = isLight ? Color(255, 243, 243, 243) : Color(255, 28, 28, 28);

    if (theme == XPTheme::Classic) {
        // Classic Windows 98/2000 3D Gray Taskbar
        SolidBrush bgBrush(Color(255, 212, 208, 200));
        g.FillRectangle(&bgBrush, 0, 0, width, height);

        Pen lightPen(Color(255, 255, 255, 255), 1.0f);
        g.DrawLine(&lightPen, 0, 0, width, 0);

        Pen darkPen(Color(255, 128, 128, 128), 1.0f);
        g.DrawLine(&darkPen, 0, 1, width, 1);
        return;
    }

    // Modern Luna / Royale / Zune Gradients
    Color topCol, botCol, highlightCol;
    switch (theme) {
        case XPTheme::LunaSilver:
            topCol = Color(255, 238, 238, 238);
            botCol = Color(255, 192, 192, 196);
            highlightCol = Color(200, 255, 255, 255);
            break;
        case XPTheme::LunaOlive:
            topCol = Color(255, 168, 185, 140);
            botCol = Color(255, 115, 138, 90);
            highlightCol = Color(200, 220, 235, 200);
            break;
        case XPTheme::Royale:
        case XPTheme::RoyaleBlue:
            topCol = Color(255, 45, 115, 230);
            botCol = Color(255, 15, 60, 170);
            highlightCol = Color(220, 120, 180, 255);
            break;
        case XPTheme::Zune:
            topCol = Color(255, 45, 45, 45);
            botCol = Color(255, 20, 20, 20);
            highlightCol = Color(160, 255, 140, 20);
            break;
        case XPTheme::LunaBlue:
        default:
            topCol = Color(255, 36, 94, 220);
            botCol = Color(255, 0, 50, 160);
            highlightCol = Color(220, 90, 160, 255);
            break;
    }

    float fadeWidth = 80.0f;
    if (fadeWidth > (float)width * 0.4f) fadeWidth = (float)width * 0.4f;
    float solidW = (float)width - fadeWidth;

    // 1. Solid XP gradient for the main bar
    RectF bgRect(0.0f, 0.0f, solidW + 1.0f, (float)height);
    LinearGradientBrush bgBrush(bgRect, topCol, botCol, LinearGradientModeVertical);
    g.FillRectangle(&bgBrush, bgRect);

    // 2. Smooth horizontal fade transition into Windows 11 taskbar color
    RectF fadeRect(solidW, 0.0f, fadeWidth, (float)height);
    LinearGradientBrush fadeXPBrush(fadeRect, topCol, botCol, LinearGradientModeVertical);
    g.FillRectangle(&fadeXPBrush, fadeRect);

    LinearGradientBrush blendBrush(PointF(solidW, 0.0f), PointF((float)width, 0.0f), 
        Color(0, win11Bg.GetR(), win11Bg.GetG(), win11Bg.GetB()), 
        Color(255, win11Bg.GetR(), win11Bg.GetG(), win11Bg.GetB()));
    g.FillRectangle(&blendBrush, fadeRect);

    // Top Highlight Line
    Pen hlPen(highlightCol, 1.0f);
    g.DrawLine(&hlPen, 0.0f, 0.5f, solidW, 0.5f);

    // Bottom dark accent line
    Pen botPen(Color(120, 0, 0, 0), 1.0f);
    g.DrawLine(&botPen, 0.0f, (float)height - 0.5f, (float)width, (float)height - 0.5f);
}

void TaskbarRenderer::DrawTaskTile(Graphics& g, const TaskItem& item, bool isActive, bool isHovered, XPTheme theme, const ThemeColors& colors) {
    float x = (float)item.rect.left;
    float y = (float)item.rect.top;
    float w = (float)(item.rect.right - item.rect.left);
    float h = (float)(item.rect.bottom - item.rect.top);

    if (w < 10.0f || h < 10.0f) return;

    if (theme == XPTheme::Classic) {
        // Classic 3D Bevel Button
        SolidBrush bg(Color(255, 212, 208, 200));
        g.FillRectangle(&bg, x, y, w, h);

        Pen lightPen(isActive ? Color(255, 128, 128, 128) : Color(255, 255, 255, 255), 1.0f);
        Pen darkPen(isActive ? Color(255, 255, 255, 255) : Color(255, 128, 128, 128), 1.0f);
        Pen blackPen(isActive ? Color(255, 255, 255, 255) : Color(255, 0, 0, 0), 1.0f);

        if (isActive) {
            g.DrawLine(&darkPen, x, y, x + w - 1, y);
            g.DrawLine(&darkPen, x, y, x, y + h - 1);
            g.DrawLine(&lightPen, x, y + h - 1, x + w - 1, y + h - 1);
            g.DrawLine(&lightPen, x + w - 1, y, x + w - 1, y + h - 1);
        } else {
            g.DrawLine(&lightPen, x, y, x + w - 1, y);
            g.DrawLine(&lightPen, x, y, x, y + h - 1);
            g.DrawLine(&darkPen, x + 1, y + h - 2, x + w - 2, y + h - 2);
            g.DrawLine(&darkPen, x + w - 2, y + 1, x + w - 2, y + h - 2);
            g.DrawLine(&blackPen, x, y + h - 1, x + w - 1, y + h - 1);
            g.DrawLine(&blackPen, x + w - 1, y, x + w - 1, y + h - 1);
        }
    } else {
        // Authentic XP Luna / Royale / Zune Task Button
        RectF tileRect(x, y, w, h);

        Color tTop, tBot, tBorder;
        if (item.isFlashing) {
            tTop = Color(255, 255, 190, 60);
            tBot = Color(255, 230, 110, 0);
            tBorder = Color(255, 180, 80, 0);
        } else if (isActive) {
            // Pressed / Sunken Active Button (Darker blue with soft inner glow)
            tTop = Color(255, 20, 60, 160);
            tBot = Color(255, 30, 95, 210);
            tBorder = Color(255, 10, 40, 120);
        } else if (isHovered) {
            // Hovered Light Button
            tTop = Color(255, 80, 150, 255);
            tBot = Color(255, 30, 90, 210);
            tBorder = Color(255, 25, 75, 180);
        } else {
            // Normal Inactive Button
            tTop = Color(255, 55, 125, 240);
            tBot = Color(255, 20, 75, 190);
            tBorder = Color(255, 15, 55, 150);
        }

        LinearGradientBrush tileBrush(tileRect, tTop, tBot, LinearGradientModeVertical);
        ThemeManager::FillRoundedRect(g, tileBrush, x, y, w, h, 2.5f);

        // Inner Top Highlight for 3D convex look
        if (!isActive) {
            Pen hPen(Color(130, 255, 255, 255), 1.0f);
            g.DrawLine(&hPen, x + 2.0f, y + 1.0f, x + w - 2.0f, y + 1.0f);
        }

        Pen borderPen(tBorder, 1.0f);
        ThemeManager::DrawRoundedRect(g, borderPen, x, y, w, h, 2.5f);
    }

    // Draw Window Icon using true 32-bit alpha channel (no black fringes)
    float iconX = x + 4.0f + (isActive && theme == XPTheme::Classic ? 1.0f : 0.0f);
    float iconY = y + (h - 16.0f) / 2.0f + (isActive && theme == XPTheme::Classic ? 1.0f : 0.0f);

    if (item.hIcon) {
        ThemeManager::DrawAlphaIcon(g, item.hIcon, iconX, iconY, 16.0f);
    } else {
        ThemeManager::DrawAppIconFallback(g, iconX, iconY, 16.0f, item.title);
    }

    // Draw Window Title
    FontFamily ff(L"Tahoma");
    Font font(&ff, 11.0f, (isActive ? FontStyleBold : FontStyleRegular), UnitPixel);
    SolidBrush textBrush(theme == XPTheme::Classic ? Color(255, 0, 0, 0) : Color(255, 255, 255, 255));

    StringFormat sf;
    sf.SetLineAlignment(StringAlignmentCenter);
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    sf.SetFormatFlags(StringFormatFlagsNoWrap);

    float textX = iconX + 20.0f;
    float textW = w - 26.0f;
    if (textW > 10.0f) {
        RectF textRect(textX, y, textW, h);
        g.DrawString(item.title.c_str(), -1, &font, textRect, &sf, &textBrush);
    }
}

void TaskbarRenderer::DrawTrayClockArea(Graphics& g, int x, int y, int width, int height, const std::wstring& timeStr, XPTheme theme, const ThemeColors& colors) {
    float fx = (float)x;
    float fy = (float)y;
    float fw = (float)width;
    float fh = (float)height;

    if (theme == XPTheme::Classic) {
        // Classic 3D Sunken Box
        SolidBrush bg(Color(255, 212, 208, 200));
        g.FillRectangle(&bg, fx, fy + 2.0f, fw - 2.0f, fh - 4.0f);

        Pen darkPen(Color(255, 128, 128, 128), 1.0f);
        Pen lightPen(Color(255, 255, 255, 255), 1.0f);

        g.DrawLine(&darkPen, fx, fy + 2.0f, fx + fw - 3.0f, fy + 2.0f);
        g.DrawLine(&darkPen, fx, fy + 2.0f, fx, fy + fh - 3.0f);
        g.DrawLine(&lightPen, fx, fy + fh - 3.0f, fx + fw - 3.0f, fy + fh - 3.0f);
        g.DrawLine(&lightPen, fx + fw - 3.0f, fy + 2.0f, fx + fw - 3.0f, fy + fh - 3.0f);

        // Clock text
        FontFamily ff(L"Tahoma");
        Font font(&ff, 11.0f, FontStyleRegular, UnitPixel);
        SolidBrush textBrush(Color(255, 0, 0, 0));

        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentCenter);

        RectF clockRect(fx, fy, fw, fh);
        g.DrawString(timeStr.c_str(), -1, &font, clockRect, &sf, &textBrush);
        return;
    }

    // Authentic Windows XP Luna System Tray Inset (Darker blue with left curve)
    Color trayTop, trayBot, trayBorder;
    switch (theme) {
        case XPTheme::LunaSilver:
            trayTop = Color(255, 210, 210, 215);
            trayBot = Color(255, 175, 175, 180);
            trayBorder = Color(255, 140, 140, 150);
            break;
        case XPTheme::LunaOlive:
            trayTop = Color(255, 140, 160, 115);
            trayBot = Color(255, 95, 115, 75);
            trayBorder = Color(255, 70, 90, 55);
            break;
        case XPTheme::Royale:
        case XPTheme::RoyaleBlue:
            trayTop = Color(255, 20, 80, 190);
            trayBot = Color(255, 10, 45, 135);
            trayBorder = Color(255, 5, 30, 100);
            break;
        case XPTheme::Zune:
            trayTop = Color(255, 30, 30, 30);
            trayBot = Color(255, 10, 10, 10);
            trayBorder = Color(255, 5, 5, 5);
            break;
        case XPTheme::LunaBlue:
        default:
            trayTop = Color(255, 15, 65, 175);
            trayBot = Color(255, 10, 45, 140);
            trayBorder = Color(255, 8, 35, 115);
            break;
    }

    GraphicsPath trayPath;
    trayPath.StartFigure();
    trayPath.AddArc(fx, fy + 1.0f, 6.0f, fh - 2.0f, 90, 180);
    trayPath.AddLine(fx + 3.0f, fy + 1.0f, fx + fw, fy + 1.0f);
    trayPath.AddLine(fx + fw, fy + fh - 1.0f, fx + 3.0f, fy + fh - 1.0f);
    trayPath.CloseFigure();

    RectF trayRect(fx, fy, fw, fh);
    LinearGradientBrush trayBrush(trayRect, trayTop, trayBot, LinearGradientModeVertical);
    g.FillPath(&trayBrush, &trayPath);

    Pen borderPen(trayBorder, 1.0f);
    g.DrawPath(&borderPen, &trayPath);

    // Left divider dots / line
    Pen dotPen(Color(180, 255, 255, 255), 1.0f);
    g.DrawLine(&dotPen, fx + 5.0f, fy + 6.0f, fx + 5.0f, fy + fh - 6.0f);

    // Live Clock Text
    FontFamily ff(L"Tahoma");
    Font font(&ff, 11.0f, FontStyleRegular, UnitPixel);
    SolidBrush textBrush(Color(255, 255, 255, 255));

    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);

    RectF clockRect(fx + 8.0f, fy, fw - 10.0f, fh);
    g.DrawString(timeStr.c_str(), -1, &font, clockRect, &sf, &textBrush);
}

static Gdiplus::Bitmap* s_pStartBtnNormal = nullptr;
static Gdiplus::Bitmap* s_pStartBtnHover = nullptr;
static Gdiplus::Bitmap* s_pStartBtnPressed = nullptr;

static Gdiplus::Bitmap* LoadPNGResource(int resId, const std::wstring& filename) {
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::wstring dir = exePath;
    size_t pos = dir.find_last_of(L"\\/");
    if (pos != std::wstring::npos) dir = dir.substr(0, pos);

    // 1. Try loading from res folder relative to EXE
    std::wstring filePath = dir + L"\\res\\" + filename;
    if (GetFileAttributesW(filePath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        Gdiplus::Bitmap* pBmp = Gdiplus::Bitmap::FromFile(filePath.c_str());
        if (pBmp && pBmp->GetLastStatus() == Gdiplus::Ok) return pBmp;
        delete pBmp;
    }

    // 2. Try loading from working directory
    std::wstring localPath = L"res\\" + filename;
    if (GetFileAttributesW(localPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        Gdiplus::Bitmap* pBmp = Gdiplus::Bitmap::FromFile(localPath.c_str());
        if (pBmp && pBmp->GetLastStatus() == Gdiplus::Ok) return pBmp;
        delete pBmp;
    }

    // 3. Fallback to embedded resource
    HMODULE hMod = GetModuleHandleW(NULL);
    HRSRC hRes = FindResourceW(hMod, MAKEINTRESOURCEW(resId), RT_RCDATA);
    if (hRes) {
        HGLOBAL hMem = LoadResource(hMod, hRes);
        if (hMem) {
            DWORD size = SizeofResource(hMod, hRes);
            void* pData = LockResource(hMem);
            if (pData && size > 0) {
                HGLOBAL hBuffer = GlobalAlloc(GMEM_MOVEABLE, size);
                if (hBuffer) {
                    void* pBuffer = GlobalLock(hBuffer);
                    memcpy(pBuffer, pData, size);
                    GlobalUnlock(hBuffer);

                    IStream* pStream = nullptr;
                    if (SUCCEEDED(CreateStreamOnHGlobal(hBuffer, TRUE, &pStream))) {
                        Gdiplus::Bitmap* pBmp = Gdiplus::Bitmap::FromStream(pStream);
                        pStream->Release();
                        if (pBmp && pBmp->GetLastStatus() == Gdiplus::Ok) return pBmp;
                        delete pBmp;
                    }
                }
            }
        }
    }
    return nullptr;
}

Gdiplus::Bitmap* TaskbarRenderer::GetStartButtonBitmap(bool isPressed, bool isHovered) {
    if (isPressed) {
        if (!s_pStartBtnPressed) s_pStartBtnPressed = LoadPNGResource(1003, L"start_button_pressed.png");
        if (s_pStartBtnPressed) return s_pStartBtnPressed;
    } else if (isHovered) {
        if (!s_pStartBtnHover) s_pStartBtnHover = LoadPNGResource(1002, L"start_button_hover.png");
        if (s_pStartBtnHover) return s_pStartBtnHover;
    }

    if (!s_pStartBtnNormal) s_pStartBtnNormal = LoadPNGResource(1001, L"start_button_normal.png");
    if (!s_pStartBtnNormal) s_pStartBtnNormal = LoadPNGResource(1001, L"start_button.png");
    return s_pStartBtnNormal;
}

void TaskbarRenderer::DrawStartButton(Graphics& g, int btnW, int height, bool isPressed, bool isHovered, XPTheme theme, const ThemeColors& colors) {
    if (theme == XPTheme::Classic) {
        float bx = 2.0f;
        float by = 3.0f;
        float bw = (float)btnW - 4.0f;
        float bh = (float)height - 6.0f;

        SolidBrush btnBg(Color(255, 212, 208, 200));
        g.FillRectangle(&btnBg, bx, by, bw, bh);

        Pen lightPen(isPressed ? Color(255, 64, 64, 64) : Color(255, 255, 255, 255), 1.0f);
        Pen darkPen(isPressed ? Color(255, 255, 255, 255) : Color(255, 128, 128, 128), 1.0f);
        Pen blackPen(isPressed ? Color(255, 128, 128, 128) : Color(255, 0, 0, 0), 1.0f);

        g.DrawLine(&lightPen, bx, by, bx + bw - 1, by);
        g.DrawLine(&lightPen, bx, by, bx, by + bh - 1);
        g.DrawLine(&darkPen, bx + 1, by + bh - 1, bx + bw - 1, by + bh - 1);
        g.DrawLine(&darkPen, bx + bw - 1, by + 1, bx + bw - 1, by + bh - 1);
        g.DrawLine(&blackPen, bx, by + bh, bx + bw, by + bh);
        g.DrawLine(&blackPen, bx + bw, by, bx + bw, by + bh);

        float flagSize = 16.0f;
        float flagX = bx + 4.0f + (isPressed ? 1.0f : 0.0f);
        float flagY = by + (bh - flagSize) / 2.0f + (isPressed ? 1.0f : 0.0f);
        ThemeManager::DrawWindowsXPFlag(g, flagX, flagY, flagSize);

        FontFamily ff(L"Tahoma");
        Font font(&ff, 11, FontStyleBold, UnitPixel);
        SolidBrush textBrush(Color(255, 0, 0, 0));
        float textX = flagX + flagSize + 4.0f;
        float textY = by + (bh - font.GetHeight(&g)) / 2.0f + (isPressed ? 1.0f : 0.0f);
        g.DrawString(L"Start", -1, &font, PointF(textX, textY), &textBrush);
        return;
    }

    // 1. Draw using authentic reference bitmap image (with clean, pixel-perfect alpha masking)
    Bitmap* pBmp = GetStartButtonBitmap(isPressed, isHovered);
    if (pBmp && pBmp->GetLastStatus() == Ok) {
        InterpolationMode oldIM = g.GetInterpolationMode();
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);

        float bw = (float)btnW;
        float bh = (float)height;

        g.DrawImage(pBmp, 0.0f, 0.0f, bw, bh);

        g.SetInterpolationMode(oldIM);
        return;
    }

    // 2. Procedural vector fallback
    float w = (float)btnW - 3.0f;
    float h = (float)height - 2.0f;
    float r = h * 0.48f;

    GraphicsPath btnPath;
    btnPath.StartFigure();
    btnPath.AddLine(0.0f, 1.0f, w - r, 1.0f);
    btnPath.AddArc(w - r * 2.0f, 1.0f, r * 2.0f, h, 270, 90);
    btnPath.AddArc(w - r * 2.0f, 1.0f, r * 2.0f, h, 0, 90);
    btnPath.AddLine(w - r, h + 1.0f, 0.0f, h + 1.0f);
    btnPath.CloseFigure();

    Color topCol, botCol;
    if (isPressed) {
        topCol = colors.startBtnPressedTop;
        botCol = colors.startBtnPressedBottom;
    } else if (isHovered) {
        topCol = colors.startBtnHoverTop;
        botCol = colors.startBtnHoverBottom;
    } else {
        topCol = colors.startBtnTop;
        botCol = colors.startBtnBottom;
    }

    LinearGradientBrush bgBrush(PointF(0, 0.0f), PointF(0, (float)height), topCol, botCol);
    g.FillPath(&bgBrush, &btnPath);

    if (!isPressed) {
        GraphicsPath glossPath;
        float gw = w - r * 0.4f;
        float gh = h * 0.45f;
        glossPath.StartFigure();
        glossPath.AddLine(0.0f, 3.5f, gw - 8.0f, 3.5f);
        glossPath.AddBezier(gw - 8.0f, 3.5f, gw, gh * 0.35f, gw - 4.0f, gh, 0.0f, gh);
        glossPath.CloseFigure();

        LinearGradientBrush glossBrush(PointF(0, 3.5f), PointF(0, gh), 
            isHovered ? Color(130, 255, 255, 255) : Color(90, 255, 255, 255), 
            Color(0, 255, 255, 255));
        g.FillPath(&glossBrush, &glossPath);
    }

    Pen outerPen(colors.startBtnBorder, 1.0f);
    g.DrawPath(&outerPen, &btnPath);

    float flagSize = (float)height * 0.64f;
    if (flagSize > 25.0f) flagSize = 25.0f;
    float flagX = 7.0f;
    float flagY = ((float)height - flagSize) / 2.0f + (isPressed ? 1.0f : 0.0f);
    ThemeManager::DrawWindowsXPFlag(g, flagX, flagY, flagSize);

    FontFamily ff(L"Franklin Gothic Medium");
    FontFamily ffFallback(L"Arial");
    FontFamily* pFf = (ff.GetLastStatus() == Ok) ? &ff : &ffFallback;

    float fSize = (float)height * 0.48f;
    if (fSize > 19.0f) fSize = 19.0f;
    if (fSize < 13.0f) fSize = 13.0f;

    Font font(pFf, fSize, (FontStyle)(FontStyleBold | FontStyleItalic), UnitPixel);

    float textX = flagX + flagSize + 4.0f;
    float textY = ((float)height - font.GetHeight(&g)) / 2.0f + (isPressed ? 1.0f : 0.0f);

    SolidBrush shadowBrush(colors.startBtnTextShadow);
    g.DrawString(L"start", -1, &font, PointF(textX + 1.0f, textY + 1.0f), &shadowBrush);

    SolidBrush textBrush(colors.startBtnText);
    g.DrawString(L"start", -1, &font, PointF(textX, textY), &textBrush);
}

