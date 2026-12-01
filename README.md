# Askal-Client

A Windows Minecraft Bedrock utility add-on.

**Project guide:** [Architecture, supported modules, compatibility, installation, and development](docs/PROJECT.md).

The Behavior Pack provides an opt-in coordinates HUD, direction HUD, and a restricted utility-item offhand swap. It uses the stable Bedrock Script API and can be packaged as an importable `.mcpack`.

## Quick build

```bash
npm test
npm run package
```

The package is written to `dist/Askal-Client.mcpack`. GitHub Actions runs the same checks and publishes a downloadable build artifact for each qualifying workflow run.

This project is an add-on, not an injected client or executable patch.
