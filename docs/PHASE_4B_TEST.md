# Phase 4B — GPIO4 slider test

## Result

**Rejected — owner-reported 2026-12-27.**

The slider test on GPIO4 did not report reliable state changes. The onboard flash LED turned on and off as the slider moved. GPIO4 measured about 1.11V relative to GND.

Do not use GPIO4 for the slider in this setup. Disconnect the slider with power off.

## Follow-up

The owner ran the Phase 4C sketch with both switches disconnected. The flash LED stayed off while Serial output continued. This suggests the earlier LED behavior was related to configuring GPIO4 as an input with pull-up. It does not make GPIO4 suitable for the slider.
