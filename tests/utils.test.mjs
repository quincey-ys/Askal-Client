/*
 * JavaScript, file: tests/utils.test.mjs
 * Runtime: Node.js built-in test runner
 * Target: Askal-Client utility logic
 */

import test from "node:test";
import assert from "node:assert/strict";
import { directionFromYaw, isUtilityOffhandItem, readBooleanPreference } from "../behavior_pack/scripts/utils.js";

test("directionFromYaw maps the eight compass sectors", () => {
  assert.equal(directionFromYaw(0), "S");
  assert.equal(directionFromYaw(45), "SW");
  assert.equal(directionFromYaw(90), "W");
  assert.equal(directionFromYaw(135), "NW");
  assert.equal(directionFromYaw(180), "N");
  assert.equal(directionFromYaw(225), "NE");
  assert.equal(directionFromYaw(270), "E");
  assert.equal(directionFromYaw(315), "SE");
});

test("directionFromYaw normalizes negative and wrapped angles", () => {
  assert.equal(directionFromYaw(-90), "E");
  assert.equal(directionFromYaw(360), "S");
  assert.equal(directionFromYaw(450), "W");
  assert.equal(directionFromYaw(Number.NaN), "—");
});

test("utility offhand allowlist accepts only torch, map, and clock", () => {
  assert.equal(isUtilityOffhandItem("minecraft:torch"), true);
  assert.equal(isUtilityOffhandItem("minecraft:map"), true);
  assert.equal(isUtilityOffhandItem("minecraft:clock"), true);
  assert.equal(isUtilityOffhandItem("minecraft:diamond_sword"), false);
  assert.equal(isUtilityOffhandItem("minecraft:shield"), false);
});

test("readBooleanPreference accepts only an explicit true value", () => {
  assert.equal(readBooleanPreference(true), true);
  assert.equal(readBooleanPreference(false), false);
  assert.equal(readBooleanPreference(undefined), false);
  assert.equal(readBooleanPreference("true"), false);
  assert.equal(readBooleanPreference(1), false);
});
