# Askal Client

A version-aware Minecraft Bedrock companion/client framework, starting with a C++20 core and a catalog modeled on the supplied seven-column reference UI.

## Current milestone: core scaffold

- 122 reference modules registered across Combat, Visual, Movement, Player, World, Misc, and Gui.
- Stable module IDs, toggle state, keybind storage, and enable/disable lifecycle hooks.
- JSON configuration persistence (`askal-config.json`).
- Bedrock `major.minor.patch` version parsing, including preview suffixes.
- CMake build and focused core tests.

The current scaffold provides working registry/configuration behavior; game-facing features are not implemented merely because they appear in the catalog. GUI entries are marked `planned-ui` until the actual desktop ClickGUI ships. Bedrock runtime access will be added only through supported integration surfaces. This project does not include anti-cheat evasion, arbitrary process injection, or server packet manipulation.

## Build

```powershell
cmake -S . -B build -DASKAL_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## CLI

```text
askal --list
askal --version 1.21.130
askal --enable gui.clickgui --config askal-config.json
askal --bind gui.clickgui 45
```

A keybind value of `0` means unbound. GUI catalog entries are marked `planned-ui`; they do not claim that an in-game ClickGUI has shipped yet.
