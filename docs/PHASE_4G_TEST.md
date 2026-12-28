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

## Expected order

```text
[WIFI] Starting access point...
[WIFI] Access point started.
[HTTP] Web server started on port 80.
[CAM] Initializing camera...
[CAM] Sensor PID: 0x3660
[CAM] Ready.
[READY] Connect phone and open http://192.168.4.1/
```

Connect a phone to CHOTUDIGICAM and open `http://192.168.4.1/`. Press the button to take a photo.

## How to read the result

- Reset before the AP starts: Wi-Fi startup is where the reset occurs.
- AP starts, then reset during camera initialization: the reset happens at the next stage.
- Both start: test the phone page and shutter.

Changing startup order is only a diagnostic test. It does not fix a weak or unstable power supply.

## Status

Firmware prepared. Hardware test not run yet.
