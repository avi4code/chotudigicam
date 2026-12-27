# Development log

## 2026-12-27 — Repository and Phase 1 preparation

- Created the public project repository.
- Recorded the confirmed hardware: AI Thinker ESP32-CAM, OV3660 camera module and FT232RL FTDI adapter.
- Added the first Phase 1 camera initialization and JPEG capture sketch.
- Added wiring and test documentation.
- No hardware test has been reported yet.
- Upload status: not tested.
- Camera detection: not tested.
- JPEG capture: not tested.

### Next action

Owner uploads the Phase 1 sketch manually and shares the complete Serial Monitor output. Do not mark M01 complete until the actual board passes the test.

## 2026-12-27 — Phase 1 hardware test: JPEG capture successful

Owner uploaded the Phase 1 sketch and shared Serial Monitor output showing repeated successful frame captures:

```
[CAPTURE] Frame received.
[CAPTURE] Format: JPEG
[CAPTURE] Dimensions: 320 x 240
[CAPTURE] JPEG bytes: 3683
[CAPTURE] Frame buffer returned.
[CAPTURE] Requesting frame...
[CAPTURE] Frame received.
[CAPTURE] Format: JPEG
[CAPTURE] Dimensions: 320 x 240
[CAPTURE] JPEG bytes: 3671
```

- Upload: completed (owner-reported).
- JPEG frame capture: successful in repeated attempts.
- Reported frame size: 320 × 240.
- Reported JPEG payload sizes: 3683 and 3671 bytes.
- Sensor PID and the initial boot log were not included in the shared excerpt.
- M01 camera capture objective: **passed based on the repeated JPEG frame output**.

## 2026-12-27 — Phase 2 hardware test: microSD photo saving successful

Owner ran the Phase 2 camera-to-microSD sketch with the existing 4GB card and shared Serial Monitor output showing four consecutive successful photo saves:

```
[CAPTURE] 320 x 240, 3787 bytes
[SAVED] /CHOTU00002.JPG (3787 bytes)
[CAPTURE] 320 x 240, 4389 bytes
[SAVED] /CHOTU00003.JPG (4389 bytes)
[CAPTURE] 320 x 240, 4285 bytes
[SAVED] /CHOTU00004.JPG (4285 bytes)
[CAPTURE] 320 x 240, 4266 bytes
[SAVED] /CHOTU00005.JPG (4266 bytes)
```

- Camera capture at 320 × 240: successful.
- Four JPEG writes: successful according to the sketch's full-length write checks.
- New filenames observed: CHOTU00002.JPG through CHOTU00005.JPG.
- Card mount and save path: operational.
- Full card capacity/filesystem diagnostics were not included in the shared excerpt.
- Existing card files were not intentionally formatted or deleted by the test sketch.
- M02 camera-to-microSD save objective: **passed based on the four reported successful saves**.

### Next action

Plan Phase 3 display/UI hardware only after confirming which display module is available. Do not assume a display model or pinout.
