# Parts list

## Available

| Part | Notes |
|---|---|
| AI Thinker ESP32-CAM | Camera and SD tests run |
| OV3660 camera | Repeated 320 × 240 JPEG frames reported |
| FT232RL FTDI adapter | Used for upload and Serial Monitor; use 3.3V UART logic |
| 4GB microSD card | JPEG saves reported in Phase 2 |
| 2-pin momentary button | Intended for the GPIO13 shutter test |
| Six-terminal toggle switch | Continuity-tested; used in isolated GPIO13 tests |
| Six-terminal slider switch | Continuity-tested; GPIO4 test was rejected |
| TP4056 board | Available; not connected to the camera |
| Two separate 3.7V Li-ion cells | Not connected; exact cell details and condition still need checking |
| Multimeter | Used for continuity tests |
| Solderless breadboard | Available |

## Not done yet

- Battery power circuit
- 5V boost/regulation
- Enclosure
- Display
- Battery runtime test

The ESP32-CAM needs a stable 5V supply. A TP4056 charger board alone does not provide a regulated 5V output. Do not connect the two cells together until their type, condition and compatibility have been checked.
