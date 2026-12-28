# Wiring notes

## FTDI and ESP32-CAM

| FTDI | ESP32-CAM |
|---|---|
| TXD | U0R / GPIO3 |
| RXD | U0T / GPIO1 |
| GND | GND |

Power the ESP32-CAM from a stable regulated 5V supply suitable for the board. Do not assume the FTDI adapter's 5V output can handle camera and Wi-Fi current. If using a separate supply, share GND with the FTDI adapter. Do not connect two 5V sources together.

ESP32 GPIO and UART signals use 3.3V logic. Do not apply 5V logic to any ESP32 pin.

## Upload mode

1. Turn power off before changing wires.
2. Connect GPIO0 to GND.
3. Connect FTDI TX, RX and GND.
4. Power the board from the suitable 5V supply.
5. Upload using the existing Arduino IDE.
6. Turn power off, remove GPIO0 from GND, then restart normally.

## Camera

Make sure the OV3660 ribbon is seated and its locking tab is closed. Do not touch the ribbon while the board is powered.

## GPIO notes

- Camera signals use GPIO0, 5, 18, 19, 21, 22, 23, 25, 26, 27 and 32, plus input-only camera pins.
- SD_MMC 1-bit mode uses GPIO14, GPIO15 and GPIO2.
- GPIO1 and GPIO3 are used for Serial and upload.
- GPIO0 is the camera clock and a boot-mode pin.
- GPIO4 controls the onboard flash LED. The slider test on GPIO4 was rejected.
- GPIO12 is a boot-strapping pin.
- GPIO16 may be used by PSRAM.
- GPIO13 passed isolated input tests and is used for the current push-button shutter tests.
- GPIO33 is associated with the onboard status LED and is not normally available as a header pin.

The ESP32-CAM has few spare GPIOs. Do not move the slider to another pin without checking the camera, SD, UART and boot requirements.

## Arduino IDE

- Board: AI Thinker ESP32-CAM
- Upload speed: 115200 if needed
- Serial Monitor: 115200 baud

Use the existing Arduino IDE and board package. This project does not install or modify them.
