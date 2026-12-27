# Chotu DigiCam

Retro/Y2K-inspired standalone digital camera using an AI Thinker ESP32-CAM and OV3660.

**Current status:** Camera capture (Phase 1), microSD photo saving (Phase 2), and Wi-Fi photo gallery/transfer (Phase 3) have passed owner-run hardware tests. Both switches have been continuity-tested. The toggle input on GPIO13 passed its isolated hardware test. GPIO4 was tested for the slider but rejected because the flash LED interacted with the switch and input readings were unreliable.

## Current product direction

The first prototype is display-free:
- Capture JPEG photos and save them to the existing 4GB microSD card.
- Add a password-protected ESP32-CAM Wi-Fi access point and a phone-browser gallery for browsing/downloading photos.
- Add physical switch controls after safe GPIO mapping.
- Add battery power and a compact enclosure after core features are stable.

A display and retro on-device UI are deferred optional features.

## Confirmed hardware

- AI Thinker ESP32-CAM
- OV3660 camera module
- FT232RL FTDI USB-to-TTL adapter
- 4GB microSD card, tested for photo writes
- Six-terminal toggle switch, continuity-tested but not wired
- Six-terminal slider switch, continuity-tested but not wired
- Multimeter

See docs/COMPONENTS.md, docs/HARDWARE_WIRING.md and docs/SWITCH_PINOUTS.md.

## Milestone status

| Milestone | Status |
|---|---|
| M01 — Camera initialization and JPEG capture | Passed — repeated 320 × 240 captures |
| M02 — Save JPEG photos to microSD | Passed — four successful saves reported |
| M03 — Wi-Fi phone gallery and downloads | **Passed** — AP and HTTP server started; owner reports gallery/transfer successful |
| M04A — GPIO13 toggle input test | **Passed** — both positions repeatedly detected |
| M04B — Slider input | GPIO4 candidate rejected; alternate interface needed |
| M04C — GPIO4-untouched diagnostic | **Passed** — flash LED stayed OFF; Serial heartbeat continued |
| M05 — Battery, power management and enclosure | Not started |
| Optional display/UI | Deferred |

See docs/DEVELOPMENT_LOG.md for test evidence, docs/PROJECT_PLAN.md for milestones, and docs/PHASE_4_PLAN.md for the control plan.

## Firmware sketches

- firmware/phase1_camera_test/phase1_camera_test.ino — camera capture test.
- firmware/phase2_sd_test/phase2_sd_test.ino — camera-to-microSD save test.\n- firmware/phase3_wifi_gallery/phase3_wifi_gallery.ino — read-only Wi-Fi photo gallery.

Phase 2 used SD_MMC 1-bit mode and unique filenames. Four files were saved as CHOTU00002.JPG through CHOTU00005.JPG. The card was not intentionally formatted and existing files were not intentionally deleted. Opening the saved photos on another device has not yet been verified.

See [docs/PHASE_4A_TEST.md](docs/PHASE_4A_TEST.md) and [docs/PHASE_4B_TEST.md](docs/PHASE_4B_TEST.md) for switch test records and instructions.\n\n## Development workflow

Firmware is supplied as source code. The owner manually opens and uploads sketches in the already-installed Arduino IDE. This repository does not install, move, configure or modify the IDE or board packages; firmware is not compiled or uploaded on the owner's behalf.

## Electrical precautions

- Use a stable regulated 5V supply for the ESP32-CAM; do not assume the FTDI adapter's 5V output can provide sufficient current.
- ESP32 GPIO/UART signals are 3.3V logic. Never apply 5V logic to ESP32 pins.
- FTDI TXD -> ESP32-CAM U0R; FTDI RXD -> U0T; connect GND.
- GPIO0 is connected to GND only for upload mode; remove that connection for normal boot.
- Never connect or disconnect the camera ribbon while powered.
- Do not format the existing microSD card or intentionally overwrite its files.
