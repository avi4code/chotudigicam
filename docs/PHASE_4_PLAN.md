# Phase 4 — Physical controls

## Goal

Add physical switch controls to the display-free camera while preserving camera capture, microSD storage and the Phase 3 phone gallery.

Intended controls:
- Toggle switch: shutter control.
- Slider switch: Wi-Fi mode selection.

## Current status

**Planning / GPIO review only. No switches are wired.**

The switch continuity results are recorded in [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).

## GPIO review for the current firmware

The current Phase 3 sketch mounts the microSD card using:

```cpp
SD_MMC.begin("/sdcard", true)
```

This is SD_MMC 1-bit mode. It uses GPIO14 (CLK), GPIO15 (CMD) and GPIO2 (D0). GPIO13 and GPIO4 are therefore not used as SD data lines by this configuration.

| GPIO | Assessment | Reason |
|---|---|---|
| GPIO13 | First candidate for a switch input | SD DATA3 is not used in 1-bit mode; not a boot-strapping pin |
| GPIO4 | Possible second input, with caveat | SD DATA1 is not used in 1-bit mode, but GPIO4 also drives the onboard white flash LED |
| GPIO12 | Avoid | Boot-strapping pin; external switch state can interfere with boot |
| GPIO16 | Avoid | Commonly used as PSRAM chip-select on this board |
| GPIO1 / GPIO3 | Reserve | UART upload and Serial Monitor |
| GPIO0 | Do not use | Camera XCLK and boot/download-mode strap |

This is a preliminary pin audit, not permission to connect wires. Board variants and existing circuitry must be considered.

## Staged implementation

### M04A — Verify one switch input
- Start with the toggle switch as a shutter input.
- GPIO13 is the first candidate.
- Use one pole only; keep the other pole unused.
- Firmware should detect a transition into the active position and trigger at most one capture per transition, not continuously while held.
- Test switch state reporting before enabling photo capture.

### M04B — Add the slider / Wi-Fi mode
- Review GPIO4 as a possible second input.
- Account for its connection to the onboard flash LED.
- Define behavior so Wi-Fi starts only in the selected mode and is shut down in the other mode.
- Preserve the Phase 3 gallery when Wi-Fi is enabled.

### M04C — Integrate and test
- Combine camera capture, unique microSD filenames, switch handling and Wi-Fi gallery.
- Never format the card or intentionally overwrite/delete existing photos.
- Test booting in both switch positions and after changing positions.

## Electrical rules

- Power off before changing wiring.
- Use only ESP32 3.3V logic. Never connect a GPIO to 5V.
- Do not wire a switch until a specific connection diagram is provided and checked.
- Reconfirm switch terminal orientation before use.
- The switch common/throw continuity map is in [SWITCH_PINOUTS.md](SWITCH_PINOUTS.md).

## Current next step

Prepare and test a GPIO13-only switch input sketch with no camera capture or SD writes. The owner will upload it manually and report the Serial Monitor readings before the switch is integrated into the camera firmware.
