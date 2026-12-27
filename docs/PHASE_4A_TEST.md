# Phase 4A — GPIO13 toggle input test

## Purpose

Verify that the maintained toggle switch can be read through GPIO13 before adding shutter behavior.

This test sketch does not initialize the camera, Wi-Fi or microSD. It does not capture photos or access/write card files.

## Wiring — power disconnected

Use one pole of the toggle switch only:

| Connection | Destination |
|---|---|
| ESP32-CAM GPIO13 | Switch terminal C (common) |
| ESP32-CAM GND | Switch terminal A |
| Switch B, D, E, F | Leave unconnected |

The owner's continuity readings for the toggle switch:
- Position 1: C–E and D–F connected.
- Position 2: A–C and B–D connected.

The input uses the ESP32 internal pull-up:
- Position 1: GPIO13 HIGH (inactive).
- Position 2: GPIO13 LOW (active).

**Before wiring:** disconnect USB/FTDI and all external power. Recheck the switch's physical terminal orientation against [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md). Do not connect GPIO13 to 5V. Only connect the switch between GPIO13 and GND.

## Upload and test

1. With power disconnected, wire GPIO13 to C and GND to A.
2. Leave all other switch terminals unconnected.
3. Upload `firmware/phase4a_gpio13_switch_test/phase4a_gpio13_switch_test.ino` using the normal AI Thinker ESP32-CAM upload procedure.
4. Remove GPIO0 from GND after upload, then restart in normal boot mode.
5. Open Serial Monitor at 115200 baud.
6. Move the toggle between its two positions several times.

## Verified result — 2026-12-27

Owner reported repeated alternating state changes:

```
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
```

The owner also confirmed that the earlier apparent failure was caused by using a GND pin/contact that did not provide a working reference; switching to the GND shared with the USB-to-TTL adapter resolved the test.

- GPIO13 input: **verified**.
- Toggle state detection in both positions: **passed**.
- Camera, Wi-Fi and SD were not initialized during this isolated test.
- Shutter capture integration is not yet implemented.

## Result

**M04A / Phase 4A: PASSED (owner-reported hardware test).**

Do not treat this as proof that photo capture is already triggered by the switch; this milestone verifies input detection only.
