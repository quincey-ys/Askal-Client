/*
 * JavaScript, file: behavior_pack/scripts/main.js
 * Runtime: Minecraft Bedrock Script API
 * Target: Bedrock 1.26.60+ (26.60 stable baseline)
 */

import { EntityComponentTypes, EquipmentSlot, system, world } from "@minecraft/server";
import { ActionFormData } from "@minecraft/server-ui";

const PREFIX = "§8[§bAskal§8]§r ";
const UTILITY_OFFHAND_ITEMS = new Set([
  "minecraft:torch",
  "minecraft:map",
  "minecraft:clock"
]);

const playerSettings = new Map();

function settingsFor(player) {
  let settings = playerSettings.get(player.id);
  if (!settings) {
    settings = { coordinates: false, direction: false };
    playerSettings.set(player.id, settings);
  }
  return settings;
}

function notify(player, message) {
  player.sendMessage(PREFIX + message);
}

function directionFromYaw(yaw) {
  const normalized = ((yaw % 360) + 360) % 360;
  const directions = ["S", "SW", "W", "NW", "N", "NE", "E", "SE"];
  return directions[Math.round(normalized / 45) % 8];
}

function swapUtilityOffhand(player) {
  try {
    const equipment = player.getComponent(EntityComponentTypes.Equippable);
    if (!equipment) {
      notify(player, "Equipment access is unavailable.");
      return;
    }

    const mainHandItem = equipment.getEquipment(EquipmentSlot.Mainhand);
    if (!mainHandItem || !UTILITY_OFFHAND_ITEMS.has(mainHandItem.typeId)) {
      notify(player, "Hold a torch, map, or clock to use this utility swap.");
      return;
    }

    const offhandItem = equipment.getEquipment(EquipmentSlot.Offhand);
    if (!equipment.setEquipment(EquipmentSlot.Offhand, mainHandItem)) {
      notify(player, "The offhand could not be updated.");
      return;
    }

    if (!equipment.setEquipment(EquipmentSlot.Mainhand, offhandItem)) {
      equipment.setEquipment(EquipmentSlot.Offhand, offhandItem);
      notify(player, "Swap failed; previous offhand state restored where possible.");
      return;
    }

    notify(player, "Utility offhand swapped.");
  } catch (error) {
    notify(player, "The swap is unavailable in this game state.");
    console.warn(`[Askal] Offhand swap error: ${error}`);
  }
}

function showMenu(player) {
  const settings = settingsFor(player);
  new ActionFormData()
    .title("ASKAL CLIENT")
    .body("Bedrock utility panel\n\nChoose a module.")
    .button(`Coordinates HUD: ${settings.coordinates ? "ON" : "OFF"}`)
    .button(`Direction HUD: ${settings.direction ? "ON" : "OFF"}`)
    .button("Swap utility item with offhand")
    .button("Close")
    .show(player)
    .then((response) => {
      if (response.canceled || response.selection === undefined) return;

      switch (response.selection) {
        case 0:
          settings.coordinates = !settings.coordinates;
          notify(player, `Coordinates HUD ${settings.coordinates ? "enabled" : "disabled"}.`);
          break;
        case 1:
          settings.direction = !settings.direction;
          notify(player, `Direction HUD ${settings.direction ? "enabled" : "disabled"}.`);
          break;
        case 2:
          swapUtilityOffhand(player);
          break;
        default:
          return;
      }
      showMenu(player);
    })
    .catch((error) => console.warn(`[Askal] Menu error: ${error}`));
}

world.beforeEvents.chatSend.subscribe((event) => {
  if (event.message.trim().toLowerCase() !== "!askal") return;
  event.cancel = true;
  system.run(() => showMenu(event.sender));
});

world.afterEvents.playerSpawn.subscribe((event) => {
  if (!event.initialSpawn) return;
  settingsFor(event.player);
  notify(event.player, "Loaded. Type !askal to open the utility panel.");
});

system.runInterval(() => {
  for (const player of world.getPlayers()) {
    const settings = settingsFor(player);
    if (!settings.coordinates && !settings.direction) continue;

    const parts = [];
    if (settings.coordinates) {
      const { x, y, z } = player.location;
      parts.push(`XYZ ${Math.floor(x)} ${Math.floor(y)} ${Math.floor(z)}`);
    }
    if (settings.direction) {
      parts.push(`Facing ${directionFromYaw(player.getRotation().y)}`);
    }
    player.onScreenDisplay.setActionBar(parts.join("  §7|§r  "));
  }
}, 10);

world.afterEvents.playerLeave.subscribe((event) => {
  playerSettings.delete(event.playerId);
});
