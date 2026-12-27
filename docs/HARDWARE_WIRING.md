# Hardware wiring — Phase 1

## Parts currently confirmed

- AI Thinker ESP32-CAM
- FT232RL FTDI USB-to-TTL adapter
- OV3660 camera module (connected to the ESP32-CAM camera socket)

No display, microSD card, buttons or battery are required for Phase 1.

## FTDI to ESP32-CAM

| FTDI adapter | ESP32-CAM |
|---|---|
| TXD | U0R / GPIO3 (RX) |
| RXD | U0T / GPIO1 (TX) |
| GND | GND |
| Regulated 5V supply | 5V pin |

**Power note:** The ESP32-CAM can draw significant current, especially while the camera is active. Do not assume the FTDI adapter's onboard 5V output is adequate. Use a stable regulated 5V supply suitable for the board. If the board is powered from a separate 5V source, connect that supply's ground to FTDI GND so UART has a common reference.

**Logic-level note:** ESP32 UART/GPIO signals are 3.3V logic. Confirm the FTDI adapter's UART logic level is 3.3V. Its selectable VCC/power output is a separate setting from UART logic level. Never feed 5V logic into ESP32 pins.

## Upload mode

1. Disconnect power before changing wiring.
2. Connect GPIO0 to GND.
3. Connect the FTDI UART and power wiring.
4. Apply power and upload from Arduino IDE.
5. After upload completes, disconnect power.
6. Remove the GPIO0-to-GND connection.
7. Reapply power or reset the board for normal boot.

If upload fails, check TX/RX crossover, common ground, stable power and the GPIO0 boot strap.

## Camera module

The OV3660 ribbon must be fully and correctly seated in the camera connector, with its locking tab secured. Never insert, remove or adjust the ribbon while the board is powered.

## Arduino IDE settings

Use the already-installed Arduino IDE and ESP32 board package; this project will not install, move or modify them.

- Board: **AI Thinker ESP32-CAM**
- Upload speed: start with **115200** if higher speeds are unreliable
- Port: the COM port assigned to the FTDI adapter
- Serial Monitor: **115200 baud**

Menu wording can vary between ESP32 Arduino core versions. If the IDE does not show the AI Thinker ESP32-CAM board, stop and report the installed core version rather than changing installations blindly.
