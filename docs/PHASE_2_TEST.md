# Phase 2 — microSD save test

## Goal
Confirm that the AI Thinker ESP32-CAM can mount the existing 4GB microSD card and save JPEG photos from the OV3660 camera.

## Data-preservation rules
- Do not format the card.
- Do not delete existing files.
- The sketch searches for an unused filename in the form `/CHOTU00000.JPG`, `/CHOTU00001.JPG`, etc.
- If mounting fails, the sketch stops and does not attempt formatting.
- Keep the card's existing contents backed up if they are important. No storage test is completely risk-free.

## Wiring and preparation
1. Power the ESP32-CAM off.
2. Insert the 4GB microSD card into the ESP32-CAM slot.
3. Keep the FTDI wiring and power arrangement that successfully ran Phase 1.
4. For upload, connect GPIO0 to GND. Upload the sketch, disconnect GPIO0 from GND, then reset for normal boot.
5. Open Serial Monitor at 115200 baud.

## Expected result
The Serial Monitor should show:
- Camera initialization successful and a sensor PID.
- SD card mounted.
- Card type and capacity information.
- Repeated `[SAVED]` messages with unique CHOTU filenames.

## If it fails
- `microSD mount failed`: stop. Do not format the card. Send the complete Serial Monitor output.
- `No microSD card detected`: power off, reseat the card, and retry once.
- `Could not create` or `Incomplete write`: stop repeated testing and send the output.
- If the card mounts but shows unexpected capacity or filesystem information, report it before proceeding.

## Important
This test writes new JPEG files to the card. It does not provide a way to browse or transfer those files to the PC yet; that can be added later.
