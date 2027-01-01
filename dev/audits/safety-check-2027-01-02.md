# luchs safety check of the new wiring, 2027-01-02

A fresh session checked the low-solder wiring (model version `1798821883-f965`): the wiring steps, the stop circuit, the charging path and the firmware's reaction to loose wires. The owner approved the changes, and they are in model version `1798823568-eaa6` and the firmware. **The text below describes the wiring before them.** The check can miss things, and nothing has been built. **Have someone qualified check the battery and charging wiring before first use.**

## Verdict

**The main circuit is right: no short, and the fuses are in the right places.** S1 to S4 had to be changed before wiring. The only new part is a few crimp splices (S5).

## Found

| # | Fault | How bad | Proposed fix | Decision |
|---|---|---|---|---|
| S1 | **The stop button's two wires sit side by side in the 4-pin cable.** If they touch, pressing STOP does nothing. The steps wrongly say this order prevents that | Must fix | New order: PLUS, SHARED, unused, COIL PLUS. Join START and STOP with a short wire inside the box | Done in the steps and spec |
| S2 | **A loose wire between the plug-in board and the motor driver could make a wheel run at full speed.** The firmware doesn't notice. Before, the resistors were soldered at the driver, which prevented this | Must fix | Test the driver, test with the wires pulled at its end, and add a runaway rule to the firmware | Done: firmware rule, two tests and tape. Measure the real driver |
| S3 | **A loose wire at ESP32 pin 35 can hide the stop button from the firmware.** The robot could then jump when START is pressed | Must fix | Check the status message every session while STOP is pressed | Done: in the tests and the session check |
| S4 | The steps don't say what to do with the other thin wires in the cut USB-C lead. One touching plus could damage the computer | Must fix | Cover each one separately with heat-shrink | Done in the steps and spec |
| S5 | The plugs found have 15 cm of wire on each half. The stop box needs about 16 cm without slack | Should fix | Lengthen the box's wires with crimped splices inside the box | Done: splices are on the shopping list |
| S6 | The steps don't say which motor goes to which side of the driver | Should fix | Left motor to M1A and M1B, right motor to M2A and M2B, as in the firmware | Done in the steps |
| S7 | PLUS and MINUS are identical connectors, side by side | Minor | Red tape on PLUS, black on MINUS | Done in the steps |
| S8 | The firmware's README has you turn the wheels by hand, without pressing STOP first. That could switch the relay on | Minor | Add "press STOP first" to tests 3 and 5 | Done in the firmware's README |

## Details

**S1, stop cable.** Every single break and every short between neighbouring wires was simulated.

| Fault | Order now | Proposed order |
|---|---|---|
| Any one wire breaks | Motors off | Motors off |
| Wires 1 and 2 touch | Motors get power without START | The same |
| Wires 2 and 3 touch | No effect | No effect |
| Wires 3 and 4 touch | **STOP does nothing** | No effect |

It needs no extra solder joints. Cover both cut ends of the unused wire. In the new order, the firmware still keeps the wheels still if 1 and 2 touch, until a new command comes. To catch that fault, the session test needs one more line: after STOP is released, the motors must stay without power until START.

**S2, motor driver.** In the [MDD3A's datasheet](https://cdn.shopify.com/s/files/1/0176/3274/files/MDD3A_Datasheet.pdf), 1.7 V or more counts as "on", and nothing is said about an unconnected input. So whether a loose input really switches on is **unknown**. If it does, the real firmware code, run on a simulated motor, let the wheel go 2 m in 5 s with no command and still said `READY`.

1. **When the driver arrives:** with nothing connected, measure from each of M1A, M1B, M2A and M2B to GND. A steady reading of some kΩ suggests that it has its own resistors, and the risk is small.
2. **In the wheels-off-the-floor test:** also pull each signal wire at the **driver's** end. The steps only test the ESP32's end.
3. **In the firmware:** if a wheel turns while it should stand still, switch **both** of its inputs on. The datasheet says that brakes the motor. **Done:** in the simulation, the wheel is braked after 0.5 s, and runs up to about 25 cm before that. Never tried on a real motor.
4. Tape the plugs down at the driver.

**S3, pin 35.** An unconnected ESP32 input can read anything. The steps say a loose wire should stop the motors. That is true at the lever connector, but not at the ESP32's end. In a simulation where the pin kept reading 12 V, a STOP of up to about 1.4 s followed by START made the wheels jump to 0.4 m/s, because the computer was still sending its old speed. With a longer STOP, the jam rule caught it. STOP itself still works.

The fix is a check: **while STOP is pressed, `/base_status` must say `NO_SUPPLY`.** If it doesn't, don't drive.

**S5, cable length.** Measured in the 3D model: about 16 cm from the stop button to below the middle deck, and about 13 cm from there to PLUS and COIL PLUS. So the robot's half is long enough, with little slack.

## Checked and found right

- **Main circuit:** START switches the relay on, it holds itself, and STOP or a broken wire drops it. START can't feed the motors directly.
- **Diodes:** both point the right way in the steps. The one across the coil would short the battery if fitted backwards, so the "check the stripe twice" warning matters.
- **Current:** both motors jammed (4.8 A) plus a fully loaded computer (about 2.7 A) is about 7.5 A, under the 10 A fuse. This is without the arm.
- **Charging:** the charger gives at most 2.4 A, under its 3 A fuse, and the charge passes the 10 A fuse too. The socket is live with the switch off, as the steps say.
- **Lever connectors:** the count is right, and no connector has more wires than holes. The WAGO 221 type is rated 32 A and takes soft wire from 0.14 mm². A jumper wire folded double is only just thick enough, so tug each one.
- **Plug-in board:** no motor current passes through it, and no row needs more than its five holes. If a link between two ground rows comes loose, the measuring resistors make the firmware stop the motors.
- **Motor driver:** its terminals and pins match the 3D model. Both inputs low is a brake.
- **Firmware:** its own 605 checks pass.

## Still open from the last check

- **One relay:** if it sticks, STOP does nothing. The main switch still cuts everything. Test STOP every session.
- **The firmware has never run on a real ESP32.**

## Not checked

Real parts, heat, vibration, the order of the converter's terminals, whether the motor's cable fits the jumper wires, and the arm.
