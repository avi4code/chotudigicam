# Phase 4 — Physical controls

## Revised control design

- Red maintained DPDT toggle: shutter on GPIO13. OFF -> ON emits one capture event; ON -> OFF rearms it. Repeat OFF -> ON for the next photo. This one-shot workflow avoids needing a momentary button.
- Metal DPDT slider: keep disconnected and unassigned until a safe interface is designed.
- Do not use the red toggle as a power switch while FTDI is powering the board. Master power switching can be revisited with a proper battery power path.
- Keep the Phase 3 phone Wi-Fi gallery as the current Wi-Fi control method.

## Goal

Add physical switch controls to the display-free camera while preserving camera capture, microSD storage and the Phase 3 phone gallery.

Intended controls:
- Toggle switch: shutter control.
- Slider switch: Wi-Fi mode selection.

## Current status

- **M04A / GPIO13 toggle input test: PASSED.** Both positions were repeatedly detected in the isolated test.
- **M04B / GPIO4 slider input test: NOT PASSED.** The LED changed with slider movement, GPIO4 measured approximately 1.11V, and no further Serial state transitions were printed. GPIO4 is rejected for this wiring arrangement.
- **M04C / GPIO4-untouched diagnostic: PASSED.** With both switches disconnected and a sketch that does not configure GPIO4, the white flash LED stayed OFF and Serial heartbeat continued. The earlier LED-on state was associated with the Phase 4B GPIO4 input configuration; no hardware damage is established.
- **M04D / maintained-toggle shutter logic:** isolated test sketch prepared; awaiting owner test.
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
- **Passed 2026-12-27.** With both switches disconnected, the minimal sketch left GPIO4 untouched; the white flash LED stayed OFF and Serial heartbeat continued.
- This confirms normal LED-off behaviour with GPIO4 unconfigured. It does not validate GPIO4 as a switch input.

### M04E — Integrate shutter with camera and SD
- Preserve existing photos; never format, delete or intentionally overwrite.

### M04F — Revisit Wi-Fi control
- Keep the Phase 3 phone gallery available.
- Revisit slider assignment only after a complete safe interface/pin review.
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
