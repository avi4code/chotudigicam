# Phase 4E — Physical shutter with camera, microSD and Wi-Fi gallery

## Purpose

Integrate the tested GPIO13 maintained-toggle logic with the OV3660 camera, microSD saving and the existing Phase 3 phone gallery.

## Controls

- Toggle OFF -> ON: capture and save one JPEG.
- Toggle ON -> OFF: rearm.
- Next OFF -> ON: capture the next JPEG.
- If the toggle is ON at boot, no photo is taken until it is moved OFF.
- Metal slider stays disconnected.

## Wiring

Power off and disconnect all power before changing wiring.

| Connection | Destination |
|---|---|
| GPIO13 | Red toggle terminal C |
| GND | Red toggle terminal A |
| B, D, E, F | Leave unconnected |

Use the same known-good GND point used in Phase 4A/4D. Never connect 5V to GPIO13. Keep the slider disconnected. Do not change camera ribbon or SD wiring while powered.

## Firmware and upload

1. Open `firmware/phase4e_camera_sd_shutter/phase4e_camera_sd_shutter.ino` in the already-installed Arduino IDE.
2. Board: **AI Thinker ESP32-CAM**.
3. Serial Monitor: **115200 baud**.
4. Change `AP_PASSWORD` near the top to a private password of at least 8 characters. Do not use the public example password.
5. Keep the known-working FTDI/UART and stable 5V power arrangement.
6. Insert the existing microSD card.
7. For upload, connect GPIO0 to GND, upload manually, then power off and remove GPIO0-GND before normal boot.

No additional Arduino library is intended; the sketch uses WiFi.h, WebServer.h, esp_camera.h, FS.h and SD_MMC.h from the installed ESP32 Arduino core.

## Data preservation

- The sketch does not format or delete files.
- It checks for an unused `CHOTUxxxxx.JPG` name before opening a new file.
- Existing matching filenames are skipped.
- If camera or SD initialization fails, capture is not enabled.
- If an incomplete write is reported, stop testing and report the output. Do not delete the partial file or format the card.

A backup is still recommended for important card contents; no storage operation is completely risk-free.

## Test sequence

1. Boot with toggle OFF. Confirm camera ready, SD mounted, AP started and `[READY]`.
2. Flip OFF -> ON once. Expect one `[SHUTTER] ON — capture requested.`, then `[CAPTURE]` and `[SAVED] /CHOTUxxxxx.JPG`.
3. Leave toggle ON for at least 10 seconds. It must not save repeated photos.
4. Flip ON -> OFF. Expect `[SHUTTER] OFF / READY`.
5. Flip OFF -> ON again. Expect exactly one additional saved photo with a different filename.
6. Connect phone to `CHOTUDIGICAM` with the password set in the sketch. If prompted about no internet, stay connected.
7. Open `http://192.168.4.1/`, refresh gallery, and verify the new photos appear and can be opened/downloaded.

## Expected startup diagnostics

Look for:
- `[CAM] Sensor PID: 0x3660`
- `[CAM] Ready.`
- `[SD] Mounted.`
- `[WIFI] Access point started.`
- `[HTTP] Web server started on port 80.`
- `[READY] Flip shutter OFF -> ON to take one photo.`

## Stop and report

Stop without formatting/deleting anything if:
- Camera initialization fails.
- SD mount fails or reported capacity is unexpected.
- The board resets/browns out when taking a photo.
- An incomplete write is reported.
- A single switch transition saves more than one photo.
- Wi-Fi gallery stops working.

Send the complete Serial Monitor output from boot through two shutter cycles, and report whether the phone gallery shows and downloads the new images.

## Result

Pending owner hardware test.
