#include "lang_manager.h"

LangManager::LangManager() {
    LoadFromRegistry();
}

void LangManager::LoadFromRegistry() {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\XPRetroTools\\XPStartMenu", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        wchar_t buf[16] = { 0 };
        DWORD dwSize = sizeof(buf);
        if (RegQueryValueExW(hKey, L"Language", NULL, NULL, (LPBYTE)buf, &dwSize) == ERROR_SUCCESS) {
            if (wcscmp(buf, L"en") == 0) {
                m_currentLang = AppLanguage::English;
                RegCloseKey(hKey);
                return;
            } else if (wcscmp(buf, L"pl") == 0) {
                m_currentLang = AppLanguage::Polish;
                RegCloseKey(hKey);
                return;
            }
        }
        RegCloseKey(hKey);
    }

    // Auto-detect Windows UI language
    LANGID langId = GetUserDefaultUILanguage();
    if (PRIMARYLANGID(langId) == LANG_POLISH) {
        m_currentLang = AppLanguage::Polish;
    } else {
        m_currentLang = AppLanguage::English;
    }
}

void LangManager::SaveToRegistry() {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\XPRetroTools\\XPStartMenu", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        const wchar_t* val = (m_currentLang == AppLanguage::English) ? L"en" : L"pl";
        RegSetValueExW(hKey, L"Language", 0, REG_SZ, (const BYTE*)val, (DWORD)((wcslen(val) + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
    }
}

void LangManager::SetLanguage(AppLanguage lang) {
    m_currentLang = lang;
    SaveToRegistry();
}

const wchar_t* LangManager::GetString(StringId id) const {
    bool isPl = (m_currentLang == AppLanguage::Polish);

    switch (id) {
        // Start Menu Left & Bottom
        case StringId::AllPrograms:         return isPl ? L"Wszystkie programy" : L"All Programs";
        case StringId::SearchResults:       return isPl ? L"Wyniki:" : L"Results:";
        case StringId::LogOff:              return isPl ? L"Wyloguj" : L"Log Off";
        case StringId::LogOffConfirmPrompt: return isPl ? L"Czy na pewno chcesz się wylogować?" : L"Are you sure you want to log off?";
        case StringId::LogOffConfirmTitle:  return isPl ? L"Wyloguj ze stanowiska" : L"Log Off Windows";
        case StringId::TurnOffComputer:     return isPl ? L"Wyłącz komputer" : L"Turn Off Computer";

        // Right Pane
        case StringId::MyDocuments:         return isPl ? L"Moje dokumenty" : L"My Documents";
        case StringId::RecentDocuments:     return isPl ? L"Moje bieżące dokumenty" : L"My Recent Documents";
        case StringId::MyPictures:          return isPl ? L"Moje obrazy" : L"My Pictures";
        case StringId::MyMusic:             return isPl ? L"Moja muzyka" : L"My Music";
        case StringId::MyComputer:          return isPl ? L"Mój komputer" : L"My Computer";
        case StringId::ControlPanel:        return isPl ? L"Panel sterowania" : L"Control Panel";
        case StringId::DefaultPrograms:     return isPl ? L"Programy domyślne" : L"Default Programs";
        case StringId::Printers:            return isPl ? L"Drukarki i faksy" : L"Printers and Faxes";
        case StringId::HelpAndSupport:      return isPl ? L"Pomoc i obsługa techniczna" : L"Help and Support";
        case StringId::Search:              return isPl ? L"Wyszukaj" : L"Search";
        case StringId::Run:                 return isPl ? L"Uruchom..." : L"Run...";

        // Shutdown Dialog
        case StringId::ShutdownTitle:       return isPl ? L"Wyłącz komputer" : L"Turn off computer";
        case StringId::StandBy:             return isPl ? L"Stan wstrzymania" : L"Stand By";
        case StringId::TurnOff:             return isPl ? L"Wyłącz" : L"Turn Off";
        case StringId::Restart:             return isPl ? L"Uruchom ponownie" : L"Restart";
        case StringId::Cancel:              return isPl ? L"Anuluj" : L"Cancel";

        // Window Context Menu
        case StringId::Restore:             return isPl ? L"Przywróć" : L"Restore";
        case StringId::Minimize:            return isPl ? L"Minimalizuj" : L"Minimize";
        case StringId::Maximize:            return isPl ? L"Maksymalizuj" : L"Maximize";
        case StringId::Close:               return isPl ? L"Zamknij (Alt+F4)" : L"Close (Alt+F4)";

        // Tray & Global Context Menu
        case StringId::ToggleStartMenu:     return isPl ? L"Menu Start (Pokaż / Ukryj)" : L"Start Menu (Show / Hide)";
        case StringId::ThemesMenu:          return isPl ? L"Motyw graficzny" : L"Visual Theme";
        case StringId::LanguageMenu:        return isPl ? L"Język (Language)" : L"Language (Język)";
        case StringId::XPTaskbarOption:     return isPl ? L"Pasek zadań Windows XP" : L"Windows XP Taskbar";
        case StringId::AutostartOption:     return isPl ? L"Uruchamiaj ze startem systemu" : L"Start with Windows";
        case StringId::ExitOption:          return isPl ? L"🔴 Zakończ program" : L"🔴 Exit Application";
    }

    return L"";
}
