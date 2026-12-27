# Development log

## 2026-12-27 — Repository and Phase 1 preparation

- Created the public project repository.
- Recorded the confirmed hardware: AI Thinker ESP32-CAM, OV3660 camera module and FT232RL FTDI adapter.
- Added the first Phase 1 camera initialization and JPEG capture sketch.
- Added wiring and test documentation.
- No hardware test had been reported at this point.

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
[CAPTURE] Requesting frame...
[CAPTURE] 320 x 240, 4389 bytes
[SAVED] /CHOTU00003.JPG (4389 bytes)
[CAPTURE] Requesting frame...
[CAPTURE] 320 x 240, 4285 bytes
[SAVED] /CHOTU00004.JPG (4285 bytes)
[CAPTURE] Requesting frame...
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
- The user has no separate SD card reader; the ESP32-CAM's onboard slot is used for writing.

## 2026-12-27 — Display deferred; headless camera direction selected

- User chose to proceed without a display for now.
- Display, live preview UI and on-device photo browsing are deferred.
- Initial operation will be headless, with photos saved to microSD.
- Phone-based photo browsing/download over Wi-Fi is a requested feature and is planned, not implemented or tested.

## 2026-12-27 — Physical switch continuity tests

User tested two six-terminal switches with a multimeter in continuity mode. Terminal labels were assigned as two columns by three rows, viewed from the terminal side:

```
A  B
C  D
E  F
```

**Toggle switch results**
- Position 1: C–E and D–F beeped.
- Position 2: A–C and B–D beeped.

**Slider switch results**
- Position 1: A–C and B–D beeped.
- Position 2: C–E and D–F beeped.

These readings indicate two mechanically linked poles, with C and D acting as the common terminals in this tested orientation. Only continuity relationships have been established; terminal orientation should be rechecked against the physical switch before wiring.

### Current state and next actions

- M01 camera capture: passed.
- M02 microSD photo saving: passed based on reported full-length writes.
- Wi-Fi phone gallery/download: planned; not implemented.
- Switch pinouts: continuity-mapped; not connected to ESP32.
- GPIO assignment: pending a full pin-conflict review for camera, microSD and boot-strapping constraints.
- Do not connect switches to GPIO until a reviewed wiring plan and safe pin assignment are provided.
- Battery, charging, enclosure and display remain unconfirmed/deferred.


## 2026-12-27 — Display-free direction and Wi-Fi transfer milestone

- User chose to defer the display and proceed with a headless camera prototype.
- Phone-based photo browsing and download over a camera-hosted Wi-Fi access point is now the next planned feature.
- This feature is not implemented or tested yet.

## 2026-12-27 — Switch continuity mapping

- User tested the six-terminal toggle and slider switches with a multimeter.
- Both showed the same DPDT-style contact pattern in the tested orientation: one position connects A–C and B–D; the other connects C–E and D–F.
- Switches are not connected to the ESP32-CAM.
- No GPIO assignment or switch firmware has been approved. The ESP32-CAM pin budget must be checked against camera, SD_MMC, UART and boot requirements before wiring.
- Detailed readings are documented in docs/SWITCH_PINOUTS.md.


## 2026-12-27 — Phase 3 Wi-Fi gallery firmware prepared

- Added `firmware/phase3_wifi_gallery/phase3_wifi_gallery.ino`.
- The sketch initializes the camera and mounts the existing microSD card in 1-bit mode, then starts a password-protected Wi-Fi access point and a local HTTP gallery.
- Browser features: list JPEG files, preview/open photos, and download individual files.
- The first implementation is read-only: no capture, format, delete, rename or file-write operation is included.
- Added `docs/PHASE_3_TEST.md` with upload, phone connection and verification steps.
- Firmware has been committed but has **not** yet been uploaded or tested on hardware. Compilation is also not claimed.
- The example AP password in source is public; owner must change it before use.


## 2026-12-27 — Phase 3 hardware test: Wi-Fi gallery successful

Owner uploaded and ran the Phase 3 Wi-Fi gallery firmware and reported Phase 3 successful. Serial Monitor output:

```
[CAM] Sensor PID: 0x3660
[CAM] Ready.
[SD] Mounting in 1-bit mode; read-only web service.
[SD] Capacity: 3781 MB
[SD] Used: 166 MB
[SD] Mounted.
[WIFI] Access point started.
[WIFI] SSID: CHOTUDIGICAM
[WIFI] IP: 192.168.4.1
[HTTP] Web server started on port 80.
```

- Camera sensor PID reported: `0x3660` (OV3660).
- Camera initialization: successful.
- microSD mount in 1-bit mode: successful.
- Reported card capacity: 3781 MB.
- Reported used space: 166 MB.
- Wi-Fi access point: started successfully.
- SSID: `CHOTUDIGICAM`.
- Access point IP: `192.168.4.1`.
- HTTP server: started on port 80.
- Owner reported Phase 3 successful and supplied three 320 × 240 camera JPEG images as evidence of the photo-transfer test.
- The sketch is read-only; it does not format, delete, rename or write to the card.
- M03 Wi-Fi gallery objective: **PASSED (owner-reported hardware test)**.


## 2026-12-27 — Phase 4 started: physical control planning

- Defined intended control roles: toggle switch for shutter; slider switch for Wi-Fi mode.
- Reviewed GPIO availability against the Phase 3 SD_MMC 1-bit configuration.
- GPIO13 identified as the first candidate for a single shutter input because SD DATA3 is unused in 1-bit mode.
- GPIO4 may be a second input candidate because SD DATA1 is unused in 1-bit mode, but it also drives the onboard flash LED.
- GPIO12 is avoided because it is a boot-strapping pin; GPIO16 is avoided because it may be used by PSRAM; GPIO0 remains camera XCLK/boot mode; GPIO1/3 remain UART.
- No switches have been wired and no GPIO has been physically tested.
- Next: create a GPIO13-only input test sketch, verify switch state reporting, then integrate capture behavior.
- Detailed staged plan: `docs/PHASE_4_PLAN.md`.


## 2026-12-27 — Phase 4A GPIO13 test prepared

- Owner confirmed GPIO13 is physically accessible on the ESP32-CAM header.
- Added a GPIO13-only maintained-toggle input test sketch and wiring/test instructions.
- Proposed connection: GPIO13 to toggle terminal C; GND to terminal A; remaining terminals left unconnected.
- The sketch uses INPUT_PULLUP and debounce, and only reports switch position over Serial.
- Camera, Wi-Fi and SD are not initialized by this test sketch; no photos or card files are changed.
- Hardware test is pending owner wiring and manual upload.
