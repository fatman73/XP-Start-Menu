#pragma once
#include <windows.h>
#include <gdiplus.h>
#include <string>
#include <vector>
#include <memory>

struct AppItem {
    std::wstring name;
    std::wstring path;          // Exe path, lnk path, AUMID (for UWP), or URL/protocol
    std::wstring arguments;
    std::wstring description;
    std::wstring folderCategory; // For "All Programs" hierarchy
    HICON hIcon = nullptr;
    bool isUWP = false;
    bool isFolder = false;
    std::vector<AppItem> children; // If folder

    ~AppItem() {
        // hIcon is managed / freed when replaced or during cleanup
    }
};

class AppScanner {
public:
    static AppScanner& Get() {
        static AppScanner instance;
        return instance;
    }

    void ScanAllApps();
    
    // Quick / Frequent apps for the left pane
    const std::vector<AppItem>& GetFrequentApps() const { return m_frequentApps; }
    
    // Pinned Internet & Email
    const AppItem& GetInternetApp() const { return m_internetApp; }
    const AppItem& GetEmailApp() const { return m_emailApp; }
    
    // Complete hierarchy for "All Programs"
    const std::vector<AppItem>& GetAllProgramsTree() const { return m_allProgramsTree; }
    
    // Flat list for search filtering
    std::vector<AppItem> SearchApps(const std::wstring& query) const;

    // Launch app safely
    static bool LaunchApp(const AppItem& item);
    static bool LaunchPath(const std::wstring& target, const std::wstring& args = L"");

    // Helper to get user profile display name and picture
    std::wstring GetUserDisplayName();
    HBITMAP GetUserAvatarBitmap();

    // Helper icon extraction
    static HICON ExtractAppIcon(const std::wstring& path, bool isUWP = false, int size = 32);

private:
    AppScanner();
    ~AppScanner();

    void ScanStartMenuDirectory(int csidl, const std::wstring& baseCategory);
    void ScanDirectoryRecursive(const std::wstring& dirPath, const std::wstring& category, std::vector<AppItem>& outList);
    void ScanModernUWPApps();
    void DetectDefaultInternetAndEmail();
    void BuildHierarchy();

    std::vector<AppItem> m_flatApps;
    std::vector<AppItem> m_frequentApps;
    std::vector<AppItem> m_allProgramsTree;
    AppItem m_internetApp;
    AppItem m_emailApp;
    HBITMAP m_userAvatarBmp = nullptr;
};
