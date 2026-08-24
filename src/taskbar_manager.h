#pragma once
#include <windows.h>
#include "theme_manager.h"

class TaskbarManager {
public:
    static TaskbarManager& Get() {
        static TaskbarManager instance;
        return instance;
    }

    void Initialize() {}
    void Cleanup() {}
    void ApplyThemeColor(XPTheme theme) {}

private:
    TaskbarManager() {}
    ~TaskbarManager() {}
};
