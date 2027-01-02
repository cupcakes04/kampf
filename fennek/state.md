# State of fennek, 2027-01-02

What it is: [spec](README.md). What to buy: [shopping list](buy/README.md). The whole fleet: [dev/state.md](../dev/state.md).

## Pick up here: the body is designed, and the test piece comes first

**3D model:** https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE, version `1798873043-3713`, with Try it, Build it and five strength tests. A readable copy is in [model/](model/), the print files are in [print/](print/README.md), and the steps are in [build.md](build.md). **Nothing has been printed,** and printing is on hold until the owner says so.

**Everything on the shopping list is paid: RM 107.32** (2027-01-02), in five orders, all with doorstep delivery. The owner says the delivery addresses are fixed. The Windows session checked each order on Shopee. Due by 5 January (RobotEdu, VIRAL DIY), 6 January (Macam Macam DIY, RC Hopez) and 12 January (the USB plug, from China).

- **Two parts changed to save on delivery:** the ESP32-CAM now comes from RobotEdu, and its camera model is random. The lever connector is now the CT-212. The owner said both are OK (2027-01-02).
- **No hex key to buy:** the screws need a 2 mm one, and the owner has Allen keys.

**An audit by a fresh agent** (2027-01-02) found nothing wrong on the list: [the report](../dev/audits/fennek-before-buying.md). The Windows session confirmed that the USB plug is male and that the micro-USB cable has a USB-A plug. **The owner checked the rest and said it's all OK** (2027-01-02): a 2 mm Allen key, the LiPo's red plug against the battery lead's photo, and a USB-A port on the laptop. Its corrections are now in the model and in build.md.

**Next, in this order:**

1. **Owner looks at the model** and says what to change. The open choices are below.
2. **Print the hole test piece:** [1-hole-test-piece.3mf](print/1-hole-test-piece.3mf), about 10 g. Try a motor and the L298N on it. Correct `hole_apart`, `hole_back` or `pitch` in the model if they don't line up.
3. **Print the tray and foot** once the test piece fits and the real USB plug is measured. Its place now has at least 1 mm of room, for a port 12 mm from the power bank's edge.
4. **Hold back the deck** until the fuse holder, the CT-212 and the alarm are here and measured. Check which end the alarm's − pin is on.
5. **Hold back the snout** until the distance sensor is measured to half a millimetre.
6. **Hold back the camera head and its key** until the real ESP32-CAM is here and measured.

**The design:** about 187 × 235 mm and 134 mm tall, roughly 760 g (estimate). Six printed parts, about 260 g of PLA, no supports: tray, top deck, snout with the distance sensor, camera head with fox ears, camera key, back foot. The power bank slides in from the back with its oval window up and its strap off. The breadboard lies on a shelf on the car's left. The LiPo has its own box on the deck, and the alarm lies flat behind it. M3 screws and nuts, no melted-in inserts. All six M3 × 30 are used, and the two M3 × 16 aren't needed any more.

**The LiPo's wires,** estimated from the owner's rough lengths. They asked for tolerance, so each was also checked as if 1 cm shorter:

| Wire | Path | Spare | Spare if 1 cm shorter |
|---|---|---|---|
| Red, 50 mm | 33 mm | 17 mm | 7 mm |
| White, 67 mm | 50 mm, or 55 mm if the alarm's − pin is at the far end | 17 or 12 mm | 7 or **2 mm** |

**What the car can see:** the owner found that the snout blocked too much of the camera, so the camera sits 12 mm higher since 2027-01-02. Measured in the model, it now sees 32° below level before the snout gets in the way (12° before), so a lens of up to about 110° should be clear. The real lens position isn't measured. **The camera keeps its upward tilt of 10°,** because the owner wants it to look for things higher up. The sensor looks straight ahead, about 5 cm above the floor, and can miss low things close to the car.

**Estimated strength, not tested on a real part.** Each had to reach a factor of 2. The front was strengthened on 2027-01-02, as the owner asked:

| Test | Factor |
|---|---|
| "Simulate crash", 160 N on the camera post | 2.5 for the tray (0.94 before), 2.1 to 2.7 for the head, 2.8 for the snout |
| Thumb on the camera, 50 N | 4.4 |
| Door sill, 40 N at a wheel | 2.3 |
| LiPo box, 200 N sideways | 3.3 from one side, 2.0 from the other |

A faster or heavier crash, falls, repeated knocks, screws and heat from a stalled motor weren't tested.

**Safety check** (2027-01-02, by Claude, not a qualified person). It changed the build steps only. **The distance sensor, its wiring and the stronger front came later and haven't had one.** Offer the owner a new one before the build. What is still open:

- **A stuck wheel can overheat its motor** and soften the PLA, and the 3 A fuse probably won't blow. The program must keep both motors off at start-up and stop them if no command comes for 0.5 s. Test it with the wheels in the air.
- **Battery wiring:** the deck now has four pairs of tie slots beside the fuse, added at the owner's request on 2027-01-02. They only help if the wires are tied down with string or ties, as Build it says.
- **The alarm** should be the one with a case. A bare one must be wrapped in tape. The model is drawn for the cased one.
- The ESP32-CAM runs hot and sits in PLA. Feel it after 10 minutes of streaming.

**What the body has to hold**

| Part | What is known |
|---|---|
| Two yellow gear motors with wheels | From the old car. Both turn on two AA batteries. The owner compared one with SunFounder's size on 2027-01-02 and said to use it: body 70 × 22 × 18 mm. [SunFounder's drawing](https://docs.sunfounder.com/projects/3in1-kit-r4/en/latest/components/component_tt_motor.html) adds: 22.3 mm wide, 18.7 mm thick, 22.6 mm across the strap's clips. Two 2.8 mm screw holes, 17.5 mm apart, 31.1 mm from the gearbox's rounded end, and the shaft is 11.0 mm from that same end. A third hole is in the small tab, 2.4 mm beyond the end. The owner measured about 17.5 mm between the two holes too. The other hole positions aren't measured on the owner's motors. **Make one hole normal and the other a larger slot,** as the owner saw on the existing parts, so there's room for error. Wheel, measured roughly by the owner: about 65 mm across and 25 to 30 mm wide, and about 60 mm across the motor with its wheel on |
| L298N motor driver | From the old car. Needs air around its heatsink. About 45 × 45 × 30 mm, measured roughly by the owner on 2027-01-02. Holes: [Infusion Systems](https://infusionsystems.com/catalog/product_info.php/products_id/577) gives 37 mm apart both ways, 3 mm wide, for a 44 × 44 × 29 mm board, and [Make Electronics](https://make.net.za/product/l298n-dc-motor-driver-type-2/) gives 36.6 mm. Both come from a search summary, and **they aren't measured on the owner's board**, so make one hole normal and the others larger |
| LiPo, 2 cells, 900 mAh | Lifts out for charging. Its red and white plugs must be easy to reach. About 55 × 30 × 15 mm, measured roughly by the owner on 2027-01-02. Its wires, measured roughly by the owner on 2027-01-02: **red plug about 5 cm, white plug about 6.7 cm** |
| Vention power bank | Probably the heaviest part. About 100 × 67 × 15 mm, measured by the owner on 2027-01-02. **The owner wants it just placed there, not held tightly:** a loose tray with low walls. Its red USB-A port must be free, with room for the screw-terminal USB plug, so leave the port's end open. Lifts out for charging. The port is on a short end, near a corner (the owner's photo, 2027-01-02). A carrying strap is at the other corner of that end |
| ESP32-CAM | 40.5 × 27 mm in another shop's photo of what looks like the same board. Height unknown. It sits on the car without its USB base, which goes on only for loading programs |
| Battery alarm | With a case: 40.5 × 28.8 × 13.5 mm, by its seller. Plugs into the LiPo's white plug |
| Distance sensor, HC-SR04 | Board about 45 × 20 mm, and its eyes stick out about 13 mm, measured roughly by the owner on 2027-01-02 |
| Mini breadboard | About 45 × 35 × 8 mm, measured roughly by the owner on 2027-01-02. It holds the sensor's resistors |

**To settle with the owner**

- Whether the smooth printed foot, as drawn, is fine or should become a loose ball
- Whether to add a power switch. The fuse is now in the design

## Where things stand

- **Decided by the owner:** ESP32-CAM on the owner's power bank, LiPo for the motors only, two driven wheels, a printed body in PLA. The printer is a Bambu Lab A1, and the owner takes care of the filament.
- **The parts are paid for and on their way:** see the [list](buy/README.md). No straps or cable ties: the owner uses rubber bands and string. No plug adapter is needed: the owner has a travel adapter.
- **LiPo checked by the owner** on 2027-01-02: 7.5 V, with about 3.75 V in each cell, and not swollen or soft. It's fit to use and to charge.
- **Two motors work.** The owner ran each on two AA batteries (about 3 V) on 2027-01-02, and both turned. How evenly they run wasn't compared, and they haven't run on the L298N yet. The other two are spares. None has an encoder, and fennek doesn't need one.
- **No program has been written.** The wiring plan in the spec is untested.

## Waiting for the owner

- When the ESP32-CAM arrives, say which camera it has.
- Print the test piece, when they want to.
- Take the old car apart: unplug the LiPo, photograph the wiring, and leave the wires on the motors. Keep the screws.

## After that

1. When the owner says so, write the first program: video stream only. It needs only the ESP32-CAM, its USB base and the micro-USB cable, so it doesn't have to wait for the body.
2. Put the car together, as [build.md](build.md) says. Check the power cable's voltage before it touches the ESP32-CAM, and check with the meter that red meets red on the battery lead.
3. Add driving and the automatic stop, and test them with the wheels in the air.

## Distance sensor and self-driving (2027-01-02)

**Decided by the owner:** add the HC-SR04, looking forward, and no encoders. **An agent drives fennek, not the owner by remote control.** It should learn from each run and prepare things that the next run builds on.

- **HC-SR04:** pins 2 and 3, the only comfortable ones left. The owner's looks like the older 5 V type (their photos: three chips on the back and a metal crystal on the front), so its Echo wire needs resistors, because 5 V can damage the ESP32-CAM.
  - Plan, not tested: Echo → 1 kΩ → pin 3, and from pin 3's side 2 kΩ to ground, on the owner's mini breadboard. Three 1 kΩ resistors are enough, two of them in a row for the 2 kΩ. **The owner has five** (2027-01-02). Power comes from the USB plug's screw terminals, with a second wire under each screw.
  - It has four wires on it already, with pins at the loose ends that fit a breadboard. **Their colours mislead:** orange is Vcc, white is Trig, **black is Echo and yellow is Gnd**.

**The driving plan. The owner is happy with it (2027-01-02):**

- **On the car, and never overridden:** stop when the sensor sees something close, and when no command comes for 0.5 s. Slow speed, short moves.
- **On the laptop:** a few simple moves, and a log of every run.
- **The agent** looks at the picture, picks the next short move, and afterwards writes down what it learned: how long a turn takes, a rough map, routes. Routes that work become normal code, and the agent steps in only when something unexpected happens.
- **Drift:** look again after every short move, and put printed AprilTags on the walls so that the camera can tell where the car is. Cheap encoders would give about 10 mm per count and no direction, and would take the last two awkward pins, 1 and 4. Reconsider them only if short moves turn out too uneven.
- **Limits:** one room, flat floor, slow, with the owner watching.

## Open questions

- Does the power bank stay on with a load this small? Some switch themselves off.
- Do the four loose female jumper ends on the old car come from IN1 to IN4? If so, they fit the ESP32-CAM's pins directly.
