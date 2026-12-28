# Development log

## 2026-12-27 — Initial camera test

Phase 1 was uploaded and tested. The OV3660 returned repeated 320 × 240 JPEG frames. Reported frame sizes included 3683 and 3671 bytes.

**Result: passed.**

## 2026-12-27 — microSD test

Phase 2 saved four JPEG files:

- CHOTU00002.JPG — 3787 bytes
- CHOTU00003.JPG — 4389 bytes
- CHOTU00004.JPG — 4285 bytes
- CHOTU00005.JPG — 4266 bytes

The sketch checked for unused filenames and did not format the card.

**Result: passed for saving files.** Viewing the files on another device was not checked.

## 2026-12-27 — Wi-Fi gallery

Phase 3 mounted the card and started the CHOTUDIGICAM access point at 192.168.4.1. The owner reported that the phone gallery and photo downloads worked.

The reported card capacity was 3781 MB and used space was 166 MB.

**Result: passed (owner-reported).**

## 2026-12-27 — Switch tests

The six-terminal toggle and slider were checked with a multimeter.

Toggle:
- Position 1: C–E and D–F.
- Position 2: A–C and B–D.

Slider:
- Position 1: A–C and B–D.
- Position 2: C–E and D–F.

GPIO13 detected both toggle positions in Phase 4A. The first attempt used an unreliable GND reference; using the GND shared with the FTDI adapter fixed it.

GPIO4 did not work as a clean slider input. The onboard flash LED changed state with the slider and the measured GPIO4 voltage was about 1.11V. GPIO4 was rejected for this control.

Phase 4C ran with GPIO4 untouched. The flash LED stayed off and Serial output continued.

Phase 4D tested the maintained-toggle logic:
- OFF to ON generated one event.
- ON to OFF rearmed it.
- Starting with the toggle ON did not generate an event.

**Phase 4A, 4C and 4D passed. Phase 4B was rejected.**

## 2026-12-28 — Phase 4E combined test

Phase 4E combined the camera, SD card, Wi-Fi gallery and GPIO13 toggle.

The camera initialized and the SD card mounted. The board then reset with a brownout message. A later run showed an SD initialization error, but the Phase 2 test subsequently saved photos again.

**Result: not passed.** The reset cause has not been confirmed.

## 2026-12-28 — Phase 4F camera and Wi-Fi test

Phase 4F removed SD from the sketch. The camera and PSRAM initialized, then the board reset after the message:

```text
[WIFI] Starting access point...
E BOD: Brownout detector was triggered
```

**Result: not passed.** The brownout happened during Wi-Fi startup in this test.

## 2026-12-29 — Phase 4G Wi-Fi-first test

Phase 4G starts Wi-Fi and the HTTP server before initializing the camera. The owner uploaded it and reported:

- PSRAM detected; free heap 265624 bytes.
- Wi-Fi access point started at 192.168.4.1.
- HTTP server started on port 80.
- OV3660 initialized (PID 0x3660) at 320 × 240.
- GPIO13 push button triggered three captures.
- JPEG sizes: 4131, 6371 and 6601 bytes.
- No brownout occurred during this run.
- SD was not initialized.

The Serial output confirms camera startup and three shutter captures. Phone-side viewing of the photo URL has not yet been confirmed.

**Result: Wi-Fi startup, camera initialization and shutter capture passed.** Browser photo viewing remains to be checked.
