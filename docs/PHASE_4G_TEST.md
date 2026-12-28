# Phase 4G — Wi-Fi First, Camera Second

## Purpose
Isolate the Phase 4F brownout by starting the Wi-Fi access point before camera initialisation.

## Firmware
`firmware/phase4g_wifi_first_camera_push_shutter/phase4g_wifi_first_camera_push_shutter.ino`

## Scope
- Starts the `CHOTUDIGICAM` Wi-Fi access point first.
- Starts the HTTP server after the AP reports success.
- Initialises the OV3660 camera only after Wi-Fi startup.
- Uses GPIO13 as a momentary push-button shutter (button between GPIO13 and GND, using INPUT_PULLUP).
- Keeps the latest captured JPEG in RAM and serves it at `/photo.jpg`.
- Does not include or initialise SD_MMC.
- Does not use GPIO4.

## Upload
1. Open the Phase 4G sketch in Arduino IDE.
2. Select **AI Thinker ESP32-CAM** and set upload speed to 115200.
3. Connect GPIO0 to GND for upload, then remove that connection and reset for normal boot.
4. Open Serial Monitor at 115200 baud.

## Expected startup order
```text
[WIFI] Starting access point...
[WIFI] Access point started.
[WIFI] SSID: CHOTUDIGICAM
[WIFI] IP: 192.168.4.1
[HTTP] Web server started on port 80.
[WIFI] AP and HTTP server are running.
[CAM] Initializing camera...
[CAM] Sensor PID: 0x3660
[CAM] Ready.
[READY] Connect phone and open http://192.168.4.1/
```

Connect a phone to the camera AP and open `http://192.168.4.1/`. Press the physical button to capture a photo. The browser polls for the latest image.

## Interpretation
- Brownout before `[WIFI] Access point started.`: failure occurs during Wi-Fi startup.
- Wi-Fi starts but brownout occurs during camera initialisation: the additional camera startup load or combined operating load may be involved.
- Both start: test the browser and shutter.

Changing startup order is diagnostic only; it does not repair an inadequate or unstable supply. A brownout is not proof of a particular component failure.
