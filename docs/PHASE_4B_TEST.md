# Phase 4B — GPIO4 slider input test

## Purpose

Test whether the maintained slider switch can be read on GPIO4 before integrating Wi-Fi mode control.

GPIO4 is associated with the AI Thinker ESP32-CAM onboard flash LED. This is an isolated input test only; the test does not initialize the camera, Wi-Fi or microSD and does not access card files.

## Important caution

GPIO4 is not yet approved for permanent use. During this test, the onboard flash LED may glow or behave unexpectedly. If it stays lit, the board resets, becomes unstable, or the pin behaves unexpectedly, disconnect power and report what happened. Do not proceed to integration.

## Wiring — all power disconnected

Use one pole of the slider switch only:

| Connection | Destination |
|---|---|
| ESP32-CAM GPIO4 | Slider terminal C (common) |
| ESP32-CAM GND | Slider terminal A |
| Slider B, D, E, F | Leave unconnected |

This follows the owner's continuity readings:
- Position 1: A–C and B–D connected.
- Position 2: C–E and D–F connected.

The sketch uses INPUT_PULLUP:
- Position 1: GPIO4 LOW (ACTIVE).
- Position 2: GPIO4 HIGH (INACTIVE).

Do not connect GPIO4 to 3.3V or 5V for this test. The only external switch connection is between GPIO4 and GND.

## Upload and test

1. Disconnect USB/FTDI and any external power before changing wires.
2. Keep the already-tested GPIO13 toggle disconnected for this isolated test.
3. Connect GPIO4 to slider terminal C.
4. Connect a known-working ESP32-CAM GND (the same GND point used successfully for the GPIO13 test) to slider terminal A.
5. Leave B, D, E and F unconnected.
6. Upload `firmware/phase4b_gpio4_slider_test/phase4b_gpio4_slider_test.ino` using the AI Thinker ESP32-CAM board setting.
7. Remove GPIO0 from GND after upload, then restart in normal boot mode.
8. Open Serial Monitor at 115200 baud and move the slider several times.

## Expected output

Position 1:
`[SLIDER] Position 1 / ACTIVE (GPIO4 LOW)`

Position 2:
`[SLIDER] Position 2 / INACTIVE (GPIO4 HIGH)`

## Report back

Share:
- The full Serial Monitor output.
- Whether the onboard flash LED is off, faintly lit, or brightly lit in each slider position.
- Whether the board stays running without resets.

Do not connect the slider to the final camera firmware yet. GPIO4 must pass this isolated test first.
