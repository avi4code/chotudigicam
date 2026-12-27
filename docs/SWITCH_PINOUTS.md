# Switch continuity mapping

## Purpose

Record the continuity tests performed on the user's two six-terminal switches. These are continuity observations only, not a final wiring instruction.

## Label convention

View the switch from the terminal/pin side, with the terminals arranged in two columns and three rows:

```
A  B
C  D
E  F
```

Keep the same physical orientation when applying these labels. If the switch is rotated, the labels rotate with it.

## Toggle switch

User-reported multimeter continuity results:

| Switch position | Pairs that beep |
|---|---|
| Position 1 | C–E and D–F |
| Position 2 | A–C and B–D |

Interpretation in this tested orientation:
- C and D are the two common terminals.
- One pole switches C between E and A.
- The other pole switches D between F and B.

## Slider switch

User-reported multimeter continuity results:

| Slider position | Pairs that beep |
|---|---|
| Position 1 | A–C and B–D |
| Position 2 | C–E and D–F |

Interpretation in this tested orientation:
- C and D are the two common terminals.
- One pole switches C between A and E.
- The other pole switches D between B and F.

## Wiring status and cautions

- Both switches have been tested with a multimeter in continuity mode.
- Neither switch has been connected to the ESP32-CAM.
- No GPIO assignment has been made.
- Reconfirm the physical orientation and continuity if the switches are rotated or relabeled.
- Do not connect any switch terminal to 5V.
- The ESP32-CAM has limited available GPIOs because the camera and microSD use many pins; GPIO selection must account for boot-strapping pins and board-specific constraints.
- These results do not establish switch current/voltage ratings.
- Final wiring and firmware behavior must be designed and reviewed before connection.
