# Phase 4D — Toggle shutter logic

## Behavior

- OFF to ON: one shutter event.
- ON to OFF: rearm.
- If the toggle is ON at startup, no event is generated until it is moved OFF first.

## Wiring

With power off, connect GPIO13 to toggle terminal C and GND to terminal A. Leave the other terminals disconnected.

## Run

Upload `firmware/phase4d_toggle_shutter_logic/phase4d_toggle_shutter_logic.ino`. Remove GPIO0 from GND and reset. Open Serial Monitor at 115200 baud.

## Result

**Passed — owner-reported 2026-12-27.** Startup, one-shot event and rearm behavior all worked over repeated cycles.

This was a logic-only test. It did not initialize the camera, Wi-Fi or SD.
