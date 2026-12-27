# Phase 3 — Wi-Fi photo gallery test

## Goal

Connect a phone directly to the ESP32-CAM access point and browse/download existing JPEG photos from the microSD card.

## Safety / data-preservation behavior

This first Phase 3 sketch is read-only:
- It does not capture new photos.
- It does not write, rename or delete files.
- It does not format the microSD card.
- It only lists and reads existing JPEG files.

Keep a backup of important card contents. A read-only sketch is designed to avoid card writes, but no hardware test is entirely risk-free.

## Before uploading

1. Open `firmware/phase3_wifi_gallery/phase3_wifi_gallery.ino` in the already-installed Arduino IDE.
2. Board: **AI Thinker ESP32-CAM**.
3. Serial Monitor speed: **115200 baud**.
4. Change `AP_PASSWORD` near the top of the sketch to a private password of at least 8 characters. The repository's example password is public and must not be treated as private.
5. Keep the same known-working FTDI/power arrangement used for Phase 1 and Phase 2.
6. Insert the existing microSD card.

No additional Arduino library is intended: the sketch uses WiFi.h, WebServer.h, esp_camera.h and SD_MMC.h from the installed ESP32 Arduino core.

## Upload

1. Power off the ESP32-CAM before changing connections.
2. Connect GPIO0 to GND for upload mode.
3. Upload the sketch manually.
4. Power off, remove GPIO0-to-GND, then power/reset for normal boot.
5. Open Serial Monitor at 115200 baud.

## Expected Serial output

Look for:
- `[CAM] Ready.`
- `[SD] Mounted.`
- `[WIFI] Access point started.`
- SSID `CHOTUDIGICAM`
- IP address `192.168.4.1`
- `[HTTP] Web server started on port 80.`

## Phone test

1. On the phone, open Wi-Fi settings.
2. Connect to `CHOTUDIGICAM` using the password you set in the sketch.
3. If the phone says the network has no internet, choose to stay connected.
4. Open a browser and enter `http://192.168.4.1/`.
5. Confirm the gallery lists the card's JPEG files.
6. Open one photo, then try downloading one photo.
7. Refresh the page and confirm the gallery still works.

Some phones automatically switch away from Wi-Fi networks without internet. If that happens, disable mobile-data auto-switching for this test or choose to remain connected to the camera network.

## Report back

Send:
- The complete Serial Monitor output from boot.
- Whether the phone connected to the access point.
- Whether the gallery page opened.
- Whether thumbnails/previews loaded.
- Whether a photo download completed.

Do not format the card or delete files if anything fails. Stop and share the exact error output.


## Owner-reported test result — 2026-12-27

**Result: PASSED.** The owner uploaded and ran the sketch successfully. Serial Monitor confirmed OV3660 sensor PID 0x3660, camera ready, SD mounted, Wi-Fi AP started and HTTP server listening.

Observed diagnostics:
- SD capacity: 3781 MB
- SD used: 166 MB
- AP SSID: CHOTUDIGICAM
- AP address: http://192.168.4.1/
- HTTP server: port 80

The owner reported Phase 3 successful and provided three 320 × 240 camera JPEG images. No card formatting or destructive file operation was performed by this read-only firmware.
