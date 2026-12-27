# Project plan

## Product direction

A small standalone retro/Y2K-style digital camera based on the AI Thinker ESP32-CAM and OV3660.

Planned product experience:
- Take still photos
- Save photos to microSD
- Show live preview on a small display
- Browse captured photos
- Use physical controls
- Run from a suitable battery/power system
- Fit into a compact custom enclosure

These are goals, not completed features.

## Milestones

### M01 — Camera bring-up
- Initialize OV3660 through `esp_camera.h`
- Capture JPEG frame buffers
- Print sensor and frame diagnostics to Serial

**Exit condition:** repeated JPEG capture works on the actual hardware.

### M02 — microSD storage
- Confirm available card and wiring
- Initialize card
- Save a JPEG with sequential filenames
- Handle card mount and write errors
- Verify saved files open on another device

**Exit condition:** multiple captured photos save and open correctly.

### M03 — Display and controls
- Select display after checking pin availability and memory
- Implement preview
- Add capture button
- Add photo review/navigation controls
- Develop the retro camera UI

**Exit condition:** basic camera operation is usable without a computer.

### M04 — Standalone integration
- Select a suitable battery and regulated power design
- Measure current draw and runtime
- Add safe charging/power management
- Design and test enclosure
- Check heat, resets and reliability

**Exit condition:** camera operates reliably as a standalone prototype.

## Working rules

- One milestone at a time.
- Do not mark a feature complete until the owner tests it on hardware.
- Do not invent test results.
- Firmware is provided as source code; the owner manually opens and uploads it in Arduino IDE.
- Do not modify the owner's Arduino IDE installation or board packages.
- Confirm the exact parts before writing code that depends on them.
