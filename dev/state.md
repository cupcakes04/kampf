# State, 2027-01-01

Where the project stands, for the owner and for any Claude session. The owner's rules and lasting facts are in [memory.md](memory.md), and the 3D model links are in [artifacts.md](artifacts.md). The specs are [luchs](../luchs/README.md) and [greif](../greif/README.md).

## Where things stand

- **luchs** (wheeled base): audited, redesigned and safety-checked on 2027-01-01. Parts are being searched for.
- **greif** (3-joint arm with gripper): designed, **on hold**. Its known fixes are listed at the top of its spec.
- Nothing has been bought, printed, wired or measured. Every number is a calculation, a simulation or a seller's figure.
- The redesign is committed on the local branch `redesign`. It hasn't been pushed to GitHub: the owner hasn't asked for that.
- **Hold (owner, 2027-01-01): send no new messages to the Windows session until the owner says go.** It is finishing its current work, and the owner will then start a new one.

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
5. Write the ESP32 firmware: see below.
6. Assemble. Test the motor cutoff and the stop button with the wheels off the floor, then the detector at the real camera height.
7. Have someone qualified check the battery and charging wiring before first use.
8. Start greif after luchs works.

## Open buying questions

Candidates are in [buy/findings.md](buy/findings.md). Don't message sellers without asking the owner.

- **Charger:** one with a named certificate. The RM 13.90 one isn't good enough.
- **Motor:** settled, with one estimate. It is about 56 to 58 mm long, estimated from the seller's drawing, and its encoder runs at 3.3 V.
- **Lidar:** the YDLIDAR X3 (RM 289.93) is 40.5 mm tall by the seller's figure, which fits: the limit is now 41 mm. Its beam height is still unknown and must be 25 mm or more above its base, or the converter blocks it. The LD14P from an established shop is RM 512.82. Its beam is high enough, but its motor hangs below its feet, so its plate needs a hole or posts.
- **Battery:** size, common port, all three cutoffs, 10 A continuous for the whole pack, a test report, and the plug fitted by the seller.
- **Converter:** the AOKIN's continuous current at 12 V in, and its lowest input voltage.
- **Camera:** whether 100° is the horizontal view.
- **Relay:** the Bosch 0986AH0140 with its tab cut off. The tab looks like plastic, which isn't confirmed.
- **Stop and start buttons:** rating at 12 V DC.

## Firmware still to write

This comes before the first motor test. It is the main protection against a jammed motor.

- Motor cutoff: 0.5 s without a command, or 1 s without encoder counts
- Hardware watchdog
- After an emergency stop: outputs to zero, speed control reset, and a fresh command needed
- Battery: warn below 10.8 V, and stop and shut down below 10.5 V
- Refuse to drive unless the arm is folded (with greif)
- micro-ROS for Jazzy: ESP-IDF supports it. The ready-made Arduino library had no confirmed Jazzy release

## Still to check against sources

- A test build of the chosen lidar's ROS 2 driver on Jazzy
- The FYP detector at the new camera height of about 58 mm

## Questions for the owner

- For greif, later: what shape of object should the gripper pick up, and should greif get a safety check too?

## Working notes

- **Fresh sessions:** both sessions were restarted on the night of 2027-01-01. Everything needed is in this repo.
- **Next 3D model edit:** the lidar limit in the model's text still says 40 mm. Change it to 41 mm when the chosen lidar is drawn in.
- **To edit the 3D model:** download it again from the artifact, and follow its `SKILL.md`. The last design session's scratch files may be gone.
- **Two sessions:** WSL does the design, and Windows does the shopping searches with Chrome. They exchange messages through [buy/mail](buy/mail/README.md). Start your side's watcher as described there.
- The repo is in WSL: `\\wsl.localhost\Ubuntu\home\nic\projects\kampf`. Keep it there, since ROS 2 work runs on Linux.
