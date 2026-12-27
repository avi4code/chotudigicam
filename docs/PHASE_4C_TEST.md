# Phase 4C — GPIO4-untouched diagnostic

## Purpose

Check whether the onboard white flash LED remains on when a minimal sketch runs without configuring GPIO4.

## Firmware

`firmware/phase4c_gpio4_untouched_test/phase4c_gpio4_untouched_test.ino`

The sketch:
- Starts Serial at 115200 baud.
- Prints a heartbeat every two seconds.
- Does not call `pinMode()`, `digitalWrite()`, or otherwise configure GPIO4.
- Does not initialize the camera, Wi-Fi, or microSD.
- Does not read either physical switch.

## Before uploading

1. Disconnect USB/5V power.
2. Keep the slider and toggle completely disconnected from the ESP32-CAM.
3. Confirm there are no loose wires touching GPIO4 or adjacent pins.
4. Upload this sketch using the existing Arduino IDE setup and AI Thinker ESP32-CAM board selection.
5. For upload mode, use the usual GPIO0-to-GND procedure; remove GPIO0 from GND and reset/power-cycle for normal boot.
6. Open Serial Monitor at 115200 baud.

Do not change Arduino IDE installations or board packages for this test.

## Expected Serial output

```
================================
 CHOTU DIGICAM - PHASE 4C TEST
 GPIO4 UNTOUCHED DIAGNOSTIC
================================
[SAFE] Camera, Wi-Fi and SD are not initialized.
[SAFE] This sketch does not configure GPIO4.
[TEST] Observe the white flash LED.
[RUNNING] GPIO4 remains untouched by this sketch.
```

The running line repeats approximately every two seconds.

## Record the result

**Owner-reported result — 2026-12-27: PASSED.** With both switches disconnected, the white flash LED stayed OFF and the Serial heartbeat continued normally.

This indicates the earlier continuously-on LED behaviour was associated with the Phase 4B firmware configuring GPIO4 as an input with pull-up. It does not prove hardware damage. GPIO4 remains rejected for the current slider arrangement.

Do not reconnect the slider to GPIO4 during this diagnostic. This test is not proof that GPIO4 is suitable as a switch input; GPIO4 remains rejected for the current slider arrangement.

## Safety

- Power off before changing any wiring.
- Keep both switches disconnected.
- Do not connect 5V logic to any ESP32 GPIO.
- This sketch does not erase or write to the microSD card.
