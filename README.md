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

## Pack import (Windows)

The desktop companion hands a `.mcpack` file to Windows' registered Minecraft file association. This uses Minecraft's normal import flow; it does not inject a DLL or patch the game process.

```powershell
askal --install-pack .\Askal-Client-ClickGUI.mcpack
```

Minecraft opens and completes the pack import. If Windows has no `.mcpack` association, repair Minecraft for Windows and import the pack by opening it from File Explorer.

## Utility module roadmap

The catalog includes HUD-style utilities: FPS, ping, coordinates, potion effects, scoreboard, keystrokes, CPS, durability, chat timestamps, and session info. They remain catalog entries until a corresponding Bedrock Script API implementation is shipped; toggling a catalog entry alone does not create an in-game feature.

**Offhand status:** Bedrock's supported Script API does not expose a general-purpose equipment-slot API equivalent to Java's offhand slot. Askal marks Offhand as unsupported rather than claiming to support totem/shield swapping. Enable it only if the target Bedrock API later exposes an official, testable slot interface.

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
