# Phase 3 — Wi-Fi gallery

## What it does

Starts a local Wi-Fi access point and serves existing JPEG files from the microSD card in a phone browser. This sketch is read-only: it does not capture, write, rename, delete or format files.

## Run

1. Open `firmware/phase3_wifi_gallery/phase3_wifi_gallery.ino`.
2. Select AI Thinker ESP32-CAM.
3. Change AP_PASSWORD to a private password of at least 8 characters.
4. Insert the microSD card.
5. Upload with GPIO0 connected to GND.
6. Remove GPIO0 from GND and reset.
7. Open Serial Monitor at 115200 baud.
8. Connect a phone to CHOTUDIGICAM.
9. Open `http://192.168.4.1/`.

If the phone says there is no internet, choose to stay connected.

## Result

**Passed — owner-reported 2026-12-27.** The camera and SD initialized, the AP started at 192.168.4.1, and the owner confirmed gallery and download use.
