# Phase 4 — Physical controls

## Goal

Add physical switch controls to the display-free camera while preserving camera capture, microSD storage and the Phase 3 phone gallery.

Intended controls:
- Toggle switch: shutter control.
- Slider switch: Wi-Fi mode selection.

## Current status

- **M04A / GPIO13 toggle input test: PASSED.** The owner observed repeated HIGH/LOW transitions in both switch positions using the isolated test sketch.
- **M04B / slider input: NOT YET TESTED.** GPIO4 is the next candidate, but it is connected to the onboard flash LED. Do not connect the slider until the isolated GPIO4 test instructions are followed.
- Neither switch is integrated into the camera/Wi-Fi application yet.

The switch continuity results are recorded in [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).

## GPIO review for the current firmware

The Phase 3 sketch mounts the microSD card using:

```cpp
SD_MMC.begin("/sdcard", true)
```

This is SD_MMC 1-bit mode. It uses GPIO14 (CLK), GPIO15 (CMD) and GPIO2 (D0). GPIO13 and GPIO4 are not used as SD data lines by this configuration.

| GPIO | Assessment | Reason |
|---|---|---|
| GPIO13 | Tested input candidate | SD DATA3 is unused in 1-bit mode; isolated toggle test passed |
| GPIO4 | Candidate for slider test only | SD DATA1 is unused in 1-bit mode, but GPIO4 also drives the onboard white flash LED |
| GPIO12 | Avoid | Boot-strapping pin; external switch state can interfere with boot |
| GPIO16 | Avoid | Commonly used as PSRAM chip-select on this board |
| GPIO1 / GPIO3 | Reserve | UART upload and Serial Monitor |
| GPIO0 | Do not use | Camera XCLK and boot/download-mode strap |

GPIO4 is not yet approved for permanent use. Its behavior must be checked on the actual board, including the flash LED, before the slider is integrated.

## Staged implementation

### M04A — Verify one switch input

- Toggle switch input on GPIO13.
- One pole only; remaining switch terminals unused.
- INPUT_PULLUP with active-low detection.
- Isolated test sketch reports one message per stable transition.
- **Result: PASSED on 2026-12-27.** Both positions were repeatedly detected.

### M04B — Add the slider / Wi-Fi mode

- Test GPIO4 separately before wiring the slider.
- GPIO4 is associated with the onboard flash LED; an active-high input may illuminate the LED.
- Use the isolated test sketch in `firmware/phase4b_gpio4_slider_test/`.
- In the proposed test, use the ESP32-CAM 3V3 pin (never 5V) as the switch source and GPIO4 as the input. Follow the test document exactly; power off before changing wiring.
- Do not initialize SD, camera or Wi-Fi in the GPIO4 test.
- Once the GPIO4 input is verified, define behavior so Wi-Fi starts only in the selected mode and is shut down in the other mode.
- Preserve the Phase 3 gallery when Wi-Fi is enabled.

### M04C — Integrate and test

- Combine camera capture, unique microSD filenames, switch handling and Wi-Fi gallery.
- Never format the card or intentionally overwrite/delete existing photos.
- Test booting in both switch positions and after changing positions.

## Electrical rules

- Power off before changing wiring.
- Use only ESP32 3.3V logic. Never connect a GPIO to 5V.
- Do not infer terminal positions from appearance; use the continuity map in [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).
- Reconfirm switch terminal orientation before use.
- GPIO4's flash LED connection must be considered during testing and final behavior.
