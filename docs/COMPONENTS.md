# Components and hardware status

## Confirmed hardware

| Component | Status | Notes |
|---|---|---|
| AI Thinker ESP32-CAM | Available and tested | Main controller; camera and microSD tests passed |
| OV3660 camera module | Available and tested | Repeated 320 × 240 JPEG capture reported |
| FT232RL FTDI adapter | Available and tested | UART logic must be 3.3V; cable issue was resolved by changing cable |
| microSD card, 4GB | Available and tested for writing | Previously used in a clipper MP3 player; ESP32-CAM saved four JPEG files. Existing files are to be preserved. No separate card reader available or required for ESP32-CAM writes. |
| Six-terminal toggle switch | Available; continuity-tested | See `SWITCH_PINOUTS.md`. Not connected to ESP32. |
| Six-terminal slider switch | Available; continuity-tested | See `SWITCH_PINOUTS.md`. Not connected to ESP32. |
| Multimeter | Available | Used for switch continuity tests. |

## Deferred or not yet confirmed

| Component | Needed for | Status |
|---|---|---|
| Display | Live preview and on-device playback | Deferred; user chose display-free prototype for now |
| Momentary pushbutton | Alternative shutter input | Not confirmed; toggle switch is being considered |
| Battery | Portable operation | Not confirmed |
| Power regulation/charging parts | Standalone power | Not confirmed |
| Enclosure material | Final build | Not confirmed |

## Planned software features

- Phone connects directly to an ESP32-CAM Wi-Fi access point.
- Browser-based gallery lists, previews and downloads saved JPEGs.
- Wi-Fi feature is planned only; not implemented or tested.

Do not assume pending components are owned. Confirm exact parts and electrical ratings before finalizing wiring or firmware.
