# Askal-Client

A Windows Bedrock Edition utility add-on built on the supported Minecraft Script API.

## Target

- Windows target: Bedrock 26.63 hotfix (official Windows/Servers/PlayStation 5 hotfix published November 11, 2026).
- Compatibility floor: Bedrock 26.60 / engine version 1.26.60.
- Stable Script API: `@minecraft/server` 2.11.0, released with Bedrock 26.60.
- UI API: `@minecraft/server-ui` 2.0.0.
- Delivery: importable Behavior Pack (`.mcpack`), not an injected DLL or external process.

The pack manifest uses the 26.60 compatibility floor so it can load on the 26.63 Windows hotfix without depending on preview-only APIs.

## Current modules

- **Coordinates HUD** — displays XYZ coordinates in the action bar.
- **Direction HUD** — displays the player's facing direction.
- **Utility Offhand Swap** — swaps the main-hand item with the offhand only for a torch, map, or clock.

Open the menu by sending `!askal` in chat. The command is consumed by the pack and is not broadcast.

## Compatibility

The pack uses stable Script API modules and declares a minimum engine version. It does not inspect process memory, inject code, patch the game executable, synthesize network traffic, or interfere with anti-cheat systems. Bedrock add-ons cannot register arbitrary desktop keyboard shortcuts through the stable Script API; `!askal` is the supported menu entry point.

## Install

1. Download the repository ZIP.
2. Zip the *contents* of `behavior_pack/` so that `manifest.json` is at the archive root.
3. Rename that archive to `Askal-Client.mcpack`.
4. Open the `.mcpack` file with Minecraft.
5. Activate **Askal Client** under Behavior Packs in a world you own.
6. Enter the world and type `!askal` in chat.

## Development

The behavior pack is plain JavaScript and needs no transpilation. Validate the manifest with PowerShell:

```powershell
Get-Content .\behavior_pack\manifest.json | ConvertFrom-Json | Out-Null
Write-Host "Manifest JSON is valid."
```

## Project boundaries

This repository is for legitimate, opt-in Bedrock add-on utilities. It does not implement combat automation, player tracking/ESP, hitbox or reach changes, executable injection, anti-cheat evasion, or hidden persistence.
