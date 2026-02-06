# Repository Guidelines

## Project Structure & Module Organization
- `CMakeLists.txt` defines the Qt 6.8 CMake build and QML module registration.
- `main.cpp` contains the application entry point and loads the QML module.
- `Main.qml` is the root QML UI file for the `Cliboard` module.
- `build/` is a generated build directory; do not edit or commit artifacts here.
- `.qtcreator/` stores Qt Creator project metadata.

## Build, Test, and Development Commands
From the repo root:
- Configure: `cmake -S . -B build`
  - Generates build files in `build/`.
- Build: `cmake --build build`
  - Compiles the `appCliboard` executable.
- Run (Windows): `build\appCliboard.exe`
  - Launches the Qt Quick application.

If you are using Qt Creator, open the folder and build/run via the IDE using the same CMake configuration.

## Coding Style & Naming Conventions
- C++ uses 4-space indentation; keep brace style consistent with `main.cpp`.
- QML uses 4-space indentation; use `PascalCase` for QML types (e.g., `Window`) and `lowerCamelCase` for properties and IDs.
- Prefer descriptive filenames and keep the QML module name in `CMakeLists.txt` in sync with QML imports (`Cliboard`).
- No formatter is configured yet; avoid large formatting-only diffs.

## Testing Guidelines
- No automated tests are present. If you add tests, document the framework and the run command here, and keep test files colocated with the feature or in a `tests/` directory.

## Commit & Pull Request Guidelines
- This repository does not currently include Git history. Use concise, imperative commit messages (e.g., `Add settings view`).
- For PRs, include a short description, the motivation, and screenshots or GIFs for UI changes.

## Security & Configuration Tips
- Keep build outputs out of version control.
- If you introduce secrets (API keys, tokens), store them outside the repo and document the configuration steps.
