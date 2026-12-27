# Project plan

## Product direction

A compact retro/Y2K-style standalone digital camera based on the AI Thinker ESP32-CAM and OV3660.

Current direction:
- Display-free prototype initially.
- Capture JPEG photos to the existing 4GB microSD card.
- Add a phone-connected Wi-Fi gallery for browsing and downloading photos.
- Add physical controls after safe GPIO mapping.
- Add battery power and a compact enclosure after core functions are stable.
- Display and retro on-device UI are deferred optional features.

## Milestones

### M01 — Camera bring-up
Initialize OV3660, capture JPEG frames and print diagnostics.
**Status: PASSED.** Repeated 320 × 240 JPEG captures were reported.

### M02 — microSD storage
Mount the existing card without formatting and save JPEGs under unused filenames.
**Status: PASSED for capture-to-card writes.** Four saves reported: CHOTU00002.JPG through CHOTU00005.JPG. Viewing those files on another device is not yet verified.

### M03 — Wi-Fi photo transfer
Create a password-protected ESP32-CAM access point. A phone connects directly (no internet required) and uses a browser gallery to preview/list and download JPEGs.
**Status: PASSED (owner-reported hardware test).** The read-only AP + browser gallery sketch at `firmware/phase3_wifi_gallery/phase3_wifi_gallery.ino` was uploaded and run. Serial output confirmed the OV3660, SD mount, AP at `192.168.4.1` and HTTP server on port 80. The owner reported the phase successful and supplied three 320 × 240 JPEG images.

### M04 — Physical controls
Use the tested toggle and slider switches only after confirming orientation and reviewing GPIO constraints. Implement state-change handling and preserve unique filenames.
**Status: PLANNING / GPIO REVIEW.** Switches are continuity-tested but not wired. GPIO13 is the first candidate for a shutter input; GPIO4 may be considered for Wi-Fi mode with an onboard flash LED caveat. See `docs/PHASE_4_PLAN.md`.

### M05 — Standalone integration
Choose suitable battery/power regulation/charging, measure runtime, design enclosure and test reliability.
**Status: NOT STARTED.**

### Optional later milestone — Display
Consider live preview, photo review and retro UI.
**Status: DEFERRED.**

## Working rules

- Work one milestone at a time and require owner-run hardware tests before marking features complete.
- Do not invent test results.
- Supply source code and manual instructions; owner performs Arduino IDE uploads.
- Do not install, move, configure or modify the owner's Arduino IDE or board packages.
- Confirm exact parts and pinouts before writing dependent firmware.
- Never format the existing microSD card or intentionally delete/overwrite existing files.
