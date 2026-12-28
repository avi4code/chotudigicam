# Phase 4C — GPIO4 untouched test

## What it checks

Runs a Serial heartbeat without configuring GPIO4, camera, Wi-Fi or SD.

## Run

Keep both switches disconnected. Upload `firmware/phase4c_gpio4_untouched_test/phase4c_gpio4_untouched_test.ino` and open Serial Monitor at 115200 baud.

## Result

**Passed — owner-reported 2026-12-27.** The flash LED stayed off and the Serial heartbeat continued. GPIO4 remains unsuitable for the slider test arrangement.
