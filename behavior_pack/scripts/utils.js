/*
 * JavaScript, file: behavior_pack/scripts/utils.js
 * Runtime: Minecraft Bedrock Script API / Node.js test runner
 * Target: Bedrock 1.26.60+
 */

const UTILITY_OFFHAND_ITEMS = new Set([
  "minecraft:torch",
  "minecraft:map",
  "minecraft:clock"
]);

export function directionFromYaw(yaw) {
  if (!Number.isFinite(yaw)) return "—";
  const normalized = ((yaw % 360) + 360) % 360;
  const directions = ["S", "SW", "W", "NW", "N", "NE", "E", "SE"];
  return directions[Math.round(normalized / 45) % 8];
}

export function isUtilityOffhandItem(typeId) {
  return UTILITY_OFFHAND_ITEMS.has(typeId);
}

export function readBooleanPreference(value) {
  return value === true;
}

export function formatHudText(settings, location, yaw) {
  const parts = [];
  if (settings.coordinates) {
    parts.push("XYZ " + Math.floor(location.x) + " " + Math.floor(location.y) + " " + Math.floor(location.z));
  }
  if (settings.direction) {
    parts.push("Facing " + directionFromYaw(yaw));
  }
  return parts.join("  §7|§r  ");
}
