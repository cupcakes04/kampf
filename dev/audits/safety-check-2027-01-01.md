# luchs safety check, 2027-01-01

A fresh reviewer checked the redesigned luchs (model version `1798815006-ad41`), its wiring steps, the spec and the candidate parts. The changes below are in version `1798815875-e451`. The check can miss things, and nothing has been built. **Have someone qualified check the battery and charging wiring before first use.**

The main circuit traced correctly, with no immediate short.

## Found and changed

| # | Fault | Change |
|---|---|---|
| 1 | The motors' resettable fuses (1.1 A hold, 2.2 A trip) might never trip on a jammed motor, which could soften its bracket within minutes | 0.75 A hold and 1.5 A trip, for a motor that stalls at about 2.4 A. Measure the real stall current first. They still take roughly half a minute, so the firmware cutoff is needed |
| 2 | The 5 V side had no fuse. The converter can give 15 A, and the computer's lead is rated 5 A | A 7.5 A fuse in the 5 V plus wire, at the converter |
| 3 | The steps didn't say how to fit the battery's plug to live bare wires | The seller fits the plug, with enclosed contacts on the battery's half. Otherwise, one wire at a time |
| 4 | The converter's terminals were covered only by tape, with bare wire under the screws | A printed cover with a slot for each wire, and fork terminals |
| 5 | The battery was plugged in before the robot was closed | It's plugged in last, and unplugged before any deck is opened |
| 6 | The steps ran the motors before the firmware's cutoffs existed | The steps now say not to press START until the firmware has them |
| 7 | The lower motor fuse hung about 7 to 8 mm from plastic, and the rule is 10 mm | Both fuses raised 5 mm, and turned with their flat sides toward the post |

Smaller changes to the steps: how to test the diodes, which half of the 3-pin plug goes on the robot, a switch's lamp terminal, the motor driver's minus wire, and where to charge.

## Still open

- **The firmware doesn't exist yet,** and it is the main protection against a jammed motor.
- **The emergency stop has one relay.** If it sticks, or its wires short together, the button does nothing. Test it at the start of every session. The main switch still cuts everything.
- **Stairs:** the robot can't sense them.

## Parts not to buy as listed

- **Charger at RM 13.90:** no certificate named, and the title says both 1 A and 2 A.
- **Battery (Vinustore):** only if the seller confirms 10 A continuous for the whole pack, the test report and the cutoffs.
- **Stop button (FILN):** no DC rating stated.
- **15 A fuses** that come with the fuse holder kit: throw them away.

## Not checked

Real parts, the order of the converter's terminals, heat by simulation, drops, and the arm.
