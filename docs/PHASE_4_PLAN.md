# Phase 4 — Controls

## Switch tests

- GPIO13 toggle input: passed.
- GPIO4 slider input: rejected. The onboard flash LED interfered with the input test.
- GPIO4 untouched test: passed with both switches disconnected.
- GPIO13 maintained-toggle logic: passed. OFF to ON produced one event; ON to OFF rearmed it.

## Camera integration tests

### Phase 4E — Camera, SD, toggle and Wi-Fi

The integrated sketch was uploaded. Camera and SD initialized, then the board reset with a brownout message. It has not passed.

### Phase 4F — Camera, Wi-Fi and push button

The sketch initialized the camera, then reset when Wi-Fi started. SD was not included. It has not passed.

### Phase 4G — Wi-Fi first, camera second

The access point and HTTP server started before the camera. The OV3660 initialized and the GPIO13 push button triggered three successful JPEG captures at 320 × 240. The largest reported frame was 6601 bytes.

The latest photo is kept in RAM and served at `/photo.jpg`. SD is not included. The Serial output confirms capture, but phone-side viewing still needs confirmation.

**Status: startup and shutter capture passed. Browser viewing pending.**

## GPIO notes

| Pin | Use |
|---|---|
| GPIO13 | Used for shutter input |
| GPIO4 | Do not use for the slider in the current setup |
| GPIO14, 15, 2 | SD_MMC 1-bit mode |
| GPIO1, 3 | Serial and upload |
| GPIO0 | Camera clock and boot-mode pin |
| GPIO12 | Boot-strapping pin |
| GPIO16 | May be used by PSRAM |

Keep the metal slider disconnected. The board does not have an obvious spare GPIO for it.

## Wiring

For the current momentary push button:
- One button pin to GPIO13.
- The other button pin to GND.
- Firmware uses INPUT_PULLUP, so pressed reads LOW.

Turn power off before changing wiring. Do not connect 5V to a GPIO.
