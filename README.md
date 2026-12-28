# Chotu DigiCam

A small digital camera project built around an AI Thinker ESP32-CAM and an OV3660 camera.

I'm building it in stages. The first version has no display. It saves photos to a microSD card and can serve them over Wi-Fi.

## Hardware

- AI Thinker ESP32-CAM
- OV3660 camera
- FT232RL FTDI adapter for upload and serial output
- 4GB microSD card
- 2-pin push button for the shutter
- DPDT toggle and slider switches (tested, not both used)
- TP4056 charging board and two separate 3.7V cells (not connected to the camera yet)

## Software

The sketches use the ESP32 Arduino core and its built-in libraries:

- `esp_camera.h`
- `WiFi.h`
- `WebServer.h`
- `FS.h`
- `SD_MMC.h`

No extra display or web framework is needed for the current tests.

## Running a sketch

1. Open the sketch you want from the `firmware` folder in Arduino IDE.
2. Select **AI Thinker ESP32-CAM**.
3. Use 115200 upload speed if the upload is unreliable.
4. Connect GPIO0 to GND for upload mode.
5. Upload, remove GPIO0 from GND, then reset the board.
6. Open Serial Monitor at 115200 baud.

For the FTDI connection, cross TX and RX and connect GND. Use a suitable stable 5V supply for the ESP32-CAM. The FTDI adapter's 5V output may not supply enough current.

## Firmware

| Sketch | What it does | Status |
|---|---|---|
| `phase1_camera_test` | Starts the camera and captures JPEG frames | Tested |
| `phase2_sd_test` | Saves JPEGs to microSD using unused filenames | Tested |
| `phase3_wifi_gallery` | Serves existing SD photos over a local Wi-Fi page | Tested |
| `phase4a_gpio13_switch_test` | Checks the GPIO13 toggle input | Tested |
| `phase4b_gpio4_slider_test` | Tests GPIO4 as a slider input | Rejected; flash LED interfered |
| `phase4c_gpio4_untouched_test` | Leaves GPIO4 alone and checks the board | Tested |
| `phase4d_toggle_shutter_logic` | Tests one event per toggle movement | Tested |
| `phase4e_camera_sd_shutter` | Camera, SD, toggle and Wi-Fi together | Brownout during startup |
| `phase4f_camera_wifi_push_shutter` | Camera first, then Wi-Fi and push button | Brownout during Wi-Fi startup |
| `phase4g_wifi_first_camera_push_shutter` | Wi-Fi first, then camera and push button | Not tested yet |

The Phase 1–3 tests and the isolated GPIO13 tests passed in hardware. Phase 4E and 4F reset with a brownout message. Phase 4G changes the startup order to help narrow that down.

## Known issues

- The board has reset during Wi-Fi startup with the current test power arrangement.
- Battery power and charging have not been wired or tested.
- The TP4056 board is not a 5V boost converter.
- The latest push-button sketches keep the photo in RAM; they do not save it to the SD card.
- Shutter delay and battery life have not been measured.
- GPIO4 is not being used because it also controls the onboard flash LED.

## Notes

See the files in `docs` for wiring, test notes and the development log. The sketches are uploaded manually from Arduino IDE; this repo does not change the local IDE installation.
