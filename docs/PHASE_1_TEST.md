# Phase 1 — Camera bring-up test

## Goal

Verify that the AI Thinker ESP32-CAM can initialize the connected OV3660 sensor and return a JPEG frame buffer.

This phase does not include Wi-Fi, microSD, display, buttons or battery operation.

## Before uploading

1. Confirm the camera ribbon is fully seated while the board is unpowered.
2. Wire FTDI TXD to U0R, FTDI RXD to U0T and GND to GND.
3. Confirm the FTDI UART logic is 3.3V.
4. Power the ESP32-CAM from a stable regulated 5V source.
5. Connect GPIO0 to GND for upload mode.
6. Open `firmware/phase1_camera_test/phase1_camera_test.ino` in Arduino IDE.
7. Select **AI Thinker ESP32-CAM** and the correct COM port.
8. Upload the sketch.
9. Disconnect power, remove GPIO0 from GND, then power/reset for normal boot.

## Run the test

Open Serial Monitor at **115200 baud**. The sketch should report PSRAM status, camera initialization, sensor ID and capture results.

A successful test should repeatedly show:
- Camera initialization successful
- A sensor PID is reported
- Frame received
- JPEG format
- Non-zero image dimensions
- Non-zero JPEG byte count

The exact PID and frame dimensions must be recorded from the real board; do not assume them in advance.

## Pass criteria

- [ ] Sketch uploads successfully
- [ ] Board boots normally with GPIO0 disconnected from GND
- [ ] Camera initializes without an error code
- [ ] Sensor PID is printed
- [ ] JPEG frame is returned repeatedly
- [ ] Width, height and JPEG byte count are non-zero

Phase 1 is **not complete** until these checks pass on the actual hardware.

## If it fails

Copy the complete Serial Monitor output from boot through at least one failed capture. Also report:
- Whether upload succeeded
- Which power source is used
- Whether PSRAM is detected
- The ESP32 Arduino core version shown in Boards Manager

Do not start Phase 2 until the failure is understood and the camera test passes.
