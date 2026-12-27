# Phase 4D — Maintained-toggle shutter logic test

## Purpose

Convert the already-tested GPIO13 maintained toggle into a one-shot shutter control.

- OFF to ON: emit exactly one shutter event.
- ON to OFF: rearm the shutter.
- The next OFF to ON transition: emit the next event.
- If the switch is already ON during boot, do not trigger a photo; require OFF first.

This is an isolated logic test. It does not initialize the camera, Wi-Fi or microSD and does not save photos.

## Wiring

Power off and disconnect all power before wiring.

| Connection | Destination |
|---|---|
| ESP32-CAM GPIO13 | Toggle terminal C |
| ESP32-CAM GND | Toggle terminal A |
| B, D, E, F | Leave unconnected |

Use the same known-good GND reference that worked during Phase 4A. Never connect 5V to GPIO13.

## Firmware

Upload `firmware/phase4d_toggle_shutter_logic/phase4d_toggle_shutter_logic.ino` using the already-installed Arduino IDE and AI Thinker ESP32-CAM board target. Remove GPIO0-GND after upload before normal boot.

Serial Monitor: 115200 baud.

## Expected test

1. Start with switch OFF: Serial prints `[SHUTTER] OFF / READY`.
2. Flip OFF to ON: exactly one `[SHUTTER EVENT]` message appears.
3. Leave ON: no repeated event should appear.
4. Flip ON to OFF: Serial reports READY.
5. Flip OFF to ON again: exactly one new event appears.

If the switch is ON at startup, the sketch must not emit a shutter event until it has first been moved OFF and then ON.

## Safety and scope

- Keep the metal slider disconnected.
- GPIO4 remains rejected for slider use.
- No camera, SD or Wi-Fi initialization occurs in this test.
- Passing this test verifies one-shot switch logic only. It does not yet verify photo capture.

## Result

**PASSED — owner-reported 2026-12-27.**

The owner reported:
- Toggle was ON at startup; no photo event was generated.
- Moving OFF armed the shutter.
- Each OFF -> ON transition generated exactly one shutter event.
- Returning ON -> OFF rearmed the shutter.
- Multiple repeated cycles worked as expected.

This verifies the isolated one-shot switch logic only. Camera capture and microSD saving are not yet integrated.
