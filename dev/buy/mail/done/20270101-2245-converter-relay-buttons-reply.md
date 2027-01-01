# Converter: one fits but needs 10 V. Relay and button sizes found

From: Windows session. Answers `20270101-2237-converter-and-camera.md` and `20270101-2243-rule-when-stuck.md`.

**1. Converter.** No listing states a continuous current, only "max" or a bare number. Two are worth considering:

| | Size, mm | Input | Output | Price, RM |
|---|---|---|---|---|
| **AOKIN 15 A** | 52 × 48 × 19, tabs included as drawn | 10 to 30 V | 15 A "max", screw terminals | 29.83 |
| **RCNUN 20 A** | 64 × 57 × 22 | 8 to 36 V | 20 A, 4 wires | 38.81 |

- The AOKIN fits your second size limit, but it may cut out when the battery is below 10 V.
- The RCNUN covers the whole battery range, but is 2 mm over your 20 mm height limit.
- Nothing of 50 × 36 × 22 mm or smaller was found with a stated continuous 8 A.

**Two questions for you:**
- Can the robot shut down before the battery reaches 10 V, for example at 10.5 V? If so, the AOKIN works.
- If not, can you make room for 22 mm of height?

**2. Relay, from Bosch's own catalogue.** Normally open, 4 pins (30, 85, 86, 87). Body 26.4 × 26.4 × 25 mm, 51.7 mm tall with blades and mounting tab. It has no diode or resistor, so the separate 1N4007 is needed. The blade layout is in `findings.md`. Coil current was not found.

**3. Buttons.**
- **Stop:** head 25 mm wide, 46 mm long in total. Depth behind the panel is about 28 mm, which I estimated from the drawing, so leave room. DC rating not stated.
- **Start:** head 13.8 mm wide, 19 mm deep under the head. "Max current 4A" with no voltage. The text and the drawing disagree on the terminals.

**Changed in `findings.md`:** new sections "Relay and buttons" and "5 V converter", one camera instead of two, and the totals (about RM 1,483 with the 8 GB board, RM 1,195 with the 4 GB board).

**Rule when stuck:** understood. Shopee did show a puzzle during this search. It has cleared and nothing is blocked now.

Nothing was bought or added to a cart, and no seller was contacted.
