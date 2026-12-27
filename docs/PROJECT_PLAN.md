# Project plan

## Product direction

A compact retro/Y2K-style standalone digital camera based on the AI Thinker ESP32-CAM and OV3660.

Current direction:
- Operate without a display initially.
- Capture JPEG photos and save them to the existing 4GB microSD card.
- Use physical switches for camera controls after safe GPIO mapping.
- Connect a phone directly to the camera over Wi-Fi to browse and download photos.
- Consider a display, live preview and on-device photo review later.
- Add battery power and a compact enclosure after core functions are stable.

## Milestones

### M01 — Camera bring-up

- Initialize the OV3660 through `esp_camera.h`.
- Capture JPEG frame buffers.
- Print sensor and frame diagnostics to Serial.

**Status: PASSED.** Repeated 320 × 240 JPEG captures were reported.

### M02 — microSD storage

- Mount the existing 4GB card without formatting it.
- Save JPEGs using unused filenames.
- Handle mount and write errors.

**Status: PASSED for capture-to-card writes.** Four successful saves were reported: `CHOTU00002.JPG` through `CHOTU00005.JPG`. Opening those photos on another device has not yet been verified. The card must not be formatted or existing files overwritten.

### M03 — Wi-Fi photo transfer

- ESP32-CAM creates a password-protected Wi-Fi access point.
- Phone connects directly; internet is not required.
- A lightweight browser gallery lists and previews JPEGs on the microSD card.
- User can download individual photos.
- Keep Wi-Fi disabled during ordinary capture unless explicitly enabled, to reduce power use.

**Status: PLANNED.** No Wi-Fi firmware has been written or tested yet.

### M04 — Headless physical controls

- Keep the display deferred.
- Use the tested toggle and slider switches after confirming physical orientation and electrical behavior.
- Review GPIO availability against camera, microSD and boot-strapping requirements.
- Implement stable input handling/debouncing and defined switch behavior.
- Preserve existing files and use unique photo names.

**Status: SWITCHES CONTINUITY-MAPPED; NOT WIRED.** GPIO selection and firmware remain pending.

### M05 — Standalone integration

- Select a suitable battery and regulated power design.
- Measure current draw and runtime.
- Add safe charging/power management.
- Design and test enclosure.
- Check heat, resets and reliability.

**Status: NOT STARTED.**

### Later optional milestone — Display

- Select a compatible display only if desired.
- Implement live preview, photo review and retro UI.

**Status: DEFERRED.** Display is not a dependency for the current prototype.

## Working rules

- Work one milestone at a time.
- Do not mark a feature complete until the owner tests it on hardware.
- Do not invent test results.
- Firmware is provided as source code; the owner manually opens and uploads it in Arduino IDE.
- Do not install, move, configure or modify the owner's Arduino IDE or board packages; do not compile or upload on the owner's behalf.
- Confirm exact parts and pinouts before writing dependent firmware.
- Do not format the user's existing microSD card or intentionally overwrite existing files.
