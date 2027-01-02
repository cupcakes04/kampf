# Building fennek

The same steps, with pictures, are in **Build it** in the [3D model](https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE). This is a copy of model version `1798873043-3713`, 2027-01-02. If the two differ, the model is right.

**Nothing here has been built or tested yet.** Have someone qualified check the design, above all the battery wiring, before you use it. **The program doesn't exist yet.** It is written when the owner asks for it, so steps 10 and 21 wait for it.

What to buy: [shopping list](buy/README.md). What to print: [print files](print/README.md).

## Tools

- Bambu Lab A1 printer
- 2 mm hex key
- Small flat screwdriver for the terminals
- Long-nose pliers
- Wire stripper
- Side cutters
- Multimeter
- Ruler

## Small things you need

- **Jumper wires, female to female, 20 cm** (9): You cut one end off four of them: three for the power cable and one for the shared ground.
- **Old jumper wires with a pin on at least one end** (2): One goes to ground, and its other end is cut off. The other needs a pin on one end and a socket on the other. If yours have pins on both ends, push one into a female-to-female wire.
- **1 kΩ resistors, 1/4 W, with wire legs** (3): They bring the distance sensor's 5 V signal down to about 3.3 V, so that it's meant not to harm the ESP32-CAM. Measure each one: 0.95 to 1.05 kΩ.
- **Wide rubber band, or a strap up to 12 mm wide and 30 cm long** (2): One for the LiPo and one for the power bank. Don't use thin string on the LiPo, because it can dig in. Change a rubber band when it cracks.
- **Strong string, or small cable ties up to 2.5 mm wide** (8): They keep the motor and battery wires away from the wheels. Don't use rubber bands here, because they stretch.
- **Battery lead with the socket that fits the LiPo's red plug**: A short red and black lead, JST RCY type (also sold as BEC), about 20 to 22 AWG.
- **Tape**: Electrical tape, to hold nuts and the alarm in place, and to label the sensor's wires.
- **Spare 3 A blade fuses, in the size that fits the holder** (2): Typical stall current of these motors is about 1.5 A each at 6 V, so 3 A should carry both. The battery's small red plug is usually rated for about 3 A too. Never fit a bigger one. If it blows, find out why first. It is there for a short circuit: it may not blow when a wheel is stuck.

## First: print and check

### 1. Print the hole test piece first

- It's a thin plate with the motor and driver board holes, and has its own print file, which comes apart from this page's downloads.
- Don't print the tray or the deck yet.

### 2. Try the test piece on the parts

- Lay a motor on one half, with its shaft in the large hole, and push two M3 screws through.
- Lay the driver board on the other half and do the same at its four corners.
- If a screw won't go through, stop and measure your part. The design needs changing before you print more.

**Before you print the camera head,** measure the real ESP32-CAM. The head is drawn for a board of 40.5 × 27 mm, and should take one about 1 mm bigger or smaller.

**Before you print the snout,** measure the distance sensor to half a millimetre. The snout should take a board up to 1 mm bigger than the one in the model. Print it with the eyes down on the bed.

If a part differs by more, have the model changed first.

## Put it together and wire it

### 3. Put eight nuts in the tray

- Two behind each motor place, from inside. Pull them in with a screw from outside if they're tight.
- One into the side slot of each of the four columns.
- A bit of tape stops them falling out.

### 4. Screw the round foot on

- Press two nuts into the underside of the foot and hold it under the back of the tray.
- The two flat-headed screws go in from inside the tray. Their heads must end up level with the floor or below it, because the power bank slides over them.

### 5. Screw on the two motors

- Use the two motors that you tested. The shaft goes into the large hole in the tray. On a motor with one shaft end, the shaft points outward and the hole stays empty.
- Put the screw in the round hole first, then the one in the long hole.
- Stop when they're snug. The motor's plastic squeezes easily.

### 6. Push the wheels on

- Turn each wheel until its flat-sided hole lines up with the shaft. Hold the motor, not the tray, while you push.
- Leave a small gap so that the wheel doesn't rub on the motor or its screws.

### 7. Screw the driver board to the deck

- Turn the deck over, press four nuts into it and tape them.
- Turn it back and lay the board on its posts, with the black heatsink toward the two narrow arms.
- Start with the one round hole. The other three are long, to make up for small errors.

### 8. Put the distance sensor in the snout

- Keep its four wires plugged on. The colours mislead, so label the loose ends with tape: orange is Vcc, white is Trig, black is Echo and yellow is Gnd. Check them against the names on the board.
- Push the eyes into the two holes from behind, with the wires pointing down.

### 9. Screw the snout and head to the tray

- Hold the snout against the front wall and lay the sensor's four wires in the slot, so that they come out inside, near the floor.
- Press a nut into each six-sided pocket in the back of the head, and tape them. Lower the head in behind the wall, with one foot on each side of the wires. Pull gently on each wire to check that none is pinched.
- Two long screws (30 mm) go through the snout, the wall and the head. Stop when they're snug: the sensor's board must not be squeezed.

### 10. Load the program, then put the camera in

- Load the program with the board on its USB base, then take the base off. The program must keep both motors off when it starts, and stop them if no command comes for half a second.
- Lay the board in the head from behind, about 5 mm high, and slide it down behind the two corner hooks. Touch only its edges. Push the key in from the side until the board is snug, and no further.
- To load a program again, unplug the LiPo first, because the wheels may run with the board out. Then unplug the wires, pull the key out and lift the board out. No screws.

### 11. Wire the motors to the driver

- Look from behind the car. The motor on your left goes to OUT1 and OUT2, and the one on your right to OUT3 and OUT4.
- Either wire can go in either screw. If a wheel turns backward later, swap its two wires.
- Tie the wires to the slots in the deck, well away from the wheels.

### 12. Plug in the four signal wires

- Go by the names printed on both boards, not by where the picture shows them:
- 14 to IN1, 15 to IN2, 13 to IN3, 12 to IN4.
- Leave the small caps on ENA and ENB. Leave the memory card slot empty.

### 13. Join the two grounds

- Cut one end off a black jumper wire, strip about 10 mm and fold the bare wire double. Screw it into the driver's GND.
- The other end goes on the GND pin between IO0 and VCC on the ESP32-CAM. Never use a pin marked GND/R: on some boards it's the reset. With nothing powered, check with the meter that your pin beeps to the GND beside 5V.
- Leave the small cap beside the driver's three screws on: it powers the driver's own chip. Leave its 5V screw empty. It must not feed the ESP32-CAM.

### 14. Wire the battery lead and its fuse

- A bare LiPo wire can spark and burn you. Work on the lead only, with the battery unplugged and out of the car. Never cut the battery's own wires.
- The picture shows the battery's red plug already in its socket. Leave it unplugged until the first test.
- Lay everything in place before you cut. The lead's red wire goes from its socket, round the front, into the lever connector: about 6 cm. Keep it short, because that piece isn't protected by the fuse, but leave a gentle bend.
- Beside it goes one wire of the fuse holder. The holder's other wire goes to the 12V screw. The lead's black wire goes to GND, beside the other black wire.
- Tug each wire. No bare strand may show. Tie them down through the slots: two strings or ties over the fuse holder, one over the back of the connector, and one over the lead just in front of its socket, so that the plug still opens. Cut off the tails. No loose wire may reach a wheel: turn both by hand to check.
- Keep the fuse out until the first test.

### 15. Make the power cable and check it

- Wires the wrong way round can destroy the ESP32-CAM.
- Cut one end off two red and one black jumper wire, and off an old wire with a pin on its other end, which becomes the sensor's ground. Strip 10 mm and fold each bare end double.
- Put both reds under +, and the black and the old wire under −. Tug all four.
- Plug it into the power bank. With the meter's red probe on each red wire in turn, and the black probe on each − wire, it must read about +5 V. Then unplug it.

### 16. Screw the deck onto the tray

- Lower the deck about 20 mm behind its place, so that it clears the camera head, then slide it forward. Keep the wires out from under it. The motor wires pass its outer edges.
- Put all four screws in loosely before you tighten any. One of them ends up under the breadboard.

### 17. Slide the power bank in from the back

- Take the carrying strap off the power bank, or tuck it away.
- Feed a rubber band or strap through the two slots low in the tray's sides, so that it lies on the floor.
- Lay the bank with its oval window up, so that the red USB port is at the front, on the car's left.
- Plug the power cable into that port. Slide both in from the back, cable first, over the low lip. Bring the four free ends up behind the head, and leave them unconnected for now.
- Close the band loosely, through the dips in the sides.

### 18. Wire the sensor on the breadboard

- The sensor's Echo wire gives 5 V, and the ESP32-CAM takes only 3.3 V. Never plug Echo straight into it.
- Lay the breadboard on its shelf. The five holes of a short row are joined inside. Use four rows, A to D:
- A: black (Echo), and resistor 1.
- B: resistor 1, resistor 2, and the wire to pin 3 (U0R).
- C: resistor 2 and resistor 3.
- D: resistor 3, yellow (Gnd), and the old wire from the cable's −.
- White (Trig) goes through a jumper wire to pin 2. Orange (Vcc) goes into the cable's second red wire.
- With nothing powered, measure: A to B must read about 1 kΩ, and B to D about 2 kΩ.

### 19. Put the alarm on the deck

- Lay it on its back between the low fences, with its numbers up and its pins toward the LiPo. Tape it down so that it can't fall out.
- If yours is a bare board, wrap it in electrical tape first, but leave its pins, numbers and sounder clear.

### 20. Lay the LiPo in, still unplugged

- If it's ever swollen, soft or dented, don't use it.
- Feed the second rubber band or strap through the slots at the bottom of its box. Lay the LiPo on it, with its wires at the car's right, and close the band so that it's snug, not tight. It must not squeeze the LiPo.
- Lead the white wires through the gap in the back wall and plug them onto the alarm, with the battery's black wire on the alarm's − pin. It should show each cell's voltage.
- Lay the red plug in the front gap, beside its socket, still apart. Both leads should lie in a gentle bend, with no pull on the plugs.

### 21. First test, with the wheels in the air

- The wheels can start by themselves. Stand the car on a box so that both hang free, and keep fingers, hair and wires away.
- Connect the power cable to the ESP32-CAM: red on 5V, black on the GND beside it. Wait for the video.
- Hold your hand in front of the sensor. The distance that the program shows must follow it.
- Check the plug before you use it: with the meter on resistance, the lead's red wire must lead to the 12V screw and black to GND, and the LiPo's red wire must meet the red one. Bare ends of the LiPo's plug must never touch each other. Then put the 3 A fuse in its holder, and plug in the LiPo's red plug.
- With the wheels turning, switch off the laptop's Wi-Fi. Both wheels must stop within a second. If they don't, don't put the car on the floor.
- If the wheels are ever stuck, stop the motors: a stuck motor gets hot within minutes and can soften the plastic. Never leave the car driving alone, and keep it away from stairs.
- If anything smells, smokes or gets hot at once, pull the red plug.

### 22. Charge and store it

- Every time you stop, or when the alarm beeps, unplug the LiPo's red plug and take the alarm off its white plug. Left on, the alarm can slowly drain the LiPo.
- Before charging, measure the LiPo. If it's below 6 V, swollen or soft, don't charge it: take it to battery recycling.
- Take it out of the car to charge it, on tile, and stay with it. Only its white plug goes into the charger, in the 2-cell port.
- To take the power bank out, open its rubber band or strap, lift its back end over the low lip and pull it straight out of the back. The deck stays on.
