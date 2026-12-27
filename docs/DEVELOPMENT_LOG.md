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

## 2026-12-27 — Phase 3 Wi-Fi gallery hardware test: successful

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
- Camera initialization and SD_MMC 1-bit mount: successful.
- Reported card capacity: 3781 MB; used: 166 MB.
- Wi-Fi AP and HTTP server started; IP: `192.168.4.1`.
- Owner reported successful phone gallery/download use and supplied three 320 × 240 camera JPEG images.
- M03 Wi-Fi gallery objective: **PASSED (owner-reported hardware test)**.

## 2026-12-27 — Phase 4A GPIO13 switch input: PASSED

- Owner wired the maintained toggle switch using GPIO13 to terminal C and GND to terminal A.
- The first test attempt appeared stuck because the chosen GND point/probe contact did not provide a working reference.
- Reusing the GND connection shared with the USB-to-TTL adapter resolved the issue.
- Owner then reported repeated alternating Serial Monitor messages:

```
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
[SWITCH] Position 2 / ACTIVE (GPIO13 LOW)
[SWITCH] Position 1 / INACTIVE (GPIO13 HIGH)
```

- GPIO13 input and both maintained switch positions: **verified**.
- This was an isolated input test only; camera capture was not triggered.
- M04A / Phase 4A: **PASSED (owner-reported hardware test)**.

## 2026-12-27 — Phase 4B started: slider GPIO test preparation

- GPIO4 selected only as the next candidate for an isolated slider input test.
- GPIO4 is not used by SD_MMC in the current 1-bit mode, but is connected to the onboard flash LED.
- The slider has the same measured DPDT contact pattern as the toggle: Position 1 connects A–C and B–D; Position 2 connects C–E and D–F.
- A dedicated GPIO4-only test sketch and wiring instructions are being added.
- No slider wiring or GPIO4 hardware test has been reported yet.
- Do not treat GPIO4 as approved for final integration until its behavior is confirmed on the user's board.


## 2026-12-27 — Phase 4B GPIO4 slider test: candidate rejected

Owner uploaded the isolated GPIO4 slider test and reported:

- Initial Serial state: `[SLIDER] Position 1 / ACTIVE (GPIO4 LOW)`.
- Moving the slider produced no further state-change messages.
- Onboard flash LED visibly turned on/off as the slider moved.
- GPIO4 measured approximately 1.11V relative to GND.
- Slider ground used the same GND reference shared with USB-to-TTL and the successful GPIO13 test.

Conclusion:
- GPIO4 did not behave as a clean digital input in this arrangement.
- The onboard flash LED interaction is consistent with GPIO4's known board connection.
- GPIO4 is rejected for final slider control using this wiring.
- The shared ground is not the leading suspect because GPIO13 worked with the same reference.
- Slider wiring should be removed with all power disconnected.
- Next step: investigate an external input expander or another reviewed interface strategy; do not try another GPIO without a full pin/boot/camera/SD audit.


## 2026-12-27 — Phase 4C GPIO4-untouched diagnostic prepared

- Added a separate minimal diagnostic sketch that starts Serial at 115200 baud and prints a two-second heartbeat.
- The sketch intentionally does not configure or write GPIO4 and does not initialize the camera, Wi-Fi or microSD.
- Owner confirmed the white flash LED remained continuously on after removing the slider wiring, while the ESP32-CAM continued booting and printing the Phase 4B test banner.
- Next test: owner manually uploads Phase 4C with both switches disconnected and observes the white flash LED.
- This diagnostic has not yet been run; no hardware conclusion is recorded.


## 2026-12-27 — Phase 4C GPIO4-untouched diagnostic: PASSED

Owner uploaded the Phase 4C diagnostic with both switches disconnected. The Serial Monitor continued printing:

```
[RUNNING] GPIO4 remains untouched by this sketch.
```

Owner confirmed the onboard white flash LED stayed OFF.

Conclusion:
- The ESP32-CAM booted and Serial output continued normally.
- With GPIO4 left unconfigured by the diagnostic sketch, the white flash LED stayed off.
- The earlier continuously-on LED behaviour was associated with the Phase 4B firmware configuration of GPIO4 as an input with pull-up; this supports a firmware/pin-configuration interaction, not a confirmed hardware fault.
- This does not make GPIO4 suitable for the slider. GPIO4 remains rejected for the current slider wiring.
- Both switches remain disconnected pending a reviewed control design.


## 2026-12-27 — Phase 4D maintained-toggle shutter design

- Owner confirmed the maintained-toggle shutter behavior is acceptable because a momentary pushbutton is currently unavailable.
- OFF -> ON produces one shutter event; ON -> OFF rearms; the next OFF -> ON produces the next event.
- If the toggle is ON at startup, firmware must not trigger a photo; the user must move it OFF before the shutter is armed.
- GPIO13 remains selected based on the successful Phase 4A isolated input test.
- Metal slider remains disconnected and unassigned; GPIO4 remains rejected.
- Added isolated Phase 4D logic-test sketch and instructions. The test does not initialize camera, Wi-Fi or SD and does not capture photos.
- M04D hardware test: pending owner test.


## 2026-12-27 — Phase 4D maintained-toggle shutter logic: PASSED

Owner uploaded the Phase 4D isolated logic test and reported the expected Serial sequence:

```
[SHUTTER] ON at startup; no photo event generated.
[SHUTTER] Flip OFF to arm the shutter.
[SHUTTER] OFF / READY — next ON transition will capture.
[SHUTTER EVENT] One photo would be captured here.
[SHUTTER] OFF / READY — next ON transition will capture.
[SHUTTER EVENT] One photo would be captured here.
[SHUTTER] OFF / READY — next ON transition will capture.
```

- Startup with the toggle ON did not generate an event.
- Moving to OFF armed the shutter.
- Each OFF -> ON transition generated one event.
- Returning ON -> OFF rearmed it.
- Multiple repeated cycles behaved correctly.
- M04D / Phase 4D: **PASSED (owner-reported hardware test)**.
- This was still an isolated logic test; camera, Wi-Fi and SD were not initialized and no photo was saved.
- Next milestone: integrate GPIO13 shutter events with OV3660 capture, unique microSD filenames and the existing Phase 3 Wi-Fi gallery.


## 2026-12-27 — Phase 4E integrated firmware prepared

- Added an integrated sketch combining the tested GPIO13 maintained-toggle one-shot logic with OV3660 JPEG capture, microSD saving and the Phase 3 phone-browser gallery.
- OFF -> ON requests one capture; ON -> OFF rearms. If the switch is ON at startup, no photo is taken until it is moved OFF.
- The metal slider remains disconnected.
- The sketch uses SD_MMC 1-bit mode, does not format/delete files, and scans for an unused CHOTUxxxxx.JPG filename before writing.
- Added Phase 4E test instructions, including Wi-Fi gallery verification and stop/report conditions.
- Firmware has been committed but not compiled or uploaded by the assistant. Owner hardware test is pending.
