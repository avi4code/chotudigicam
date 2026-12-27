# Phase 4 — Physical controls

## Goal

Add physical switch controls to the display-free camera while preserving camera capture, microSD storage and the Phase 3 phone gallery.

Intended controls:
- Toggle switch: shutter control.
- Slider switch: Wi-Fi mode selection.

## Current status

- **M04A / GPIO13 toggle input test: PASSED.** Both positions were repeatedly detected in the isolated test.
- **M04B / GPIO4 slider input test: NOT PASSED.** The LED changed with slider movement, GPIO4 measured approximately 1.11V, and no further Serial state transitions were printed. GPIO4 is rejected for this wiring arrangement.
- Neither switch is integrated into the camera/Wi-Fi application.

## GPIO review

The Phase 3 sketch mounts the microSD card using:

```cpp
SD_MMC.begin("/sdcard", true)
```

This is SD_MMC 1-bit mode. It uses GPIO14 (CLK), GPIO15 (CMD) and GPIO2 (D0).

| GPIO | Assessment | Reason |
|---|---|---|
| GPIO13 | Tested input | Isolated toggle test passed |
| GPIO4 | Rejected for slider in current arrangement | Onboard flash LED interaction; unstable/ambiguous input result |
| GPIO12 | Avoid | Boot-strapping pin; switch state can interfere with boot |
| GPIO16 | Avoid | Commonly used by PSRAM on this board |
| GPIO1 / GPIO3 | Reserve for now | UART upload and Serial Monitor |
| GPIO0 | Do not use | Camera XCLK and boot/download-mode strap |
| GPIO33 | Not a practical spare header pin | Associated with onboard status LED and not normally broken out to the headers |

The ESP32-CAM pin budget is now the main design constraint. Do not simply move the slider to another GPIO without checking board routing, boot straps, camera, SD and UART requirements.

## Staged implementation

### M04A — Verify toggle input
- GPIO13 maintained-toggle input with INPUT_PULLUP.
- **Passed 2026-12-27** based on repeated HIGH/LOW state changes reported by the owner.

### M04B — Find a viable second input
- GPIO4 test performed; LED changed with slider, GPIO4 measured about 1.11V, and no state-change logs appeared.
- **GPIO4 rejected for the current switch wiring arrangement.**
- Next investigate an external input-expander approach or another architecture that does not consume a risky ESP32-CAM pin.
- No new wiring until a complete pin/interface plan is reviewed.

### M04C — GPIO4-untouched diagnostic
- A minimal sketch has been prepared that does not configure GPIO4, initialize camera/Wi-Fi/SD, or read switches.
- Owner must keep both switches disconnected while testing.
- Observe whether the onboard white flash LED turns off after this sketch boots.
- Result pending; this is a diagnostic only, not approval to reuse GPIO4.

### M04D — Integrate and test
- Combine camera capture, unique microSD filenames, switch handling and Wi-Fi gallery.
- Wi-Fi mode must be selected reliably and preserve the Phase 3 gallery.
- Never format the card or intentionally overwrite/delete existing photos.
- Test booting in both switch positions and after changing positions.

## Electrical rules

- Power off before changing wiring.
- Use only ESP32 3.3V logic. Never apply 5V to a GPIO.
- Reconfirm switch terminal orientation using [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).
- Do not use GPIO4 for the final slider input in the current arrangement.
- Do not experiment with boot-strapping pins as an ad-hoc replacement.
