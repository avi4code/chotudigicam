# Phase 4A — GPIO13 toggle input

## Wiring

With power disconnected:
- GPIO13 to toggle terminal C.
- GND to terminal A.
- Leave B, D, E and F unconnected.

The input uses INPUT_PULLUP. Position 1 should read HIGH and position 2 LOW. Check terminal orientation in `SWITCH_PINOUTS.md`.

## Run

Upload `firmware/phase4a_gpio13_switch_test/phase4a_gpio13_switch_test.ino`, remove GPIO0 from GND and reset. Open Serial Monitor at 115200 baud and move the toggle between positions.

## Result

**Passed — owner-reported 2026-12-27.** Both positions were detected. Using the GND shared with the FTDI adapter fixed the initial wiring/reference issue.

This test only checks the input. It does not take photos.
