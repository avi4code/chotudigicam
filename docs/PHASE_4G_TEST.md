# Phase 4G — Wi-Fi first

## What this test does

- Starts the Wi-Fi access point first.
- Starts the HTTP server.
- Initializes the OV3660 after Wi-Fi is running.
- Uses GPIO13 as a push-button shutter.
- Keeps the latest JPEG in RAM and serves it at `/photo.jpg`.
- Does not use the microSD card.

## Wiring

Button pin 1 to GPIO13. Button pin 2 to GND. The input uses INPUT_PULLUP.

Keep GPIO4 unused. Turn power off before changing wiring.

## Upload

1. Open `firmware/phase4g_wifi_first_camera_push_shutter/phase4g_wifi_first_camera_push_shutter.ino`.
2. Select AI Thinker ESP32-CAM.
3. Upload at 115200 baud.
4. Remove GPIO0 from GND after upload.
5. Reset and open Serial Monitor at 115200 baud.

Change the example Wi-Fi password in the sketch before using the access point.

## Reported test

The owner reported the following sequence:

- PSRAM detected; free heap reported as 265624 bytes.
- Wi-Fi access point started.
- HTTP server started on port 80.
- OV3660 initialized with sensor PID 0x3660.
- Camera resolution was 320 × 240.
- Three button presses produced three JPEG captures.

Reported photo sizes:
- Photo 1: 4131 bytes
- Photo 2: 6371 bytes
- Photo 3: 6601 bytes

No brownout occurred during this run. The SD card was not initialized. The Serial output confirmed capture, but phone-side viewing at `/photo.jpg` has not yet been confirmed.

**Result: Wi-Fi, camera initialization and physical shutter capture passed.**

## Serial output note

The SSID and IP lines in the reported output displayed a literal `\n`. This is a formatting issue in the Serial output, not evidence of a Wi-Fi failure.

## Next check

Connect a phone to CHOTUDIGICAM, open `http://192.168.4.1/`, press the button and check whether the latest photo appears. The current sketch keeps the latest photo in RAM only.
