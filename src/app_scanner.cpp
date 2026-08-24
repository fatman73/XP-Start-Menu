#include "app_scanner.h"
#include <shlobj.h>
#include <shlwapi.h>
#include <propkey.h>
#include <propvarutil.h>
#include <wrl/client.h>
#include <algorithm>
#include <cwctype>
#include <filesystem>
#include <lmcons.h>

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "propsys.lib")

using Microsoft::WRL::ComPtr;
namespace fs = std::filesystem;

AppScanner::AppScanner() {
    // Initial placeholder
}

AppScanner::~AppScanner() {
    if (m_userAvatarBmp) {
        DeleteObject(m_userAvatarBmp);
        m_userAvatarBmp = nullptr;
    }
}

static std::wstring ToLower(std::wstring str) {
    std::transform(str.begin(), str.end(), str.begin(), [](wchar_t c) { return std::towlower(c); });
    return str;
}

std::wstring AppScanner::GetUserDisplayName() {
    wchar_t username[UNLEN + 1];
    DWORD len = UNLEN + 1;
    if (GetUserNameW(username, &len)) {
        return std::wstring(username);
    }
    return L"Użytkownik";
}

HBITMAP AppScanner::GetUserAvatarBitmap() {
    if (m_userAvatarBmp) return m_userAvatarBmp;

    // Check account pictures folder in Windows 10/11
    wchar_t appData[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, appData))) {
        std::wstring accPicDir = std::wstring(appData) + L"\\Microsoft\\Windows\\AccountPictures";
        if (fs::exists(accPicDir)) {
            for (const auto& entry : fs::directory_iterator(accPicDir)) {
                if (entry.is_regular_file()) {
                    std::wstring ext = entry.path().extension().wstring();
                    if (ext == L".png" || ext == L".jpg" || ext == L".jpeg" || ext == L".bmp") {
                        Gdiplus::Bitmap gdiBmp(entry.path().c_str());
                        if (gdiBmp.GetLastStatus() == Gdiplus::Ok) {
                            Gdiplus::Color bg(255, 255, 255);
                            gdiBmp.GetHBITMAP(bg, &m_userAvatarBmp);
                            if (m_userAvatarBmp) return m_userAvatarBmp;
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

HICON AppScanner::ExtractAppIcon(const std::wstring& path, bool isUWP, int size) {
    if (path.empty()) return nullptr;

    // If UWP / AppsFolder item
    if (isUWP || path.find(L"shell:AppsFolder") != std::wstring::npos) {
        ComPtr<IShellItem> pItem;
        if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), NULL, IID_PPV_ARGS(&pItem)))) {
            ComPtr<IShellItemImageFactory> pImgFactory;
            if (SUCCEEDED(pItem.As(&pImgFactory))) {
                SIZE sz = { size, size };
                HBITMAP hBmp = nullptr;
                if (SUCCEEDED(pImgFactory->GetImage(sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hBmp)) && hBmp) {
                    HBITMAP hMask = CreateBitmap(sz.cx, sz.cy, 1, 1, NULL);
                    ICONINFO ii = { 0 };
                    ii.fIcon = TRUE;
                    ii.hbmColor = hBmp;
                    ii.hbmMask = hMask;
                    HICON hIcon = CreateIconIndirect(&ii);
                    DeleteObject(hMask);
                    DeleteObject(hBmp);
                    if (hIcon) return hIcon;
                }
            }
        }
    }

    // Standard Win32 file / shortcut
    SHFILEINFOW sfi = { 0 };
    UINT flags = SHGFI_ICON | (size > 16 ? SHGFI_LARGEICON : SHGFI_SMALLICON);
    if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), flags) && sfi.hIcon) {
        return sfi.hIcon;
    }

    // Fallback: ExtractIconExW
    HICON hLarge = nullptr;
    if (ExtractIconExW(path.c_str(), 0, &hLarge, NULL, 1) > 0 && hLarge) {
        return hLarge;
    }

    return nullptr;
}

void AppScanner::ScanDirectoryRecursive(const std::wstring& dirPath, const std::wstring& category, std::vector<AppItem>& outList) {
    if (!fs::exists(dirPath)) return;

    try {
        for (const auto& entry : fs::directory_iterator(dirPath)) {
            try {
                if (entry.is_directory()) {
                    std::wstring subName = entry.path().filename().wstring();
                    // Skip hidden/unwanted
                    if (subName.empty() || subName[0] == L'.') continue;
                    
                    std::wstring newCategory = category.empty() ? subName : (category + L"\\" + subName);
                    ScanDirectoryRecursive(entry.path().wstring(), newCategory, outList);
                } else if (entry.is_regular_file()) {
                    std::wstring ext = ToLower(entry.path().extension().wstring());
                    if (ext == L".lnk" || ext == L".url") {
                        std::wstring itemName = entry.path().stem().wstring();
                        
                        // Check duplicate
                        bool duplicate = false;
                        for (const auto& existing : outList) {
                            if (existing.name == itemName && existing.folderCategory == category) {
                                duplicate = true;
                                break;
                            }
                        }
                        if (duplicate) continue;

                        AppItem item;
                        item.name = itemName;
                        item.path = entry.path().wstring();
                        item.folderCategory = category;
                        item.isUWP = false;
                        item.isFolder = false;
                        item.hIcon = ExtractAppIcon(item.path, false, 32);

                        outList.push_back(item);
                    }
                }
            } catch (...) {}
        }
    } catch (...) {}
}

void AppScanner::ScanModernUWPApps() {
    ComPtr<IShellItem> pAppsFolder;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT, NULL, IID_PPV_ARGS(&pAppsFolder)))) {
        return;
    }

    ComPtr<IEnumShellItems> pEnum;
    if (FAILED(pAppsFolder->BindToHandler(NULL, BHID_EnumItems, IID_PPV_ARGS(&pEnum)))) {
        return;
    }

    ComPtr<IShellItem> pItem;
    ULONG fetched = 0;
    while (pEnum->Next(1, &pItem, &fetched) == S_OK && fetched == 1) {
        PWSTR pszName = nullptr;
        PWSTR pszParsingName = nullptr;

        if (SUCCEEDED(pItem->GetDisplayName(SIGDN_NORMALDISPLAY, &pszName))) {
            std::wstring displayName = pszName ? pszName : L"";
            CoTaskMemFree(pszName);

            if (SUCCEEDED(pItem->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &pszParsingName))) {
                std::wstring parsingName = pszParsingName ? pszParsingName : L"";
                CoTaskMemFree(pszParsingName);

                if (!displayName.empty() && !parsingName.empty()) {
                    // Filter out unneeded background host components
                    std::wstring lowerName = ToLower(displayName);
                    if (lowerName.find(L"host") == std::wstring::npos && 
                        lowerName.find(L"experience") == std::wstring::npos &&
                        lowerName.find(L"broker") == std::wstring::npos) {
                        
                        AppItem app;
                        app.name = displayName;
                        app.path = parsingName;
                        app.folderCategory = L"Aplikacje Windows (UWP)";
                        app.isUWP = true;
                        app.isFolder = false;
                        app.hIcon = ExtractAppIcon(parsingName, true, 32);

                        // Avoid exact duplicates
                        bool duplicate = false;
                        for (const auto& ex : m_flatApps) {
                            if (ex.name == app.name) {
                                duplicate = true;
                                break;
                            }
                        }
                        if (!duplicate) {
                            m_flatApps.push_back(app);
                        }
                    }
                }
            }
        }
    }
}

void AppScanner::DetectDefaultInternetAndEmail() {
    // 1. Internet Browser
    m_internetApp.name = L"Internet";
    m_internetApp.description = L"Przeglądarka internetowa";
    m_internetApp.isUWP = false;
    m_internetApp.path = L"";

    // Query registry for default HTTP handler
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\Shell\\Associations\\UrlAssociations\\http\\UserChoice", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        wchar_t progId[256] = { 0 };
        DWORD size = sizeof(progId);
        if (RegQueryValueExW(hKey, L"ProgId", NULL, NULL, (LPBYTE)progId, &size) == ERROR_SUCCESS) {
            std::wstring commandKey = std::wstring(progId) + L"\\shell\\open\\command";
            HKEY hCmdKey;
            if (RegOpenKeyExW(HKEY_CLASSES_ROOT, commandKey.c_str(), 0, KEY_READ, &hCmdKey) == ERROR_SUCCESS) {
                wchar_t cmdPath[MAX_PATH * 2] = { 0 };
                DWORD cmdSize = sizeof(cmdPath);
                if (RegQueryValueExW(hCmdKey, NULL, NULL, NULL, (LPBYTE)cmdPath, &cmdSize) == ERROR_SUCCESS) {
                    std::wstring raw = cmdPath;
                    size_t firstQuote = raw.find(L"\"");
                    if (firstQuote != std::wstring::npos) {
                        size_t secondQuote = raw.find(L"\"", firstQuote + 1);
                        if (secondQuote != std::wstring::npos) {
                            m_internetApp.path = raw.substr(firstQuote + 1, secondQuote - firstQuote - 1);
                        }
                    } else {
                        size_t space = raw.find(L" ");
                        m_internetApp.path = (space != std::wstring::npos) ? raw.substr(0, space) : raw;
                    }
                }
                RegCloseKey(hCmdKey);
            }
        }
        RegCloseKey(hKey);
    }

    if (m_internetApp.path.empty() || !fs::exists(m_internetApp.path)) {
        // Fallbacks: Microsoft Edge or Chrome
        wchar_t progFiles[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_PROGRAM_FILESX86, NULL, 0, progFiles))) {
            std::wstring edge = std::wstring(progFiles) + L"\\Microsoft\\Edge\\Application\\msedge.exe";
            if (fs::exists(edge)) {
                m_internetApp.path = edge;
            }
        }
    }
    if (!m_internetApp.path.empty()) {
        m_internetApp.hIcon = ExtractAppIcon(m_internetApp.path, false, 32);
    }

    // 2. Email App
    m_emailApp.name = L"E-mail";
    m_emailApp.description = L"Poczta elektroniczna";
    m_emailApp.isUWP = false;
    m_emailApp.path = L"mailto:";
    // Extract default mail client icon or mailto protocol
    m_emailApp.hIcon = ExtractAppIcon(L"shell32.dll,-157", false, 32);
    if (!m_emailApp.hIcon) {
        m_emailApp.hIcon = ExtractAppIcon(L"imageres.dll,-3011", false, 32);
    }
}

void AppScanner::ScanAllApps() {
    m_flatApps.clear();
    m_frequentApps.clear();
    m_allProgramsTree.clear();

    // 1. Scan User Start Menu
    wchar_t userStartMenu[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_PROGRAMS, NULL, 0, userStartMenu))) {
        ScanDirectoryRecursive(userStartMenu, L"", m_flatApps);
    }

    // 2. Scan Common / All Users Start Menu
    wchar_t commonStartMenu[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_COMMON_PROGRAMS, NULL, 0, commonStartMenu))) {
        ScanDirectoryRecursive(commonStartMenu, L"", m_flatApps);
    }

    // 3. Scan Modern UWP apps & Windows 10/11 system apps
    ScanModernUWPApps();

    // 4. Detect Internet & Email defaults
    DetectDefaultInternetAndEmail();

    // 5. Build curated Frequent Apps list for the left pane
    // Add essential & popular modern/system apps: Ustawienia, Kalkulator, Notatnik, Terminal/Wiersz poleceń, Eksplorator, Paint, Zdjęcia
    std::vector<std::pair<std::wstring, std::wstring>> essentials = {
        { L"Ustawienia", L"ms-settings:" },
        { L"Kalkulator", L"calc.exe" },
        { L"Notatnik", L"notepad.exe" },
        { L"Terminal", L"wt.exe" },
        { L"Paint", L"mspaint.exe" },
        { L"Narzędzie Wycinanie", L"snippingtool.exe" },
        { L"Eksplorator plików", L"explorer.exe" },
        { L"Microsoft Store", L"ms-windows-store:" }
    };

    for (const auto& ess : essentials) {
        // Look in flat apps first
        bool found = false;
        for (const auto& app : m_flatApps) {
            if (ToLower(app.name).find(ToLower(ess.first)) != std::wstring::npos) {
                m_frequentApps.push_back(app);
                found = true;
                break;
            }
        }
        if (!found) {
            AppItem item;
            item.name = ess.first;
            item.path = ess.second;
            item.isUWP = (ess.second.find(L":") != std::wstring::npos && ess.second.find(L".exe") == std::wstring::npos);
            item.hIcon = ExtractAppIcon(ess.second, item.isUWP, 32);
            m_frequentApps.push_back(item);
        }
    }

    // Add up to 4 top standard apps from flat list if space permits
    for (const auto& app : m_flatApps) {
        if (m_frequentApps.size() >= 8) break;
        bool already = false;
        for (const auto& f : m_frequentApps) {
            if (f.name == app.name) {
                already = true;
                break;
            }
        }
        if (!already && !app.isFolder) {
            m_frequentApps.push_back(app);
        }
    }

    // 6. Build hierarchy for "All Programs"
    BuildHierarchy();
}

void AppScanner::BuildHierarchy() {
    m_allProgramsTree.clear();

    // Map categories to folder items
    std::vector<AppItem> rootItems;

    for (const auto& app : m_flatApps) {
        if (app.folderCategory.empty()) {
            rootItems.push_back(app);
        } else {
            // Find or create folder in tree
            std::wstring cat = app.folderCategory;
            // Support single or top level folder
            size_t slash = cat.find(L"\\");
            std::wstring topFolder = (slash != std::wstring::npos) ? cat.substr(0, slash) : cat;

            auto it = std::find_if(rootItems.begin(), rootItems.end(), [&](const AppItem& i) {
                return i.isFolder && i.name == topFolder;
            });

            if (it == rootItems.end()) {
                AppItem folder;
                folder.name = topFolder;
                folder.isFolder = true;
                folder.hIcon = ExtractAppIcon(L"shell32.dll,-4", false, 16);
                folder.children.push_back(app);
                rootItems.push_back(folder);
            } else {
                it->children.push_back(app);
            }
        }
    }

    // Sort folders first, then files
    std::sort(rootItems.begin(), rootItems.end(), [](const AppItem& a, const AppItem& b) {
        if (a.isFolder != b.isFolder) return a.isFolder > b.isFolder;
        return a.name < b.name;
    });

    for (auto& folder : rootItems) {
        if (folder.isFolder) {
            std::sort(folder.children.begin(), folder.children.end(), [](const AppItem& a, const AppItem& b) {
                if (a.isFolder != b.isFolder) return a.isFolder > b.isFolder;
                return a.name < b.name;
            });
        }
    }

    m_allProgramsTree = rootItems;
}

std::vector<AppItem> AppScanner::SearchApps(const std::wstring& query) const {
    std::vector<AppItem> results;
    if (query.empty()) return results;

    std::wstring lq = ToLower(query);
    for (const auto& app : m_flatApps) {
        if (ToLower(app.name).find(lq) != std::wstring::npos) {
            results.push_back(app);
            if (results.size() >= 15) break;
        }
    }
    return results;
}

bool AppScanner::LaunchPath(const std::wstring& target, const std::wstring& args) {
    if (target.empty()) return false;

    HINSTANCE hInst = ShellExecuteW(
        NULL,
        L"open",
        target.c_str(),
        args.empty() ? NULL : args.c_str(),
        NULL,
        SW_SHOWNORMAL
    );

    return (reinterpret_cast<INT_PTR>(hInst) > 32);
}

bool AppScanner::LaunchApp(const AppItem& item) {
    if (item.isFolder) return false;

    if (item.isUWP || item.path.find(L"shell:AppsFolder") != std::wstring::npos) {
        // Launch UWP or AppsFolder shortcut
        std::wstring target = item.path;
        if (target.find(L"shell:AppsFolder") == std::wstring::npos && target.find(L":") == std::wstring::npos) {
            target = L"shell:AppsFolder\\" + target;
        }
        return LaunchPath(L"explorer.exe", target);
    }

    return LaunchPath(item.path, item.arguments);
}
