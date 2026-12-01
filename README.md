# Askal Client

A version-aware Minecraft Bedrock companion/client framework, starting with a C++20 core and a catalog modeled on the supplied seven-column reference UI.

## Current milestone: core + desktop UI preview

- 122 reference modules registered across Combat, Visual, Movement, Player, World, Misc, and Gui.
- Stable module IDs, toggle state, keybind storage, and enable/disable lifecycle hooks.
- JSON configuration persistence (`askal-config.json`).
- Bedrock `major.minor` / `major.minor.patch` version parsing, including preview suffixes.
- Baseline release line: `26.63` (stable release notes checked 1 December 2026).
- Native Win32 seven-panel ClickGUI preview: draggable category panels, module toggles, expandable keybind rows, and translucent dark styling.
- CMake build, focused core tests, and Windows/Linux GitHub Actions CI.

The GUI currently edits the local module catalog and its configuration; it does not yet control Minecraft gameplay. Catalog presence does not mean a game-facing feature is implemented. GUI entries are marked `planned-ui`. Bedrock runtime access will be added only through supported integration surfaces. This project does not include anti-cheat evasion, arbitrary process injection, or server packet manipulation.

## Build

```powershell
cmake -S . -B build -DASKAL_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Windows, the build also produces `askal_gui.exe`, the desktop ClickGUI preview. On non-Windows systems, the core CLI and tests build without the Win32 target.

## CLI

```text
askal --list
askal --version 26.63
askal --enable gui.clickgui --config askal-config.json
askal --bind gui.clickgui 45
```

A keybind value of `0` means unbound. The Win32 UI can be closed with Escape. Its module toggles currently persist catalog state only; they are not injected into Minecraft.
