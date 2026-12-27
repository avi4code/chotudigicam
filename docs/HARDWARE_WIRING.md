# Hardware wiring

## Tested Phase 1 programming connection

Parts:
- AI Thinker ESP32-CAM
- FT232RL FTDI USB-to-TTL adapter
- OV3660 camera module connected to the ESP32-CAM camera socket

| FTDI adapter | ESP32-CAM |
|---|---|
| TXD | U0R / GPIO3 (RX) |
| RXD | U0T / GPIO1 (TX) |
| GND | GND |
| Regulated 5V supply | 5V pin |

**Power note:** The ESP32-CAM can draw significant current, especially while the camera is active. Do not assume the FTDI adapter's onboard 5V output is adequate. Use a stable regulated 5V supply suitable for the board. If the board is powered from a separate 5V source, connect that supply's ground to FTDI GND so UART has a common reference.

**Logic-level note:** ESP32 UART/GPIO signals are 3.3V logic. Confirm the FTDI adapter's UART logic level is 3.3V. Its selectable VCC/power output is separate from UART logic level. Never feed 5V logic into ESP32 pins.

## Upload mode

1. Disconnect power before changing wiring.
2. Connect GPIO0 to GND.
3. Connect the FTDI UART and power wiring.
4. Apply power and upload from the already-installed Arduino IDE.
5. After upload completes, disconnect power.
6. Remove the GPIO0-to-GND connection.
7. Reapply power or reset the board for normal boot.

The user manually uploads firmware. Do not install, move, configure or modify their Arduino IDE or board packages.

## Camera module

The OV3660 ribbon must be fully and correctly seated in the camera connector, with its locking tab secured. Never insert, remove or adjust the ribbon while the board is powered.

## microSD

- Existing 4GB microSD card is inserted into the ESP32-CAM onboard slot.
- Phase 2 firmware mounted it in 1-bit mode and saved JPEG files successfully.
- The card contains files the user wants to preserve.
- Do not format the card or intentionally overwrite/delete existing files.
- No separate SD reader is required to save files through the ESP32-CAM.

## Switches — continuity results only

Two six-terminal switches were tested with a multimeter. The terminal-side label convention and results are recorded in `SWITCH_PINOUTS.md`.

**Important:** Neither switch is connected to the ESP32 yet. No GPIO has been assigned. Do not connect switch terminals to 5V. A full GPIO conflict review is required before wiring because camera, microSD and boot-strapping pins constrain the available pins.

## Arduino IDE settings

- Board: **AI Thinker ESP32-CAM**
- Upload speed: start with **115200** if higher speeds are unreliable
- Port: the COM port assigned to the FTDI adapter (the user previously succeeded on COM3; port assignment can change)
- Serial Monitor: **115200 baud**

Menu wording can vary between ESP32 Arduino core versions. Do not change the user's installed IDE or board package as a troubleshooting shortcut.
