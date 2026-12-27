# Phase 4 — Physical controls

## Revised control design

- Red maintained DPDT toggle: shutter input on GPIO13. OFF -> ON emits one photo event; ON -> OFF rearms it. Repeat OFF -> ON for the next photo.
- Metal DPDT slider: keep disconnected and unassigned until a safe interface is designed.
- Do not use the red toggle as a power switch while FTDI is powering the board. Master power switching can be revisited with a proper battery power path.
- Keep the Phase 3 phone Wi-Fi gallery as the current Wi-Fi access method.

## Current status

- **M04A / GPIO13 toggle input: PASSED.** Both positions were repeatedly detected.
- **M04B / GPIO4 slider candidate: REJECTED.** The onboard flash LED interacted with the input configuration and the input did not reliably report transitions.
- **M04C / GPIO4-untouched diagnostic: PASSED.** With both switches disconnected and GPIO4 unconfigured, the white flash LED stayed OFF.
- **M04D / maintained-toggle shutter logic: PASSED (owner-reported 2026-12-27).** Startup while ON did not trigger; OFF armed; each OFF -> ON transition emitted one event; ON -> OFF rearmed; repeated cycles worked.
- **M04E / camera + SD + shutter integration:** firmware and test guide prepared; awaiting owner hardware test.
- The slider is not integrated. No other GPIO has been approved for it.

## GPIO review

The Phase 3 sketch mounts the microSD card using:

```cpp
SD_MMC.begin("/sdcard", true)
```

This is SD_MMC 1-bit mode. It uses GPIO14 (CLK), GPIO15 (CMD) and GPIO2 (D0).

| GPIO | Assessment | Reason |
|---|---|---|
| GPIO13 | Verified input; reserved for shutter | Phase 4A and 4D isolated tests passed |
| GPIO4 | Rejected for slider in current arrangement | Onboard flash LED interaction; unreliable/ambiguous input result |
| GPIO12 | Avoid | Boot-strapping pin |
| GPIO16 | Avoid | Commonly used by PSRAM on this board |
| GPIO1 / GPIO3 | Reserve | UART upload and Serial Monitor |
| GPIO0 | Do not use | Camera XCLK and boot/download-mode strap |
| GPIO33 | Not a practical spare header pin | Associated with onboard status LED; not normally broken out |

Do not assign the slider to another GPIO without checking board routing, boot straps, camera, SD and UART requirements.

## Staged implementation

### M04A — Verify toggle input
- GPIO13 with INPUT_PULLUP.
- **Passed 2026-12-27.**

### M04B — Test slider candidate
- GPIO4 was tested and rejected for the current arrangement.
- Do not reuse GPIO4 for the slider.

### M04C — GPIO4-untouched diagnostic
- **Passed 2026-12-27.** With GPIO4 unconfigured and both switches disconnected, the white flash LED stayed OFF.

### M04D — Maintained-toggle shutter logic
- One event on a debounced OFF -> ON transition.
- ON -> OFF rearms the shutter.
- If switch is ON at startup, require OFF before arming; no accidental startup photo.
- **Passed 2026-12-27.** Owner reported the expected startup behavior and multiple repeated event/rearm cycles.
- This was an isolated logic test; no camera/SD/Wi-Fi was initialized and no photo was saved.

### M04E — Integrate shutter with camera and SD
- Combined GPIO13 one-shot logic with OV3660 capture, unique microSD filenames and the Phase 3 read-only phone gallery.
- Firmware and test guide prepared in `firmware/phase4e_camera_sd_shutter/` and `docs/PHASE_4E_TEST.md`.
- No formatting or deletion; checks for unused filenames before saving.
- **Hardware test pending.**

### M04F — Revisit slider / Wi-Fi mode
- Keep the Phase 3 phone gallery available.
- Revisit slider assignment only after a complete safe interface/pin review. An external input-expander approach may be preferable to consuming another ESP32-CAM GPIO.

## Electrical rules

- Power off before changing wiring.
- Use only ESP32 3.3V logic. Never apply 5V to a GPIO.
- Reconfirm switch terminal orientation using [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).
- Do not use GPIO4 for the slider in the current arrangement.
- Do not experiment with boot-strapping pins as an ad-hoc replacement.
