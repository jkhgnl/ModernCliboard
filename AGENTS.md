# Repository Guidelines

## Project Structure & Module Organization
- `src/` contains the C++ core (clipboard capture, history storage/filtering, settings, tray, hotkey).
- `qml/` contains the Qt Quick UI, with reusable pieces under `qml/components/`.
- `assets/icons/` stores SVG icons used by the UI.
- `translations/` holds `.ts` files; compiled `.qm` files are produced at build time.
- `build/` is the default out-of-tree build directory (not committed).

## Build, Test, and Development Commands
Windows build (Qt 6 required):
```powershell
cmake -S . -B build
cmake --build build
build\appCliboard.exe
```
- The first command configures the project and generates build files in `build/`.
- The second compiles the app.
- The final line runs the executable from the build output directory.

## Coding Style & Naming Conventions
- Indentation is 4 spaces in both C++ and QML; keep braces on the same line.
- C++ types use `PascalCase` (e.g., `SettingsManager`), methods use `camelCase`.
- Private members use the `m_` prefix (e.g., `m_historyLimit`).
- QML `id` values use `camelCase`; components are `PascalCase` (e.g., `SettingsWindow`).
- Keep UI text translatable via `qsTr(...)`.

## Testing Guidelines
- There is no automated test suite in this repository yet.
- If you add tests, document the framework and include a simple run command in this file.
- Prefer naming tests after the feature they cover (e.g., `HistoryStore` behavior).

## Commit & Pull Request Guidelines
- The Git history currently contains only an “Initial commit,” so no established convention exists.
- Use short, imperative commit messages (e.g., “Add tray toggle”).
- PRs should include: a concise description, steps to test, and screenshots for UI changes.

## Security & Configuration Notes
- Enabling auto-start writes to `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`.
- Hotkeys are disabled by default and require a valid sequence (e.g., `Ctrl+Shift+V`).
