# ModernCliboard

Modern clipboard manager built with Qt 6 (QtQuick + C++). It captures text and images, keeps searchable history, and lives in the system tray.

## Features
- Text + image clipboard history
- Regex search (case-insensitive toggle)
- Image tags and tag-based search
- Tray resident app (close window => hide to tray)
- Optional Windows auto-start
- Optional global hotkey (user-defined, default off)

## Build & Run (Windows)
```powershell
cmake -S . -B build
cmake --build build
build\appCliboard.exe
```

## Usage
- Copy text or images to populate history.
- Use the search bar for regex filtering.
- Add tags to images and search by tag.
- Open Settings to configure history limit, auto-start, regex sensitivity, and hotkey.

## Notes
- Auto-start writes to HKCU\Software\Microsoft\Windows\CurrentVersion\Run when enabled.
- Hotkeys are disabled by default and must be enabled with a valid sequence (e.g., `Ctrl+Shift+V`).
