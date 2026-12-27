# Chotu DigiCam

A retro/Y2K-inspired standalone digital camera built around an AI Thinker ESP32-CAM and an OV3660 image sensor.

> **Current stage:** Phase 1 — camera bring-up. The hardware has not yet been tested in this repository, so no successful upload or capture is claimed.

## Project goal

Build a compact, battery-powered digital camera with:
- Photo capture and microSD storage
- A small display for live preview and photo playback
- Physical camera controls
- A playful retro/Y2K-inspired interface
- A compact enclosure

## Hardware confirmed so far

- AI Thinker ESP32-CAM
- OV3660 camera module
- FT232RL FTDI USB-to-TTL adapter

Other parts (display, microSD card, buttons, battery and power circuitry) are **not yet confirmed**. We will choose them after the first camera test.

## Development approach

We are building and testing one phase at a time:

1. **Camera bring-up:** initialize the OV3660, capture a JPEG frame and print diagnostics over Serial.
2. **Storage:** initialize microSD and save captured JPEG files.
3. **Interface:** add the display, live preview, photo playback and physical controls.
4. **Standalone build:** integrate battery power, enclosure and final reliability checks.

Do not move to the next phase until the current phase's acceptance checks pass on the actual hardware.

## First test

Open `firmware/phase1_camera_test/phase1_camera_test.ino` in Arduino IDE.

- Board: **AI Thinker ESP32-CAM**
- Serial Monitor: **115200 baud**
- Upload wiring and power precautions: [Hardware wiring](docs/HARDWARE_WIRING.md)
- Test procedure and expected output: [Phase 1 test](docs/PHASE_1_TEST.md)

The sketch uses the ESP32 Arduino core's `esp_camera.h` driver. Espressif lists OV3660 as a supported sensor, but this exact camera module still needs to be verified on our board. See the [official esp32-camera driver](https://github.com/espressif/esp32-camera).

## Repository layout

```
firmware/
  phase1_camera_test/
    phase1_camera_test.ino
docs/
  COMPONENTS.md
  DEVELOPMENT_LOG.md
  HARDWARE_WIRING.md
  PHASE_1_TEST.md
  PROJECT_PLAN.md
```

## Important

- Arduino IDE and its installed board packages are managed manually by the project owner. This repository does not install, move or modify them.
- Firmware is supplied as source code. Uploading and physical testing are done manually by the project owner.
- Never connect or disconnect the camera ribbon cable while the board is powered.
- Use a stable regulated 5V supply for the ESP32-CAM. Do not assume the FTDI adapter's 5V output can power the camera reliably.
- ESP32 GPIOs use 3.3V logic. Do not apply 5V logic to UART or GPIO pins.

See [Project plan](docs/PROJECT_PLAN.md) for milestones and [Development log](docs/DEVELOPMENT_LOG.md) for test results.
