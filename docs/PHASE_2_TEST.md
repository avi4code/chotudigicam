# Phase 2 — microSD save test

## Goal

Save JPEG photos from the OV3660 to the existing 4GB microSD card.

## Card handling

The sketch does not format the card or delete existing files. It checks for an unused CHOTU filename before saving. Keep a backup of anything important.

## Run

1. Turn power off and insert the card.
2. Open `firmware/phase2_sd_test/phase2_sd_test.ino`.
3. Select AI Thinker ESP32-CAM.
4. Upload using the normal GPIO0-to-GND procedure.
5. Remove GPIO0 from GND and reset.
6. Open Serial Monitor at 115200 baud.

## Result

The owner reported four successful JPEG saves, CHOTU00002.JPG through CHOTU00005.JPG. Phase 2 passed for writing files.

Opening those files on another device has not been checked.
