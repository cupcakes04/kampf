# State, 2027-01-02

Where the project stands, for the owner and for any Claude session. The owner's rules and lasting facts are in [memory.md](memory.md), and the 3D model links are in [artifacts.md](artifacts.md). The specs are [luchs](../luchs/README.md) and [greif](../greif/README.md).

## Where things stand

- **luchs** (wheeled base): audited, redesigned and safety-checked on 2027-01-01. The owner's [shopping list](buy/README.md) says what to buy.
- **greif** (3-joint arm with gripper): designed, **on hold**. Its known fixes are listed at the top of its spec.
- Nothing has been bought, printed, wired or measured. Every number is a calculation, a simulation or a seller's figure.
- The redesign and the firmware are committed on the local branch `redesign`. Nothing has been pushed to GitHub: the owner hasn't asked for that.

## What the redesign changed

| | Before | Now |
|---|---|---|
| Front cameras | two, turned outward | one, in the middle, tilted up 15° |
| Computer | not chosen | Raspberry Pi 5, 8 GB, turned so that its USB ports face left. On the right, the plugs would have hit the back post |
| Charging socket | left rear | right rear, to make room for the USB plugs |
| 5 V converter | 5 A, under the computer | 15 A, on the left of the middle deck in open air |
| Power switch | 19 × 13 mm rocker | round 20 mm car switch |
| Casters | 1.5 mm above the floor | 1 mm, so the robot rocks less |
| ESP32 | about 10 mm of room for its USB plug | about 60 mm |
| Wiring | | two measuring wires, a diode across the relay's coil, 4.7 kΩ resistors, a 7.5 A fuse on the 5 V side, smaller motor fuses in a new place |

**Checked afterwards:** no overlaps except the camera's two tilt screws, which touch their bracket by 0.08 mm and did before. All five stress tests gave an estimated pass, with safety factors from 3.1 to 4.9. The simulated drive still works.

**Safety check:** done on the redesign, and its seven faults were changed. See [the report](audits/safety-check-2027-01-01.md), which also lists parts not to buy as listed.

**Not checked:** heat, and the strength of the camera and converter mounts.

## Next steps

1. Settle the open buying questions below, then put the owner's choices in "Chosen parts" in the luchs spec.
2. The owner buys. **Don't place orders.**
3. Measure the real parts. Update the 3D model and the spec.
4. Print. First read the "Before printing anything" table in the luchs spec.
5. Write the two Raspberry Pi programs: see [Firmware](#firmware). The owner wants this done in a fresh session. The ESP32's firmware is written.
6. Assemble. Test the motor cutoff and the stop button with the wheels off the floor, then the detector at the real camera height.
7. Have someone qualified check the battery and charging wiring before first use.
8. Start greif after luchs works.

## Cost of luchs, 2027-01-01

- **Prices found:** about RM 1,885. That is RM 1,791 from the findings, plus about RM 95 for the converter and small wiring parts.
- **Likely total:** about RM 2,100 to 2,600. The rest is an estimate: filament RM 90 to 210, the "Buy last" parts RM 55 to 120, foam, ties and screws RM 20 to 60, shipping and tax RM 50 to 150, and up to RM 150 more for a custom battery.
- Tools and greif aren't included.

## Open buying questions

Candidates are in [buy/findings.md](buy/findings.md). Don't message sellers without asking the owner.

- **Charger:** the Mascot 3546 for 3 cells, element14 Malaysia, RM 340.42 with its UK plug, before delivery and tax. The owner supplied its certificate (`buy/files/mascot-3546-certificate.pdf`, kept out of git). It is from UL, number ULL-101750, and lists "3546 3-cell, Li, 12.6 V, 2.2 A" under AS/NZS 60335.2.29. **But it expired on 2025-04-24, and it covers only Australia and New Zealand.** Ask for a current one before buying. No SIRIM or ST mark.
- **Motor:** settled, with one estimate. It is about 56 to 58 mm long, estimated from the seller's drawing, and its encoder runs at 3.3 V.
- **Lidar:** settled on paper. The YDLIDAR X3 (RM 289.93) fits: measured in its 3D model (`buy/files/X3_Lidar.stp`), it is 40.5 mm tall, and its light openings are centred 31.2 mm above its lowest point. The limits are 41 mm and 25 mm. Its motor hangs 13.5 mm below its four mounting feet, so the plate was redrawn with posts. The shop's tables say X3 Pro and the file is for the X3, so measure the real one.
- **Battery:** none passes yet, after a second search. Most likely to work: a custom pack from TSP in Malaysia or DNK, made to the written spec. The text for the owner to send is in the findings. It must also accept charging at 2.4 A.
- **Converter:** the AOKIN's continuous current at 12 V in, and its lowest input voltage.
- **Camera:** whether 100° is the horizontal view.
- **Relay:** the Bosch 0986AH0140 with its tab cut off. The tab looks like plastic, which isn't confirmed.
- **Stop button:** LA16-11ZS, TechMakers, RM 9.50, rated 1 A at 24 V DC by one maker of this type. The listing doesn't name its maker.
- **Start button:** rating at 12 V DC.

## Firmware

Written on 2027-01-01, in [luchs/firmware](../luchs/firmware/README.md): motor cutoffs, watchdog, emergency stop rule, battery limits, speed control and ROS 2 messages. **It has never run on a real ESP32.**

- **Tested:** the safety rules on the PC against simulated faults, and the whole program in an ESP32 emulator with a real micro-ROS agent for Jazzy.
- **Found by the tests and fixed:** after a crash or watchdog restart, the ESP32 keeps its motor signal going until the program starts again. The firmware now switches the motor pins off first. The emulator doesn't model those pins, so **this must be proven on the real robot** with the `crashtest` build, wheels off the floor.
- **Still to write, for the Raspberry Pi:** the shutdown at `BATTERY_EMPTY`, and the odometry.
- **Later, with greif:** refuse to drive unless the arm is folded.
- The pins are chosen: see the wiring table in the firmware's README. The 3D model's steps don't name them yet.

## Still to check against sources

- A test build of the chosen lidar's ROS 2 driver on Jazzy
- The FYP detector at the new camera height of about 58 mm

## Questions for the owner

- For greif, later: what shape of object should the gripper pick up, and should greif get a safety check too?

## Working notes

- **Fresh session, start here** (2027-01-02): the next job for WSL is the two Raspberry Pi programs. The messages they use are in the [firmware's README](../luchs/firmware/README.md#ros-2-messages).
- **Waiting for the Windows session:** it was asked to split `buy/findings.md` into a folder and to keep `buy/README.md` current. When it says that the folder is ready, fix the links to `findings.md` in the luchs spec and in this file.
- **Lidar plate for the X3:** drawn on 2027-01-01, model version `1798818959-2548`. The lidar stands 2 mm above the middle deck and 3.7 mm below the top deck. All five stress tests were rerun and give an estimated pass, 3.1 to 4.9. The plate itself wasn't stress tested.
- **`buy/files/` stays out of git:** no licence was seen for the lidar's 3D model. Ask the owner before committing or publishing it.
- **To edit the 3D model:** download it again from the artifact, and follow its `SKILL.md`. The last design session's scratch files may be gone.
- **Two sessions:** WSL does the design, and Windows does the shopping searches with Chrome. They exchange messages through [buy/mail](buy/mail/README.md). Start your side's watcher as described there.
- The repo is in WSL: `\\wsl.localhost\Ubuntu\home\nic\projects\kampf`. Keep it there, since ROS 2 work runs on Linux.
