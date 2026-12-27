# Project plan

## Product direction

A small standalone retro/Y2K-style digital camera based on the AI Thinker ESP32-CAM and OV3660.

Planned product experience:
- Take still photos
- Save photos to microSD
- Operate initially without a display
- Use physical controls for capture
- Add a display and photo review later if desired
- Run from a suitable battery/power system
- Fit into a compact custom enclosure

These are goals, not completed features.

## Milestones

### M01 — Camera bring-up
- Initialize OV3660 through `esp_camera.h`
- Capture JPEG frame buffers
- Print sensor and frame diagnostics to Serial

**Exit condition:** repeated JPEG capture works on the actual hardware.

**Status:** passed based on repeated 320 × 240 JPEG frame captures.

### M02 — microSD storage
- Initialize the existing 4GB microSD card without formatting it
- Save JPEGs using unused sequential filenames
- Handle card mount and write errors

**Exit condition:** multiple captured photos save successfully.

**Status:** passed based on four reported successful writes. Opening the photos on another device has not yet been verified.

### M03 — Headless camera controls
- Keep the camera display-free for this prototype stage
- Select and verify a safe available GPIO for a physical shutter button
- Add debouncing and one-photo-per-press behavior
- Keep Serial diagnostics for capture and storage status
- Avoid overwriting existing files

**Exit condition:** a physical button reliably captures and saves a new photo without requiring a computer interaction.

### M04 — Standalone integration
- Select a suitable battery and regulated power design
- Measure current draw and runtime
- Add safe charging/power management
- Design and test enclosure
- Check heat, resets and reliability

**Exit condition:** camera operates reliably as a standalone prototype.

### Later optional milestone — Display and photo review
- Select a display after checking pin availability and memory
- Implement live preview and photo review
- Develop the retro camera UI

This is deferred; do not make display hardware a dependency for the headless prototype.

## Working rules

- One milestone at a time.
- Do not mark a feature complete until the owner tests it on hardware.
- Do not invent test results.
- Firmware is provided as source code; the owner manually opens and uploads it in Arduino IDE.
- Do not modify the owner's Arduino IDE installation or board packages.
- Confirm the exact parts before writing code that depends on them.
