# State of luchs, 2027-01-02

**On hold since 2027-01-02.** The owner wants to try [fennek](../fennek/README.md), a much cheaper robot, before spending this much. Don't order anything for luchs until the owner says so. To resume, begin at "Pick up here" in the [working notes](#working-notes).

Where the wheeled base stands. What it is: [spec](README.md). What to buy: [shopping list](buy/README.md). The whole fleet: [dev/state.md](../dev/state.md).

## Where things stand

- Audited, redesigned and safety-checked on 2027-01-01. On 2027-01-02 its wiring was changed, then [safety-checked](../dev/audits/safety-check-2027-01-02.md), and the whole project was [audited](../dev/audits/audit-2027-01-02.md) again. All findings that could be settled now are done. The owner's [shopping list](buy/README.md) says what to buy.
- Nothing has been bought, printed, wired or measured. Every number is a calculation, a simulation or a seller's figure.

## What changed since the first design

The redesign of 2027-01-01 and the new wiring and layout of 2027-01-02 together.

| | Before | Now |
|---|---|---|
| Front cameras | two, turned outward | one, in the middle, tilted up 15° |
| Computer | not chosen | Raspberry Pi 5, 8 GB, turned so that its USB ports face left. On the right, the plugs would have hit the back post |
| Charging socket | left rear | right rear, to make room for the USB plugs |
| 5 V converter | 5 A, under the computer | 15 A, on the right of the middle deck in open air |
| Power switch | 19 × 13 mm rocker | round 20 mm car switch |
| Casters | 1.5 mm above the floor | 1 mm, so the robot rocks less |
| ESP32 | under the computer | on an expansion board with screw terminals, on the left of the middle deck |
| Wiring | about 40 solder joints | 12 solder joints: lever connectors, crimps, screw terminals and a plug-in board instead. Two measuring wires, a diode across the relay's coil, 4.7 kΩ resistors, a 7.5 A fuse on the 5 V side, smaller motor fuses in a new place |

**Latest 3D model:** version `1798824124-4ed4`, 2027-01-02.

- **Overlaps:** none found in a quick look. In the full check of the redesign, only the camera's two tilt screws touched their bracket, by 0.08 mm.
- **Strength:** all five stress tests give an estimated pass, with safety factors from 3.1 to 4.9.
- **Simulated drive:** it worked after the redesign. No later run is recorded.

**Safety checks:** two, and every fault found was dealt with in the steps, the model, the spec or the firmware. [The first](../dev/audits/safety-check-2027-01-01.md) found seven on the redesign, and also lists parts not to buy as listed. [The second](../dev/audits/safety-check-2027-01-02.md) found eight (S1 to S8) on the new wiring. One risk stays: the stop button works through a single relay, so test it every session.

**Not checked:**

- The changes made after the second safety check and the audit. Nobody independent has reviewed the new wire order in the stop box, or the layout with the ESP32 and converter on the middle deck.
- Heat.
- The strength of the stop button's box, the lidar plate, the camera mount, and the converter's mount and cover.

## Waiting for the owner

- **Shopping:** the owner can order what the [shopping list](buy/README.md) marks as ready. The camera and the charging connector wait for the sellers. The battery and its charger are chosen and can be ordered whenever the owner likes. The owner is asking for the battery's delivery fee.

## Next steps

1. Settle the buying questions still open below, then add those parts to [Chosen parts](README.md#chosen-parts) in the spec. The settled ones are there.
2. The owner buys. **Don't place orders.**
3. Measure the real parts. Update the 3D model and the spec.
4. Print. First read the "Before printing anything" table in the luchs spec.
5. Write the two Raspberry Pi programs: see [Firmware](#firmware). Write the low-battery shutdown before the first long drive.
6. Assemble. Test the motor cutoff and the stop button with the wheels off the floor, then the detector at the real camera height.
7. Have someone qualified check the battery and charging wiring before first use.
8. Set up what driving by itself needs: Ubuntu and ROS 2 on the Pi, lidar and camera drivers, a robot description, mapping, navigation and the detector. None of it is started.

## Cost of luchs, 2027-01-02

- **See the total at the top of the [shopping list](buy/README.md):** about RM 2,150 to 2,650. About RM 2,036 of that has prices, and the rest is an estimate.
- Tools (about RM 195 before shipping) and greif aren't included.

## Buying questions

Candidates are in [luchs/buy/findings](buy/findings/), one file per topic. Don't message sellers without asking the owner.

**Still open**

- **Camera:** asked on 2027-01-02 whether 100° is the horizontal view, whether the board comes out of its case, and whether it runs 640 × 480 at 30 fps. No answer yet. Later, also ask which picture sizes it supports at 30 fps.
- **Charging connector:** the bot says a male plug and a female socket, but not which half goes on the panel. Wait for a person's answer. The panel half must have holes, not pins, for safety.
- **Motor cable:** asked on 2027-01-02, with only an automatic greeting back. Its length and free end aren't known, but the motors can be bought without waiting: the steps lengthen the cable.

**Settled, with points to check on the real part**

- **Battery:** chosen by the owner on 2027-01-02, **not bought yet**. A custom pack, RM 128 before delivery, presumably from TSP (the owner pasted the quote without the sender's name). 3S2P of Samsung INR18650-35E, 7000 mAh, 10 A continuous, 15 A board with balancing and cutoffs for overcharge, over-discharge and short circuit, 68 × 60 × 40 mm, female XT60, charging at 2.4 A through the same plug.
  - **Check of the numbers:** copies of Samsung's datasheet give 8 A continuous and 1.7 A standard charge per cell, so two in parallel cover 10 A and 2.4 A. In the 3D model the box leaves 1 mm in width and 3.5 mm in height, so 40 mm must be the finished size.
  - **Test report:** the owner accepted a report for the cells only, not for the pack. Two IEC 62133-2 reports for the Samsung INR18650-35E++ (both say the "+" can be blank): [CN233H95 001](https://www.labatteria.co.il/wp-content/uploads/2026/07/Samsung-SDI-CB-report-_35E.pdf), 2023-03-01, and [DEKRA 4347912.50](https://sfilev2.f-static.com/image/users/40284/ftp/my_files/434791250_NL-53895_INR18650-35E%20%20INR1966-IECTRF%EF%BC%88CB%20test%20report%20of%20dekra%EF%BC%89.pdf?id=33271537), 2018-08-10. Both say the cell meets the standard. They were read in part, are copies on other companies' sites, and weren't checked with the labs. They don't prove that the seller's cells are genuine.
  - **Left to do:** the owner is asking for the delivery fee. Worth adding to the order: 40 mm at most when finished, enclosed contacts on the battery's plug, and a photo of the cells before wrapping.
- **Charger:** the Mascot 3546 for 3 cells, element14 Malaysia, RM 340.42 with its UK plug, before delivery and tax. **The owner accepted Mascot's own safety declaration on 2027-01-02** (EU declaration signed 2025-11-24). The independent certificate (UL, ULL-101750) expired on 2025-04-24, and no newer one was found. No SIRIM or ST mark. The battery's seller confirmed charging at 2.4 A, so it is clear to buy. Order it once the battery is ordered.
- **Motor:** settled, with one estimate. It is about 56 to 58 mm long, estimated from the seller's drawing, and its encoder runs at 3.3 V.
- **Lidar:** good enough to order. The shop's bot says it's the X3. The YDLIDAR X3 (RM 289.93) fits: measured in its 3D model (`luchs/buy/files/X3_Lidar.stp`), it is 40.5 mm tall, and its light openings are centred 31.2 mm above its lowest point. The limits are 41 mm and 25 mm. Its motor hangs 13.5 mm below its four mounting feet, so the plate was redrawn with posts. The shop's tables say X3 Pro and the file is for the X3, so measure the real one.
- **Converter:** the seller's bot says 10 to 30 V in and up to 15 A, with no continuous figure. Good enough to order: the spec asks for 15 A stated, and luchs needs 5 A. Test it on arrival, before it powers the computer.
- **Relay:** the Bosch 0986AH0140 with its tab cut off. The tab looks like plastic, which isn't confirmed.
- **Stop button:** LA16-11ZS, TechMakers, RM 9.50, rated 1 A at 24 V DC by one maker of this type. The listing doesn't name its maker. **The owner accepted it without a DC rating on 2027-01-02**, since it only carries the relay's coil, probably under 0.2 A.
- **Start button:** the seller says 4 A at most, without a voltage. Enough, since it only carries the relay's coil, probably under 0.2 A.
- **Power switch:** its blades are 4.75 mm wide. Measure their thickness: the terminal is for 0.8 mm. By the 3D model, the terminals end about 7 mm above the computer's plate, so lead the wires out sideways. This is from the drawn size, so check it with the real switch.
- **Main wire and spade terminals:** settled on 2027-01-02. 16 AWG wire on the 10 A path, because a spade on 18 AWG is tested at only 7 A. Three fully insulated terminals: TE 3-520125-2, blue 4.8 mm, on the power switch. Molex 19003-0040, blue 6.3 mm, on relay blades 30 and 87. Molex 19005-0001, red 6.3 mm, on the relay's coil. TE's specification 108-2043 tests its 4.8 and 6.3 mm types at 10 A with 16 AWG, so there is no margin above the 10 A fuse. Molex's own figure wasn't found. They need a ratchet crimp tool: the chosen one is under "Tools" in the shopping list.
- **Solder joints:** 12 in all. The stop button and the SP13 connector have solder tabs, the flat START button seems to have solder pins, and the motor fuses are soldered too.
- **Tools:** the owner has none of the five (soldering station, insert tip, crimp tool, hex key, calipers) and will buy them, plus solder (2027-01-02). All are found: see "Tools" in the [shopping list](buy/README.md), about RM 195. The owner chose the KSD 936 station (RM 74.95). Its page shows no safety mark, so look for one on the label.

## Firmware

Written on 2027-01-01, in [luchs/firmware](firmware/README.md): motor cutoffs, watchdog, emergency stop rule, battery limits, speed control and ROS 2 messages. **It has never run on a real ESP32.**

- **Tested:** the safety rules on the PC against simulated faults (655 checks, rerun on 2027-01-02, all pass), and the whole program in an ESP32 emulator with a real micro-ROS agent for Jazzy.
- **Added on 2027-01-02:** if a wheel turns by itself for 0.5 s, as when a wire comes off the motor driver, both wheels are braked and the state is `RUNAWAY`. Tested in simulation only.
- **Found by the tests and fixed:** after a crash or watchdog restart, the ESP32 keeps its motor signal going until the program starts again. The firmware now switches the motor pins off first. The emulator doesn't model those pins, so **this must be proven on the real robot** with the `crashtest` build, wheels off the floor.
- **Still to write, for the Raspberry Pi:** the shutdown at `BATTERY_EMPTY`, and the odometry.
- **Later, with greif:** refuse to drive unless the arm is folded.
- The pins are chosen: see the wiring table in the firmware's README. The 3D model's wiring steps name the same pins.

## Still to check against sources

- A test build of the chosen lidar's ROS 2 driver on Jazzy
- The FYP detector at the new lens height of about 65 mm

## Working notes

- **Pick up here** (2027-01-02, morning):
  1. When the owner resumes luchs, ask the Windows session for new seller replies. At its last check, on 2027-01-02 at about 10:17, nobody had answered our questions. TSP had only said "Yes" on Shopee to making custom packs, with no delivery fee.
  2. Check sellers' replies against the spec. **Battery:** answered and chosen, only the delivery fee is open. **Lidar, camera, converter, start button, charging connector and motor:** asked on 2027-01-02 in the shops' chats. Only bots had answered by 01:20. The Windows session passes on the replies.
  3. Once the camera's seller replies, the owner has to approve one more question: "Which picture sizes does it support at 30fps?"
  4. Write the two Raspberry Pi programs when the owner says so. The messages they use are in the [firmware's README](firmware/README.md#ros-2-messages).
  5. When parts arrive: measure them, test the motor driver's inputs (safety check S2), then correct the 3D model. Push the ESP32 gently into its expansion board: it very likely fits, with 30 pins each and rows about 25.4 mm apart by a photo, against 26 mm on the board. The expansion board's holes, the fuse holder and the 5-way lever connector are drawn from guesses.
- **Findings are split** (2027-01-02): one file per topic in [luchs/buy/findings](buy/findings/). The Windows session owns those and the shopping list.
- **Lidar plate for the X3:** drawn on 2027-01-01, model version `1798818959-2548`. The lidar stands 2 mm above the middle deck and 7.5 mm below the top deck, or 2.5 mm once the arm's screws stick out (calculated from the model's sizes). All five stress tests were rerun and give an estimated pass, 3.1 to 4.9. The plate itself wasn't stress tested.
- **`luchs/buy/files/` stays out of git:** no licence was seen for the lidar's 3D model. Ask the owner before committing or publishing it.
- **Low-solder wiring:** done on 2027-01-02, model version `1798821883-f965`. 12 solder joints are left, from about 40: see "Wiring" in the [luchs spec](README.md#wiring). No overlaps, and every wire has a path. The five stress tests were rerun and give an estimated pass, 3.1 to 4.9. A quick simulation of the stop and start circuit did what was intended. New printed part: the plug-in board's stand. The 3-way lever connector's size is confirmed, the 5-way one's isn't.
- **After the audit:** model version `1798823568-eaa6`, 2027-01-02. New wire order in the stop box, relay picture corrected, real printed spacers, an in-line fuse holder tied to its shelf, and a tie passage in the plug-in board's stand. No overlaps were found in a quick look, and the five stress tests were rerun: estimated pass, 3.1 to 4.9.
- **ESP32 and converter moved (the latest version):** model version `1798824124-4ed4`, 2027-01-02. The ESP32's plugs didn't fit under the computer. Now it stands on the left of the middle deck, and the converter on the right, both below the lidar's view. No overlaps in a quick look. Stress tests rerun: estimated pass, 3.1 to 4.9.
