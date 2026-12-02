# Askal-Client

A Windows Bedrock Edition utility add-on built on the supported Minecraft Script API.

## Target

- Windows target: Bedrock 26.63 hotfix.
- Compatibility floor: Bedrock 26.60 / engine version 1.26.60.
- Stable Script API: \`@minecraft/server\` 2.11.0.
- UI API: \`@minecraft/server-ui\` 2.0.0.
- Delivery: importable Behavior Pack (\`.mcpack\`), not an injected DLL or external process.

The pack manifest uses the 26.60 compatibility floor and avoids preview-only APIs.

## Current modules

- **Coordinates HUD** — displays XYZ coordinates in the action bar.
- **Direction HUD** — displays the player's facing direction.
- **Saved HUD preferences** — coordinates and direction toggles are stored as per-player dynamic properties and restored when the player rejoins. If storage is unavailable, the toggle remains active for the current session and a notice is shown.
- **Utility Offhand Swap** — swaps the main-hand item with the offhand only for a torch, map, or clock.

Open the menu by sending \`!askal\` in chat. The command is consumed by the pack and is not broadcast.

## Compatibility and limitations

The pack uses stable Script API modules and declares a minimum engine version. It does not inspect process memory, inject code, patch the game executable, synthesize network traffic, or interfere with anti-cheat systems. Bedrock add-ons cannot register arbitrary desktop keyboard shortcuts through the stable Script API; \`!askal\` is the supported menu entry point.

## Install

### Use a packaged build

1. Run \`npm test\` and \`npm run package\`, or download the \`Askal-Client-mcpack\` artifact from a successful GitHub Actions run.
2. Open \`dist/Askal-Client.mcpack\` (or the downloaded artifact) with Minecraft.
3. Activate **Askal Client** under Behavior Packs in a world you own.
4. Enter the world and type \`!askal\` in chat.

### Package manually

The packager creates the archive with \`manifest.json\` at the archive root. Do not zip the parent \`behavior_pack\` directory itself.

## Development and validation

Requirements: Node.js 22+ and Python 3.10+.

\`\`\`bash
npm test
npm run package
\`\`\`

- \`node --test\` runs the utility logic unit tests.
- \`tools/validate.mjs\` checks manifest structure, module versions, UUID uniqueness, and required entrypoints.
- \`tools/package.py\` builds and inspects the final \`.mcpack\`.
- \`.github/workflows/ci.yml\` runs validation and packaging on pushes, pull requests, and manual workflow dispatch.

The repository intentionally has no npm runtime dependencies. The Minecraft API imports are resolved by the Bedrock game runtime, not Node.js.

## Runtime test checklist

When both HUD toggles are off, the action bar is cleared instead of leaving stale text. The automated checks do not emulate Minecraft. Before calling a release game-tested, import the \`.mcpack\` into the target Bedrock build and verify:

1. The pack appears in the Behavior Packs list and activates without manifest warnings.
2. Joining a world displays the load message.
3. \`!askal\` opens the utility menu and is not broadcast in chat.
4. Coordinates and direction toggles update the action bar and can be independently disabled.
5. The utility offhand swap works with a torch, map, and clock, and rejects other held items.
6. HUD preferences remain selected after leaving and rejoining the world.
7. Leaving and rejoining does not leave stale in-memory player settings.

## Project boundaries

This repository is for legitimate, opt-in Bedrock add-on utilities. It does not implement combat automation, player tracking/ESP, hitbox or reach changes, executable injection, anti-cheat evasion, or hidden persistence.
