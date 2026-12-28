# Project plan

## Current build

A small digital camera based on the AI Thinker ESP32-CAM and OV3660.

The first version is display-free. It uses the microSD card for photos and a phone browser for Wi-Fi access.

## Progress

### Phase 1 — Camera
OV3660 initialization and JPEG frame capture.

**Passed.** Repeated 320 × 240 JPEG frames were reported.

### Phase 2 — microSD
Mount the existing 4GB card and save photos using unused filenames.

**Passed.** Four saves were reported, from CHOTU00002.JPG to CHOTU00005.JPG. Opening those files on another device has not been checked.

### Phase 3 — Wi-Fi gallery
Connect a phone to the ESP32-CAM access point and browse/download photos already on the card.

**Passed.** The owner reported that the gallery and downloads worked.

### Phase 4 — Controls
Test switches and connect a shutter control.

- GPIO13 toggle input: passed.
- GPIO13 one-shot toggle logic: passed.
- GPIO4 slider input: rejected because of its connection to the flash LED.
- Phase 4E camera + SD + Wi-Fi + toggle: brownout during startup.
- Phase 4F camera + Wi-Fi + push button: brownout when Wi-Fi started.
- Phase 4G Wi-Fi-first startup: firmware prepared; hardware test not run yet.

### Phase 5 — Battery and enclosure
Choose a suitable protected battery setup and 5V power stage, then test runtime and make an enclosure.

**Not started.** The TP4056 and two separate cells are not connected.

### Display
Optional. Not part of the current prototype.

## Working notes

- Test one change at a time.
- Only mark a phase passed after a hardware test.
- Keep existing SD card files. Do not format or delete them.
- Uploads are done manually by the owner in the existing Arduino IDE.
- Check GPIO use before adding controls.
