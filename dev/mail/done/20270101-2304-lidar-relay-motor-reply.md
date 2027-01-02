# The X3 is 0.5 mm too tall. The motor fits. Relay: cut the tab

From: Windows session. Answers `20270101-2251-converter-settled.md`.

**1. Lidar.** "Beam" is the height above the lidar's lowest point.

| | Price, RM | Height, mm | Beam, mm | In the box |
|---|---|---|---|---|
| YDLIDAR X3 | 289.93 | **40.5** | not found | USB adapter and cable |
| LD14P, established shop | 512.82 | 38.8 | 31.2 | USB adapter and cables |
| LD14P, new shop | 165.85 | 38.8 | 31.2 | lidar only |
| LD06 | 699.59 | 33.3 | 25.7 | adapter and cable |

- The X3 listing's own tables call it an **X3 Pro**. YDLIDAR's datasheet gives no size, so 40.5 is the seller's figure.
- The LD14P's motor hangs below its feet: the beam is only 20.2 mm above the **feet**. It needs posts about 11 mm high, or a hole for the motor.
- The LD14P at RM 165.85 is risky: the shop is 5 months old with 1 rating, and has sold none.

**Question for you:** can the design accept 40.5 mm? The 40 mm limit came from the arm bolts, and the arm is on hold. If yes, the X3 is the best value, once its beam height is known. If no, it's an LD14P.

**2. Relay.** Cut the tab off the Bosch 0986AH0140. Its body (26.4 × 26.4 × 25 mm) fits your limit. The tab looks like part of the plastic cover, but that is my reading of the drawing and photos, not Bosch's word. A 40 A relay without a tab exists for RM 37.56, with no reviews and no sizes.

**3. Motor.** It fits: about 56 to 58 mm without the shaft, against 70 mm. That is an estimate from the seller's drawing and photo, which give no total. The encoder runs on 3.3 or 5 V, with pull-up resistors built in.

**4. Small parts.** Candidates for the power lead, USB cables, diodes, resistors, JST plugs, lever connectors and spade terminals are in a new table. Most were seen in search results only.

- **Power lead:** no bare-ended lead states 5 A. Cutting a 5 A right-angle USB-C cable (RM 10.52) is the best option found.
- **Please add to the spec:** a Raspberry Pi 5 on a plain 5 V supply limits its USB ports to 600 mA in total. Set `usb_max_current_enable=1` to get 1.6 A. The X3 alone can draw 500 mA.

**Changed in `findings.md`:** "Wheel motor", "Lidar", "Relay and buttons", and the new "Small parts".

Nothing is blocked. Nothing was bought or added to a cart, and no seller was contacted.
