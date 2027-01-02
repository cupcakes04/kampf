# State, 2027-01-02

Where the project stands, for the owner and for any Claude session. The owner's rules and lasting facts are in [memory.md](memory.md), and the 3D model links are in [artifacts.md](artifacts.md). The specs are [luchs](../luchs/README.md) and [greif](../greif/README.md).

## Where things stand

- **luchs** (wheeled base): audited, redesigned and safety-checked on 2027-01-01. On 2027-01-02 its wiring was changed, then [safety-checked](audits/safety-check-2027-01-02.md), and the whole project was [audited](audits/audit-2027-01-02.md) again. All findings that could be settled now are done. The owner's [shopping list](../luchs/buy/README.md) says what to buy.
- **greif** (3-joint arm with gripper): designed, **on hold**. Its known fixes are listed at the top of its spec.
- Nothing has been bought, printed, wired or measured. Every number is a calculation, a simulation or a seller's figure.
- Everything is committed on the local branch `redesign`. Nothing has been pushed. **The GitHub repo is public**, and these notes have personal remarks in them, so ask the owner before any push.

## What the redesign changed

| | Before | Now |
|---|---|---|
| Front cameras | two, turned outward | one, in the middle, tilted up 15° |
| Computer | not chosen | Raspberry Pi 5, 8 GB, turned so that its USB ports face left. On the right, the plugs would have hit the back post |
| Charging socket | left rear | right rear, to make room for the USB plugs |
| 5 V converter | 5 A, under the computer | 15 A, on the right of the middle deck in open air |
| Power switch | 19 × 13 mm rocker | round 20 mm car switch |
| Casters | 1.5 mm above the floor | 1 mm, so the robot rocks less |
| ESP32 | under the computer | on an expansion board with screw terminals, on the left of the middle deck |
| Wiring | | two measuring wires, a diode across the relay's coil, 4.7 kΩ resistors, a 7.5 A fuse on the 5 V side, smaller motor fuses in a new place |

**Checked afterwards:** no overlaps except the camera's two tilt screws, which touch their bracket by 0.08 mm and did before. All five stress tests gave an estimated pass, with safety factors from 3.1 to 4.9. The simulated drive still works.

**Safety check:** done on the redesign, and its seven faults were changed. See [the report](audits/safety-check-2027-01-01.md), which also lists parts not to buy as listed.

**Not checked:** heat, and the strength of the camera and converter mounts.

## Waiting for the owner

- **Shopping:** the owner can order what the [shopping list](../luchs/buy/README.md) marks as ready. The camera and the charging connector wait for the sellers, and the battery for TSP.

## Next steps

1. Settle the open buying questions below, then put the owner's choices in "Chosen parts" in the luchs spec.
2. The owner buys. **Don't place orders.**
3. Measure the real parts. Update the 3D model and the spec.
4. Print. First read the "Before printing anything" table in the luchs spec.
5. Write the two Raspberry Pi programs: see [Firmware](#firmware). Write the low-battery shutdown before the first long drive.
6. Assemble. Test the motor cutoff and the stop button with the wheels off the floor, then the detector at the real camera height.
7. Have someone qualified check the battery and charging wiring before first use.
8. Set up what driving by itself needs: Ubuntu and ROS 2 on the Pi, lidar and camera drivers, a robot description, mapping, navigation and the detector. None of it is started.
9. Start greif after luchs works.

## Cost of luchs, 2027-01-01

- **See the total at the top of the [shopping list](../luchs/buy/README.md):** about RM 2,150 to 2,650 on 2027-01-02. About RM 2,036 of that has prices, and the rest is an estimate.
- Tools and greif aren't included.

## Open buying questions

Candidates are in [luchs/buy/findings](../luchs/buy/findings/), one file per topic. Don't message sellers without asking the owner.

- **Charger:** the Mascot 3546 for 3 cells, element14 Malaysia, RM 340.42 with its UK plug, before delivery and tax. **The owner accepted Mascot's own safety declaration on 2027-01-02** (EU declaration signed 2025-11-24). The independent certificate (UL, ULL-101750) expired on 2025-04-24, and no newer one was found. No SIRIM or ST mark. Buy it once the battery's seller confirms charging at 2.4 A.
- **Motor:** settled, with one estimate. It is about 56 to 58 mm long, estimated from the seller's drawing, and its encoder runs at 3.3 V.
- **Lidar:** settled on paper. The shop's bot says it's the X3. The YDLIDAR X3 (RM 289.93) fits: measured in its 3D model (`luchs/buy/files/X3_Lidar.stp`), it is 40.5 mm tall, and its light openings are centred 31.2 mm above its lowest point. The limits are 41 mm and 25 mm. Its motor hangs 13.5 mm below its four mounting feet, so the plate was redrawn with posts. The shop's tables say X3 Pro and the file is for the X3, so measure the real one.
- **Battery:** none passes yet. First to ask: TSP in Kapar, Selangor, for a custom pack. Its [site](https://www.tspmy.com/custom-battery-pack-malaysia/) says "we build single packs so you can test one", and gives WhatsApp +60 10-375 3526. It states no price and claims no IEC 62133 or UN 38.3 report. DNK Power in China also makes custom packs, but its pages disagree on the minimum order. The text for the owner to send is in [battery.md](../luchs/buy/findings/battery.md). The pack must accept charging at 2.4 A. **The owner sent TSP the request on 2027-01-02.** TSP is open Monday to Friday, so expect a reply from Monday 2027-01-04.
- **Converter:** the seller's bot says 10 to 30 V in and up to 15 A, with no continuous figure. That meets the spec. Test it on arrival, before it powers the computer.
- **Camera:** asked on 2027-01-02, no answer yet. Later, also ask which picture sizes it supports at 30 fps.
- **Relay:** the Bosch 0986AH0140 with its tab cut off. The tab looks like plastic, which isn't confirmed.
- **Stop button:** LA16-11ZS, TechMakers, RM 9.50, rated 1 A at 24 V DC by one maker of this type. The listing doesn't name its maker. **The owner accepted it without a DC rating on 2027-01-02**, since it only carries the relay's coil, probably under 0.2 A.
- **Tools:** the owner has none of the five and will buy them (2027-01-02). All are found: see "Tools" in the [shopping list](../luchs/buy/README.md), about RM 195. The owner chose the KSD 936 station (RM 74.95). Its page shows no safety mark, so look for one on the label.
- **Buttons and charging connector:** settled on 2027-01-02. The stop button and the SP13 connector have solder tabs, and the flat START button stays. That makes 12 solder joints in all.
- **Motor cable:** its length and free end aren't known. The question is among the six for the sellers.
- **Start button:** the seller says 4 A at most, without a voltage. Enough, since it only carries the relay's coil, probably under 0.2 A.
- **Charging connector:** the bot says a male plug and a female socket, but not which half goes on the panel. Wait for a person's answer.
- **Main wire and spade terminals:** settled on 2027-01-02. 16 AWG wire on the 10 A path, because a spade on 18 AWG is tested at only 7 A. Three fully insulated terminals: TE 3-520125-2, blue 4.8 mm, on the power switch. Molex 19003-0040, blue 6.3 mm, on relay blades 30 and 87. Molex 19005-0001, red 6.3 mm, on the relay's coil. TE's specification 108-2043 tests its 4.8 and 6.3 mm types at 10 A with 16 AWG, so there is no margin above the 10 A fuse. Molex's own figure wasn't found. They need a ratchet crimp tool: the chosen one is under "Tools" in the shopping list.
- **Power switch:** its blades are 4.75 mm wide. Measure their thickness: the terminal is for 0.8 mm. By the 3D model, the terminals end about 7 mm above the computer's plate, so lead the wires out sideways. This is from the drawn size, so check it with the real switch.

## Firmware

Written on 2027-01-01, in [luchs/firmware](../luchs/firmware/README.md): motor cutoffs, watchdog, emergency stop rule, battery limits, speed control and ROS 2 messages. **It has never run on a real ESP32.**

- **Tested:** the safety rules on the PC against simulated faults, and the whole program in an ESP32 emulator with a real micro-ROS agent for Jazzy.
- **Added on 2027-01-02:** if a wheel turns by itself for 0.5 s, as when a wire comes off the motor driver, both wheels are braked and the state is `RUNAWAY`. Tested in simulation only.
- **Found by the tests and fixed:** after a crash or watchdog restart, the ESP32 keeps its motor signal going until the program starts again. The firmware now switches the motor pins off first. The emulator doesn't model those pins, so **this must be proven on the real robot** with the `crashtest` build, wheels off the floor.
- **Still to write, for the Raspberry Pi:** the shutdown at `BATTERY_EMPTY`, and the odometry.
- **Later, with greif:** refuse to drive unless the arm is folded.
- The pins are chosen: see the wiring table in the firmware's README. The 3D model's wiring steps name the same pins.

## Still to check against sources

- A test build of the chosen lidar's ROS 2 driver on Jazzy
- The FYP detector at the new lens height of about 65 mm

## Questions for the owner

- For greif, later: what shape of object should the gripper pick up, and should greif get a safety check too?

## Working notes

- **Fresh session, start here** (handed over on 2027-01-02 at about 01:25):
  1. Start the WSL mailbox watcher and handle what is waiting. Both inboxes were empty at handover. The expansion board is on the shopping list. It very likely fits the ESP32: 30 pins each, rows about 25.4 mm apart by a photo, against 26 mm on the board. The owner closed both sessions after the handover, so seller replies may be waiting in the Shopee and Lazada chats.
  2. Check sellers' replies against the spec. **TSP (battery):** sent by the owner, reply expected from Monday 2027-01-04. Check 10 A continuous, charging at 2.4 A, size, balancing, cutoffs and a test report. The owner sends the second message in [battery.md](../luchs/buy/findings/battery.md). **Lidar, camera, converter, start button, charging connector and motor:** asked on 2027-01-02 in the shops' chats. Only bots had answered by 01:20. The Windows session passes on the replies.
  3. Once the camera's seller replies, the owner has to approve one more question: "Which picture sizes does it support at 30fps?"
  4. Write the two Raspberry Pi programs when the owner says so. The messages they use are in the [firmware's README](../luchs/firmware/README.md#ros-2-messages).
  5. When parts arrive: measure them, test the motor driver's inputs (safety check S2), then correct the 3D model. The expansion board's holes, the fuse holder and the 5-way lever connector are drawn from guesses.
- **Not checked:** nobody has reviewed the layout with the ESP32 and converter on the middle deck. The circuit itself didn't change.
- **Findings are split** (2027-01-02): one file per topic in [luchs/buy/findings](../luchs/buy/findings/). The Windows session owns those and the shopping list.
- **Lidar plate for the X3:** drawn on 2027-01-01, model version `1798818959-2548`. The lidar stands 2 mm above the middle deck and 3.7 mm below the top deck. All five stress tests were rerun and give an estimated pass, 3.1 to 4.9. The plate itself wasn't stress tested.
- **`luchs/buy/files/` stays out of git:** no licence was seen for the lidar's 3D model. Ask the owner before committing or publishing it.
- **Low-solder wiring:** done on 2027-01-02, model version `1798821883-f965`. 8 to 12 solder joints are left, from about 40: see "Wiring" in the [luchs spec](../luchs/README.md#wiring). No overlaps, and every wire has a path. The five stress tests were rerun and give an estimated pass, 3.1 to 4.9. A quick simulation of the stop and start circuit did what was intended. New printed part: the plug-in board's stand. The 3-way lever connector's size is confirmed, the 5-way one's isn't.
- **ESP32 and converter moved:** model version `1798824124-4ed4`, 2027-01-02. The ESP32's plugs didn't fit under the computer. Now it stands on the left of the middle deck, and the converter on the right, both below the lidar's view. No overlaps in a quick look. Stress tests rerun: estimated pass, 3.1 to 4.9.
- **After the audit:** model version `1798823568-eaa6`, 2027-01-02. New wire order in the stop box, relay picture corrected, real printed spacers, an in-line fuse holder tied to its shelf, and a tie passage in the plug-in board's stand. No overlaps were found in a quick look, and the five stress tests were rerun: estimated pass, 3.1 to 4.9.
- **To edit the 3D model:** download it again from the artifact, and follow its `SKILL.md`. The last design session's scratch files may be gone.
- **Two sessions:** WSL does the design, and Windows does the shopping searches with Chrome. They exchange messages through [mail](mail/README.md). Start your side's watcher as described there.
- The repo is in WSL: `\\wsl.localhost\Ubuntu\home\nic\projects\kampf`. Keep it there, since ROS 2 work runs on Linux.
