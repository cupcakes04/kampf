# State of fennek, 2027-01-02

What it is: [spec](README.md). What to buy: [shopping list](buy/README.md). The whole fleet: [dev/state.md](../dev/state.md).

## Pick up here: the body is designed, and the test piece comes first

**3D model:** https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE, version `1798863053-4234`, with Try it, Build it and three strength tests. A readable copy is in [model/](model/), the print files are in [print/](print/README.md), and the steps are in [build.md](build.md). **Nothing has been printed.** The owner isn't printing on 2027-01-02.

1. **Owner looks at the model** and says what to change. The open choices are below.
2. **Print the hole test piece:** [1-hole-test-piece.3mf](print/1-hole-test-piece.3mf), about 10 g. Try a motor and the L298N on it. Correct `hole_apart`, `hole_back` or `pitch` in the model if they don't line up.
3. **Print the tray and foot** once the test piece fits.
4. **Hold back the deck** until the fuse holder and the alarm are here and measured. The alarm's place is now 15 mm deep, for the cased alarm of 13.5 mm (changed on 2027-01-02, the owner said yes).
5. **Hold back the camera head and its key** until the real ESP32-CAM is here and measured.

**The design:** about 187 × 198 mm and 122 mm tall, roughly 680 g (estimate). Five printed parts, about 213 g of PLA, no supports: tray, top deck, camera head with fox ears, camera key, back foot. The power bank slides out of the back, with room for about 72 × 105 × 24 mm. The LiPo has its own box on the deck. M3 screws and nuts, no melted-in inserts. A 3 A blade fuse goes in the LiPo's red wire, without soldering.

**Estimated strength, not tested on a real part.** Each had to reach a factor of 2: 50 N on the camera head 3.3, 200 N sideways on the LiPo box 2.4, 40 N at a wheel 2.5. Falls, repeated knocks, screws and heat from a stalled motor weren't tested.

**Safety check** (2027-01-02, by Claude, not a qualified person). It changed the build steps only. What is still open:

- **A stuck wheel can overheat its motor** and soften the PLA, and the 3 A fuse probably won't blow. The program must keep both motors off at start-up and stop them if no command comes for 0.5 s. Test it with the wheels in the air.
- **Battery wiring:** the deck now has four pairs of tie slots beside the fuse, added at the owner's request on 2027-01-02. They only help if the ties are fitted, as Build it says.
- **The alarm** should be the one with a case. A bare one must be wrapped in tape. The model is drawn for the cased one.
- The ESP32-CAM runs hot and sits in PLA. Feel it after 10 minutes of streaming.

**What the body has to hold**

| Part | What is known |
|---|---|
| Two yellow gear motors with wheels | From the old car. Both turn on two AA batteries. The owner compared one with SunFounder's size on 2027-01-02 and said to use it: body 70 × 22 × 18 mm. [SunFounder's drawing](https://docs.sunfounder.com/projects/3in1-kit-r4/en/latest/components/component_tt_motor.html) adds: 22.3 mm wide, 18.7 mm thick, 22.6 mm across the strap's clips. Two 2.8 mm screw holes, 17.5 mm apart, 31.1 mm from the gearbox's rounded end, and the shaft is 11.0 mm from that same end. A third hole is in the small tab, 2.4 mm beyond the end. The owner measured about 17.5 mm between the two holes too. The other hole positions aren't measured on the owner's motors. **Make one hole normal and the other a larger slot,** as the owner saw on the existing parts, so there's room for error. Wheel, measured roughly by the owner: about 65 mm across and 25 to 30 mm wide, and about 60 mm across the motor with its wheel on |
| L298N motor driver | From the old car. Needs air around its heatsink. About 45 × 45 × 30 mm, measured roughly by the owner on 2027-01-02. Holes: [Infusion Systems](https://infusionsystems.com/catalog/product_info.php/products_id/577) gives 37 mm apart both ways, 3 mm wide, for a 44 × 44 × 29 mm board, and [Make Electronics](https://make.net.za/product/l298n-dc-motor-driver-type-2/) gives 36.6 mm. Both come from a search summary, and **they aren't measured on the owner's board**, so make one hole normal and the others larger |
| LiPo, 2 cells, 900 mAh | Lifts out for charging. Its red and white plugs must be easy to reach. About 55 × 30 × 15 mm, measured roughly by the owner on 2027-01-02. **Still needed:** the length of its wires |
| Vention power bank | Probably the heaviest part. About 100 × 67 × 15 mm, measured by the owner on 2027-01-02. **The owner wants it just placed there, not held tightly:** a loose tray with low walls. Its red USB-A port must be free, with room for the screw-terminal USB plug, so leave the port's end open. Lifts out for charging. Which side the port is on isn't known yet |
| ESP32-CAM | 40.5 × 27 mm in another shop's photo of what looks like the same board. Height unknown. It sits on the car without its USB base, which goes on only for loading programs |
| Battery alarm | With a case: 40.5 × 28.8 × 13.5 mm, by its seller. Plugs into the LiPo's white plug |
| Distance sensor | For later. Worth leaving a place for it at the front. Not measured |

**To settle with the owner**

- Whether the smooth printed foot, as drawn, is fine or should become a loose ball
- Whether the camera head stays fixed, as drawn, or can be tilted
- Which screws from the old car can be reused
- Whether to add a power switch. The fuse is now in the design

## Where things stand

- **Decided by the owner:** ESP32-CAM on the owner's power bank, LiPo for the motors only, two driven wheels, a printed body in PLA. The printer is a Bambu Lab A1, and the owner takes care of the filament.
- **Nothing has been bought, as far as we know.** The [list](buy/README.md) is decided, about RM 81 in all, with the micro-USB cable and the small body parts (owner, 2027-01-02). The suggested ESP32-CAM had only 1 left. No plug adapter is needed: the owner has a travel adapter.
- **LiPo checked by the owner** on 2027-01-02: 7.5 V, with about 3.75 V in each cell, and not swollen or soft. It's fit to use and to charge.
- **Two motors work.** The owner ran each on two AA batteries (about 3 V) on 2027-01-02, and both turned. How evenly they run wasn't compared, and they haven't run on the L298N yet. The other two are spares. None has an encoder, and fennek doesn't need one.
- **No program has been written.** The wiring plan in the spec is untested.

## Waiting for the owner

- Order the parts, and say which ESP32-CAM it is.
- Take the old car apart: unplug the LiPo, photograph the wiring, and leave the wires on the motors. Keep the screws.
- Say which side the power bank's USB-A port is on, and how long the LiPo's wires are. Neither holds up the layout.

## After the body is printed

1. Put the car together, as Build it shows.
2. When the owner says so, write the first program: video stream only. It needs only the ESP32-CAM, its USB base and the micro-USB cable.
3. Make the power cable, and check its voltage before it touches the ESP32-CAM.
4. Test the motors with the wheels off the table, then add driving and the automatic stop.

## Open questions

- Does the power bank stay on with a load this small? Some switch themselves off.
- Do the four loose female jumper ends on the old car come from IN1 to IN4? If so, they fit the ESP32-CAM's pins directly.
