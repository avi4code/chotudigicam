# Phase 4B — GPIO4 slider input test

## Purpose

Investigate whether the maintained slider switch can be read on GPIO4 before integrating Wi-Fi mode control.

GPIO4 is connected to the AI Thinker ESP32-CAM onboard flash LED and is also associated with the microSD interface. This is an isolated input test only; the test does not initialize the camera, Wi-Fi or microSD and does not access card files.

## Hardware result — 2026-12-27

Owner uploaded the isolated GPIO4 test and reported:

- Initial state printed: `[SLIDER] Position 1 / ACTIVE (GPIO4 LOW)`.
- Moving the slider produced no further Serial state-change messages.
- The onboard flash LED visibly turned on/off as the slider moved.
- Owner measured approximately 1.11V between GPIO4 and GND.
- The slider shared the same GND point used by the USB-to-TTL adapter and the previously successful GPIO13 test.

**Conclusion:** GPIO4 did not pass as a clean digital input in this setup. Its flash-LED connection is visibly interacting with the switch circuit. GPIO4 is rejected for the final slider-control input unless a substantially different hardware design is developed and independently validated. Do not integrate this test wiring into the camera firmware.

The shared GND is not currently the leading suspect because the GPIO13 test worked using the same reference ground.

## Safety / teardown

1. Disconnect all power before removing the slider wiring.
2. Remove the GPIO4-to-terminal-C and GND-to-terminal-A connections.
3. Do not connect GPIO4 to 5V or 3.3V.
4. Do not leave the slider connected to GPIO4 during normal camera operation.

## Result

**M04B GPIO4 candidate: NOT PASSED / REJECTED for this wiring arrangement.**

The Wi-Fi slider feature remains pending a different input strategy. The ESP32-CAM has very few spare header GPIOs once the camera, SD card and serial programming are accounted for. Review an external input expander or another carefully validated control architecture before wiring anything else.


## Follow-up diagnostic — 2026-12-27

After removing all slider wiring from GPIO4, the owner reported that the white flash LED stayed continuously ON while the Phase 4B test firmware was still running. The ESP32-CAM booted and Serial output continued normally.

The owner then uploaded the separate Phase 4C sketch, with both switches disconnected. The sketch did not configure GPIO4. The owner confirmed the white flash LED stayed OFF and the Serial heartbeat continued.

This supports the conclusion that the LED-on state was caused by the Phase 4B GPIO4 input configuration interacting with the onboard LED circuit. It does not establish hardware damage, and it does not make GPIO4 a suitable slider input. Keep GPIO4 unused for the current control design.
