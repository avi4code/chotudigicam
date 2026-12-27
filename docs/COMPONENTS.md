# Components and hardware status

## Confirmed and tested

| Component | Status | Notes |
|---|---|---|
| AI Thinker ESP32-CAM | Available and tested | Camera capture and microSD save tests passed |
| OV3660 camera module | Available and tested | Repeated 320 × 240 JPEG capture reported |
| FT232RL FTDI adapter | Available and tested | Upload succeeded after changing the USB cable; UART logic must be 3.3V |
| microSD card, 4GB | Available; write-tested | Four JPEG files saved. Existing files must be preserved. No separate card reader is available or required for ESP32-CAM writes. |
| Six-terminal toggle switch | Available; continuity-tested | Not connected to ESP32; see SWITCH_PINOUTS.md |
| Six-terminal slider switch | Available; continuity-tested | Not connected to ESP32; see SWITCH_PINOUTS.md |
| Multimeter | Available | Used for continuity tests |

## Deferred or unconfirmed

| Component/feature | Status |
|---|---|
| Display | Deferred; display-free prototype chosen |
| Battery | Not confirmed |
| Regulator/charging circuitry | Not confirmed |
| Enclosure | Not started |
| Wi-Fi photo gallery | Planned; not implemented or tested |

Confirm exact parts and electrical ratings before finalizing wiring or firmware.
