# XP Start Menu & Taskbar for Windows 10/11

A lightweight, authentic recreation of the iconic **Windows XP Luna Start Menu and Taskbar** for modern Windows 10 and Windows 11 systems, written in modern **C++20** with native Win32 and GDI+ APIs.

> 🤖 **Note**: This application was designed and developed with the assistance of **Google Gemini 3.7 Flash**.

---

## ✨ Features

- **Authentic Windows XP Design**:
  - Two-column Start Menu with authentic Luna Blue, Olive, Silver, Royale, and Classic themes.
  - Authentic Green Start button with per-pixel 32-bit ARGB alpha transparency and state rendering (*Normal, Hover, Pressed*).
  - Smooth horizontal gradient blend on the taskbar seamlessly transitioning into modern Windows 11/10 system themes.
- **🌐 Full Multi-Language Support (Polski / English)**:
  - Complete, fluent translations for both **Polish** (*Polski*) and **English**.
  - Automatically detects your Windows display language on first run.
  - Switch languages anytime on the fly with instant UI update via the context menu (*Język / Language*).
- **Modern Taskbar Integration**:
  - **Quick Launch / Pinned Apps**: Automatically scans and displays your pinned Windows 11/10 apps (*Photoshop, VS Code, Chrome, etc.*) with high-fidelity icons.
  - **Running Window Tiles**: Displays active and minimized windows with live switching, minimizing, restoring, and context menu support.
  - **Full System Tray Visibility**: Leaves your native Windows clock, audio, network, and notification area 100% uncovered and interactive.
- **Start Menu Functionality**:
  - **All Programs Submenus**: Cascading folder structure with classic yellow XP folder icons and transparent application icons.
  - **Live Search**: Instant application and system tools search with keyboard navigation (`Enter` to launch).
  - **Places & Quick Links**: My Documents / Moje dokumenty, Pictures / Obrazy, Music / Muzyka, My Computer / Mój komputer, Control Panel / Panel sterowania, Search, Help, and Run.
  - **XP Turn Off Computer Dialog**: Authentic shutdown modal dialog (*Standby / Stan wstrzymania, Turn Off / Wyłącz, Restart / Uruchom ponownie*).
- **Zero Invasiveness**:
  - Does **not** replace or kill system binaries (`explorer.exe` remains running untouched in the background).
  - Clean exit anytime using the tray menu or the global emergency hotkey: `Ctrl + Alt + Q`.

---

## 🚀 Getting Started

### Prerequisites
- **Operating System**: Windows 10 (64-bit) or Windows 11 (64-bit).
- **Build Tools** (if compiling from source): Visual Studio 2022 / 2026 with *Desktop development with C++* (MSVC v143+).

### Running Prebuilt Executable
Simply launch `XPStartMenu.exe`. The XP Taskbar and Start Menu will appear above your taskbar.
- Press the **Start** button or press the **Windows key** (when focused) to open the menu.
- Right-click anywhere on the taskbar or Start button to change visual themes or switch language between **Polski** and **English**.
- Press `Ctrl + Alt + Q` to close the application at any time.

---

## 🛠️ Building from Source

To build the project using PowerShell and the included build script:

```powershell
powershell.exe -ExecutionPolicy Bypass -File .\build.ps1
```

The compiled binary will be placed at `XPStartMenu.exe`.

---

## ⚖️ License & Intellectual Property

### License
This project is licensed under the [MIT License](LICENSE) — free to use, study, modify, and distribute for personal and educational purposes.

### Disclaimer & Trademarks Notice
- **Windows**, **Windows XP**, the Windows logo, and related graphical assets and design elements are trademarks or registered trademarks of **Microsoft Corporation** in the United States and/or other countries.
- This project is an independent, non-commercial, open-source nostalgic recreation created for educational and aesthetic personalization purposes.
- This project is **not affiliated with, endorsed by, sponsored by, or associated with Microsoft Corporation in any way**.
