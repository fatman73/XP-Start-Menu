#pragma once
#include <windows.h>
#include <string>

enum class AppLanguage {
    Polish,
    English
};

enum class StringId {
    // Start Menu Left & Bottom
    AllPrograms,
    SearchResults,
    LogOff,
    LogOffConfirmPrompt,
    LogOffConfirmTitle,
    TurnOffComputer,

    // Start Menu Right Pane
    MyDocuments,
    RecentDocuments,
    MyPictures,
    MyMusic,
    MyComputer,
    ControlPanel,
    DefaultPrograms,
    Printers,
    HelpAndSupport,
    Search,
    Run,

    // Shutdown Dialog
    ShutdownTitle,
    StandBy,
    TurnOff,
    Restart,
    Cancel,

    // Window Context Menu
    Restore,
    Minimize,
    Maximize,
    Close,

    // Tray & Global Context Menu
    ToggleStartMenu,
    ThemesMenu,
    LanguageMenu,
    XPTaskbarOption,
    AutostartOption,
    ExitOption
};

class LangManager {
public:
    static LangManager& Get() {
        static LangManager instance;
        return instance;
    }

    AppLanguage GetCurrentLanguage() const { return m_currentLang; }
    void SetLanguage(AppLanguage lang);
    const wchar_t* GetString(StringId id) const;

private:
    LangManager();
    void LoadFromRegistry();
    void SaveToRegistry();

    AppLanguage m_currentLang = AppLanguage::Polish;
};
