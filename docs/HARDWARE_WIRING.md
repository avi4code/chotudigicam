# Hardware wiring and pin constraints

## Current programming connection

| FTDI adapter | ESP32-CAM |
|---|---|
| TXD | U0R / GPIO3 (RX) |
| RXD | U0T / GPIO1 (TX) |
| GND | GND |
| Regulated 5V supply | 5V pin |

Use a stable regulated 5V supply suitable for the ESP32-CAM. Do not assume the FTDI adapter's 5V output can power the camera reliably. If a separate supply powers the board, share ground with the FTDI adapter.

ESP32 UART/GPIO signals are 3.3V logic. Confirm the FTDI UART logic level is 3.3V; its VCC power selection is separate. Never apply 5V logic to ESP32 pins.

## Upload mode

1. Disconnect power before changing wiring.
2. Connect GPIO0 to GND.
3. Connect UART, ground and suitable power.
4. Upload using the already-installed Arduino IDE.
5. Disconnect power, remove GPIO0-to-GND, then power/reset for normal boot.

## Camera

The OV3660 ribbon must be seated and its locking tab secured. Never connect, disconnect or adjust it while powered.

## Pin-planning constraints for future controls

The current camera and SD_MMC configuration leaves very few safe GPIOs:
- Camera signals occupy multiple GPIOs, including GPIO0, 5, 18, 19, 21, 22, 23, 25, 26, 27 and 32, plus input-only camera data pins.
- SD_MMC 1-bit mode uses GPIO14 (CLK), GPIO15 (CMD) and GPIO2 (D0).
- GPIO1 and GPIO3 are used for Serial/UART diagnostics and programming.
- GPIO0 is also a boot-strapping pin and camera XCLK.
- GPIO2 and GPIO12 have boot-strapping considerations; GPIO4 drives the flash LED; GPIO16 may be used by PSRAM depending on the board.
- GPIO13 passed an isolated maintained-toggle input test with INPUT_PULLUP. It is not yet integrated with photo capture.
- GPIO4 did not pass the isolated slider test: LED toggled with the switch, no further Serial transitions appeared, and the measured line voltage was about 1.11V. Do not use GPIO4 for the final slider input in this wiring arrangement.
- GPIO33 is associated with the onboard status LED and is not normally available as a header GPIO.

**Do not wire the slider to another GPIO without a reviewed pin/interface plan.** An external input expander or a revised control architecture may be needed.

## Arduino IDE

Use the already-installed Arduino IDE and board package; this project does not install, move, configure or modify them.
- Board: AI Thinker ESP32-CAM
- Upload speed: start at 115200 if higher speeds are unreliable
- Serial Monitor: 115200 baud
