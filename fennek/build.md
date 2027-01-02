# Building fennek

The same steps, with pictures, are in **Build it** in the [3D model](https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE). This is a copy of model version `1798864940-0475`, 2027-01-02. If the two differ, the model is right.

**Nothing here has been built or tested yet.** Have someone qualified check the design, above all the battery wiring, before you use it. **The program doesn't exist yet.** It is written when the owner asks for it, so steps 9 and 19 wait for it.

What to buy: [shopping list](buy/README.md). What to print: [print files](print/README.md).

## Tools

- Bambu Lab A1 printer
- 2 mm hex key for the listed screws, or a small cross-head screwdriver for the old car's
- Small flat screwdriver for the terminals
- Long-nose pliers
- Wire stripper
- Side cutters
- Multimeter
- Ruler

## First: print and check

### 1. Print the hole test piece first

- It's a thin plate with the motor and driver board holes, and has its own print file, which comes apart from this page's downloads.
- Don't print the tray or the deck yet.

### 2. Try the test piece on the parts

- Lay a motor on one half, with its shaft in the large hole, and push two M3 screws through.
- Lay the driver board on the other half and do the same at its four corners.
- If a screw won't go through, stop and measure your part. The design needs changing before you print more.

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

### 8. Screw the head to the tray

- Press a nut into each six-sided pocket in the back of the head, and tape them.
- Lower the head in behind the sloping front wall. The two screws go in from the front, through the wall and the head.

### 9. Load the program, then put the camera in

- Load the program with the board on its USB base, then take the base off. The program must keep both motors off when it starts, and stop them if no command comes for half a second.
- Lay the board in the head from behind, about 5 mm high, and slide it down behind the two corner hooks. Touch only its edges. Push the key in from the side until the board is snug, and no further.
- To load a program again, unplug the LiPo first, because the wheels may run with the board out. Then unplug the wires, pull the key out and lift the board out. No screws.

### 10. Wire the motors to the driver

- Look from behind the car. The motor on your left goes to OUT1 and OUT2, and the one on your right to OUT3 and OUT4.
- Either wire can go in either screw. If a wheel turns backward later, swap its two wires.
- Tie the wires to the slots in the deck, well away from the wheels.

### 11. Plug in the four signal wires

- Go by the names printed on both boards, not by where the picture shows them:
- 14 to IN1, 15 to IN2, 13 to IN3, 12 to IN4.
- Leave the small caps on ENA and ENB. Leave the memory card slot empty.

### 12. Join the two grounds

- Cut one end off a black jumper wire, strip about 10 mm and fold the bare wire double.
- Screw it into the driver's GND. The other end goes on a free GND pin of the ESP32-CAM.
- Leave the driver's 5V screw empty. It must not feed the ESP32-CAM.

### 13. Wire the battery lead and its fuse

- A bare LiPo wire can spark and burn you. Work on the lead only, with the battery unplugged and out of the car. Never cut the battery's own wires.
- Cut the lead's red wire to about 4 cm, because the part before the fuse isn't protected.
- The lead's red wire goes into the lever connector, with one wire of the fuse holder. The holder's other wire goes to the 12V screw. The lead's black wire goes to GND, beside the other black wire.
- Tug each wire. No bare strand may show. Tie them down through the slots beside them: two strings or ties over the fuse holder, one over the connector's back end, and one over the lead just behind its socket, so that the plug still opens. Cut off the tails. No loose wire may reach a wheel: turn both by hand to check.
- Keep the fuse out until the first test.

### 14. Make the power cable and check it

- Wires the wrong way round can destroy the ESP32-CAM.
- Cut one end off a red and a black jumper wire, strip 10 mm and fold the bare wire double. Screw red into + and black into −, and tug both.
- Plug it into the power bank. With the meter's red probe on the red wire, it must read about +5 V. Then unplug it.

### 15. Screw the deck onto the tray

- Lower the deck about 6 mm behind its place, so that it clears the camera head, then slide it forward. Keep the wires out from under it. The motor wires pass its outer edges.
- Put all four screws in loosely before you tighten any.

### 16. Slide the power bank in from the back

- Feed a rubber band or strap through the two slots low in the tray's sides, so that it lies on the floor.
- Plug the power cable into the power bank's red USB port. Slide both in from the back, cable first, over the low lip. Bring the cable's two free ends up behind the head, and leave them unconnected for now.
- Close it loosely, through the dips in the sides.

### 17. Put the alarm on the deck

- If the alarm is a bare board, wrap it in electrical tape first, but leave its pins, numbers and sounder clear.
- Stand it between the two low fences, with its numbers toward the back. Tape it down so that it can't fall out.

### 18. Lay the LiPo in, still unplugged

- If it's ever swollen, soft or dented, don't use it.
- Feed the second rubber band or strap through the slots at the bottom of its box. Lay the LiPo on it, and close it so that it's snug, not tight. It must not squeeze the LiPo.
- Plug the alarm into the white plug, with the battery's black wire on the alarm's − pin. It should show each cell's voltage.

### 19. First test, with the wheels in the air

- The wheels can start by themselves. Stand the car on a box so that both hang free, and keep fingers, hair and wires away.
- Connect the power cable to the ESP32-CAM: red on 5V, black on GND. Wait for the video.
- Check the plug before you use it: with the meter on resistance, the lead's red wire must lead to the 12V screw and black to GND, and the LiPo's red wire must meet the red one. Then put the 3 A fuse in its holder, and plug in the LiPo's red plug.
- With the wheels turning, switch off the laptop's Wi-Fi. Both wheels must stop within a second. If they don't, don't put the car on the floor.
- When you drive, let go if the wheels are stuck: a stuck motor gets hot within minutes and can soften the plastic. Never leave the car driving alone, and keep it away from stairs.
- If anything smells, smokes or gets hot at once, pull the red plug.

### 20. Charge and store it

- Every time you stop, or when the alarm beeps, unplug the LiPo's red plug and take the alarm off its white plug. Left on, the alarm can slowly drain the LiPo.
- Before charging, measure the LiPo. If it's below 6 V, swollen or soft, don't charge it: take it to battery recycling.
- Take it out of the car to charge it, on tile, and stay with it. Only its white plug goes into the charger, in the 2-cell port.
- To take the power bank out, open its rubber band or strap, lift its back end over the low lip and pull it straight out of the back. The deck stays on.
