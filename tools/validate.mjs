/*
 * JavaScript, file: tools/validate.mjs
 * Runtime: Node.js 22+
 * Target: Static validation of the Bedrock behavior pack
 */

import { readFile, access } from "node:fs/promises";
import assert from "node:assert/strict";

const manifestPath = new URL("../behavior_pack/manifest.json", import.meta.url);
const scriptPath = new URL("../behavior_pack/scripts/main.js", import.meta.url);
const utilsPath = new URL("../behavior_pack/scripts/utils.js", import.meta.url);
const manifest = JSON.parse(await readFile(manifestPath, "utf8"));

assert.equal(manifest.format_version, 2, "manifest format_version must be 2");
assert.deepEqual(manifest.header.min_engine_version, [1, 26, 60]);
assert.equal(manifest.modules.length, 1, "expected one script module");
assert.equal(manifest.modules[0].entry, "scripts/main.js");
assert.equal(manifest.dependencies.find((item) => item.module_name === "@minecraft/server")?.version, "2.11.0");
assert.equal(manifest.dependencies.find((item) => item.module_name === "@minecraft/server-ui")?.version, "2.0.0");

const uuids = [manifest.header.uuid, ...manifest.modules.map((module) => module.uuid)];
assert.equal(new Set(uuids).size, uuids.length, "manifest UUIDs must be unique");
for (const uuid of uuids) assert.match(uuid, /^[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$/i);

await access(scriptPath);
await access(utilsPath);
console.log("Askal manifest and entrypoint validation passed.");
