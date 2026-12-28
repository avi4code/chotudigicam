# Phase 1 — Camera test

## Goal

Check that the OV3660 initializes and returns JPEG frames.

## Upload

1. Connect FTDI TXD to U0R, RXD to U0T and GND to GND.
2. Use 3.3V UART logic and a suitable stable 5V board supply.
3. Connect GPIO0 to GND for upload.
4. Open `firmware/phase1_camera_test/phase1_camera_test.ino`.
5. Select AI Thinker ESP32-CAM and upload.
6. Remove GPIO0 from GND and reset.
7. Open Serial Monitor at 115200 baud.

## Pass result

The owner reported repeated 320 × 240 JPEG frames. Phase 1 passed.

The test does not use Wi-Fi or microSD.
