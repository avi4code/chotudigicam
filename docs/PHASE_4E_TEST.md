# Phase 4E — Camera, SD, toggle and Wi-Fi

## What it does

Combines the GPIO13 maintained toggle, OV3660 camera, microSD saving and the Phase 3 phone gallery.

- OFF to ON: save one JPEG.
- ON to OFF: rearm the shutter.
- If the toggle is ON at boot, move it OFF before taking a photo.
- The slider stays disconnected.

## Wiring

GPIO13 to toggle terminal C. GND to terminal A. Leave B, D, E and F unconnected. Check the switch orientation against `docs/SWITCH_PINOUTS.md`.

## Upload

Open `firmware/phase4e_camera_sd_shutter/phase4e_camera_sd_shutter.ino` in Arduino IDE. Select AI Thinker ESP32-CAM and use 115200 baud for Serial Monitor.

Set a private Wi-Fi password in the sketch. Upload with GPIO0 connected to GND, then remove that connection and reset normally.

## SD behavior

The sketch does not format or delete files. It checks for an unused CHOTU filename before saving. Keep a backup of important card contents.

## Test result

The owner reported that camera and SD initialization completed, then the board reset with:

```text
E BOD: Brownout detector was triggered
```

A later run showed an SD initialization error, but the Phase 2 test subsequently saved photos again. Phase 4E has not passed because it resets during startup.

Do not treat the cause as confirmed. The power supply is one thing to check, especially when Wi-Fi starts.
