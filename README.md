# Chotu DigiCam

A small camera project using an AI Thinker ESP32-CAM and an OV3660 sensor. I'm building and testing it in stages.

The prototype has no display. It can save photos to a microSD card. It can also start a Wi-Fi access point and serve a RAM photo in the browser.

## Hardware

- AI Thinker ESP32-CAM
- OV3660 camera module
- FT232RL FTDI adapter for uploading and Serial Monitor
- 4GB microSD card
- 2-pin momentary push button
- Six-terminal toggle and slider switches
- TP4056 charging board
- Two separate 3.7V Li-ion cells (not connected)

## Libraries

The sketches use libraries included with the ESP32 Arduino core:

- `esp_camera.h`
- `WiFi.h`
- `WebServer.h`
- `FS.h`
- `SD_MMC.h`

## Uploading

1. Open the required `.ino` file from `firmware` in Arduino IDE.
2. Select **AI Thinker ESP32-CAM**.
3. Set upload speed to 115200 if uploads are unreliable.
4. Connect GPIO0 to GND for upload mode.
5. Upload the sketch.
6. Remove GPIO0 from GND and reset the board.
7. Open Serial Monitor at 115200 baud.

For FTDI serial, connect TXD to U0R, RXD to U0T and GND to GND. The ESP32-CAM needs a stable regulated 5V supply. The FTDI adapter's 5V output may not provide enough current. UART signals must be 3.3V logic.

## Sketches

| Folder | Purpose | Current result |
|---|---|---|
| `phase1_camera_test` | Camera and JPEG frame test | Passed |
| `phase2_sd_test` | Save JPEGs to microSD | Passed |
| `phase3_wifi_gallery` | Browse and download existing SD photos over Wi-Fi | Passed |
| `phase4a_gpio13_switch_test` | Read the GPIO13 toggle switch | Passed |
| `phase4b_gpio4_slider_test` | Test GPIO4 as a slider input | Rejected; flash LED interfered |
| `phase4c_gpio4_untouched_test` | Run without configuring GPIO4 | Passed |
| `phase4d_toggle_shutter_logic` | Test one shutter event per toggle movement | Passed |
| `phase4e_camera_sd_shutter` | Camera, SD, toggle and Wi-Fi together | Brownout during startup |
| `phase4f_camera_wifi_push_shutter` | Camera first, then Wi-Fi and push button | Brownout during Wi-Fi startup |
| `phase4g_wifi_first_camera_push_shutter` | Wi-Fi first, then camera and push button | Camera, AP and 3 shutter captures passed |

Phase 4G started the access point and HTTP server, initialized the OV3660, and captured three JPEGs using the GPIO13 button. The photos were kept in RAM. Browser viewing still needs confirmation.

## Known Issues

- Phase 4E and 4F had brownout resets. Phase 4G ran successfully, but the power supply still needs proper testing.
- Battery power has not been connected or tested.
- The TP4056 board does not boost the battery voltage to 5V.
- Phase 4G keeps only the latest photo in RAM. It does not save to the SD card.
- Phone-side photo viewing for Phase 4G has not yet been confirmed.
- Shutter delay and battery life have not been measured.
- GPIO4 is not used for a control because it is connected to the onboard flash LED.

See `docs` for wiring and test notes. The sketches are uploaded manually. Nothing in this repository changes the local Arduino IDE installation.
