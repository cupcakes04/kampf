# luchs design audit, 2027-01-01

An independent check of [luchs/README.md](../../luchs/README.md), [state.md](../state.md) and the two 3D models, made before any part is bought. greif was checked only where it affects luchs or safety.

"Line 200" below means a line in `luchs/README.md` unless another file is named. "Build it" means `project/build_it.tab.txt` in the luchs model, version `1798811980-495f`. Both models were at the versions listed in state.md.

> **After the audit:** the owner approved a redesign on 2027-01-01. The "Decision" column says what was done. The text below describes luchs **before** the redesign, at model version `1798811980-495f`.

## Verdict

**You can start searching now for about two thirds of the list. Don't buy a 5 V converter yet, and change five other rows before searching for them.** No fault was found that makes the stop circuit unsafe as drawn. The list will probably cost more than RM 1,000: see [Cost check](#cost-check).

| Rows | What to do |
|---|---|
| Lidar, front cameras, ESP32, motor driver, charger, fuse and holder, charging connector, stop button, start button, relay, small wiring parts, wire and connectors | **Search now.** Small wording additions are in A12, A13 and A20 |
| Battery, wheel motor, power switch | **Change the wording first** (A2, A3, A4), then search |
| Onboard computer | **Owner decides first** (A6, A7). It takes the largest share of the money |
| Step-down converter | **Don't buy** until A1 is settled |
| USB hub | **Don't buy.** luchs probably doesn't need one (A5) |
| "Buy last" table | Keep waiting for the motors, as planned. See A10 for the resettable fuses |

## Triage table

Severity: **Blocker** = unsafe, or would cause a wrong purchase. Count: 1 Blocker, 14 Should fix, 8 Minor.

| ID | Finding | Severity | Settle | Proposed fix | Decision |
|---|---|---|---|---|---|
| A1 | The 5 V converter requirement is too weak, and a strong enough one may not fit or stay cool where it is drawn | Blocker | Before buying | Ask for 8 A continuous, and give it a bigger, cooler place | Done: one 15 A converter, moved to the middle deck in open air |
| A2 | The battery row doesn't ask for over-discharge or short-circuit protection, and nothing on the robot warns of a low battery | Should fix | Before buying | Add both to the row. Let the ESP32 measure the battery voltage | Done in the spec and wiring |
| A3 | The example motor fails its own torque requirement, and the row leaves out the shaft and encoder details | Should fix | Before buying | Ask for stall torque, shaft length and a 3.3 V encoder. Allow 70 mm length | Done in the spec. 70 mm allowed |
| A4 | Small 19 × 13 mm rocker switches are normally rated for AC, not 10 A DC | Should fix | Before buying | Use a 12 V DC car switch and redraw the opening | Done: round 20 mm car switch, opening redrawn |
| A5 | The documents disagree on whether a hub is needed | Should fix | Before buying | Choose a board with four USB-A ports, and add a hub only with the arm | Done: no hub for luchs |
| A6 | The full list costs roughly RM 1,430 to RM 2,540 | Should fix | Before buying | Owner chooses the computer and what may go over budget | Going over RM 1,000 is OK |
| A7 | The computer advice is out of date on speed, software support and price | Should fix | Before buying | Update it as described below | Raspberry Pi 5 chosen. 8 GB |
| A8 | Parts needed for a working robot are missing from "To buy" | Should fix | Before buying | Add the list below | Done: added to "To buy" |
| A9 | The ESP32 can't tell that stop was pressed, so the robot may jump when START is pressed | Should fix | Before power-on | Two resistors and one firmware rule | Wiring and rule added. The measuring pins must be analog, because 2.2 V is too low for a digital high. Firmware written on 2027-01-01 |
| A10 | The resettable motor fuses may not trip, and there is no room for them where the steps put them | Should fix | Before power-on | Treat the firmware as the only real protection, and name a place for them | Done: placed at the front right. Later changed to 0.75 A hold and 1.5 A trip by the [safety check](safety-check-2027-01-01.md) |
| A11 | The ESP32's USB plug has about 10 mm of room, and is fitted after it is covered | Should fix | Before printing | Move or turn the board, and plug it in earlier | Done: about 60 mm of room, and plugged in earlier |
| A12 | The "motors off at start-up" resistors only work with some drivers and some ESP32 pins | Should fix | Before buying | Add a line to the driver row, and fix the pin list | Done in the spec and wiring |
| A13 | A 42 mm lidar and 5 mm arm bolts leave no gap | Should fix | Before buying | Limit the lidar to 40 mm, or the bolts to 3 mm | luchs: done, lidar limited to 40 mm. greif: 16 mm bolts, to do with greif |
| A21 | The arm's shoulder servo would hold more than its rated load at full reach | Should fix | With greif | Limit the time at full reach, or choose a stronger servo | With greif |
| A22 | The arm can't share the 10 A supply at full current | Should fix | With greif | Its own fused branch and a current limit, fed from the stop relay | With greif |
| A14 | The robot rocks about 1° between its casters | Minor | Before printing | Reduce the gap, or move weight forward | Gap cut to 1 mm. The balance point stays over the axle |
| A15 | A level camera sees only the lower 0.73 m of a person at 0.9 m | Minor | Before power-on | Start with the full 15° tilt | Done: starts at 15° |
| A16 | The documents disagree on 5.0 V or 5.1 V, and a Raspberry Pi 5 needs a setting changed | Minor | Before power-on | One wording, and one line in the setup steps | Done in the spec and steps |
| A17 | The ready-made Arduino library for micro-ROS has no confirmed Jazzy release | Minor | Before power-on | Plan for the ESP-IDF component | Done: the firmware uses the ESP-IDF component |
| A18 | A few single faults stop the emergency stop from working, without any sign | Minor | Before power-on | Test the stop button at the start of every session | Test added to the steps and the safety rules |
| A19 | The mass leaves out cables and wiring | Minor | Before printing | Use 2.8 kg, not 2.56 kg | Done in the spec |
| A20 | Many charging connector sets have the pins on the wrong half | Minor | Before buying | Ask the seller for a photo of the panel half | Done in the spec |
| A23 | The 22 mm tipping margin shrinks to about 6 mm when moving | Minor | With greif | Make "fold before driving" a software rule | Rule added to the spec. Software still to be written |

## Questions for the owner

1. **Computer and budget (A6, A7).** Is about RM 1,430 to RM 2,250 acceptable (the range with a 4 GB Raspberry Pi 5), or should luchs use a cheaper computer and do the heavy work on your PC?
2. **Computer type (A7).** Is the free CPU from an NPU worth a less certain software setup, or do you prefer the Raspberry Pi 5's official Ubuntu support?
3. **Hub (A5).** Is it fine to leave the hub out until the arm is built?
4. **Converter (A1).** One 8 A converter in a new place, or two smaller ones?

## Cost check

These are rough figures for the whole luchs list. Only the prices with a source were looked up. The rest are my estimates, and Shopee and Lazada prices weren't available to me. Dollar prices use RM 4.18 per US dollar, the mid-December 2026 rate. Shipping and import tax are only roughly covered.

| Group | Low (RM) | High (RM) | Basis |
|---|---|---|---|
| Computer with cooler, memory card and 5 V lead | 542 | 887 | Raspberry Pi 5: 4 GB at RM 482, 8 GB at RM 767 ([price article](https://productnation.co/my/32517/raspberry-pi-5-price-malaysia-fjBy/), Cytron, 22 December 2026). Extras estimated |
| Lidar | 250 | 310 | [Waveshare D200](https://www.waveshare.com/product/robotics/drivers-sensors/d200-lidar-kit.htm), US$54.99, about RM 230 before shipping. An LD06 kit was RM 310.52 at RS Malaysia (search summary) |
| Two motors with encoders | 90 | 160 | US$12.50 to US$18.88 each at [RobotShop](https://www.robotshop.com/products/dyna-engine-12v-107rpm-brushed-dc-gear-motor-37d-w-encoder). Low end estimated |
| Battery | 80 | 160 | Estimate. A 3000 mAh pack was RM 65 (search summary) |
| Two cameras | 80 | 160 | Estimate |
| ESP32 | 20 | 35 | Estimate |
| Motor driver | 39 | 39 | RM 39.06 at [Cytron](https://my.cytron.io/p-3amp-4v-16v-dc-motor-driver-2-channels) |
| Converter | 20 | 45 | Estimate |
| Certified charger | 25 | 60 | Estimate |
| USB hub | 0 | 50 | Zero if A5 is accepted |
| Fuses, switch, connectors, buttons, relay, wire | 93 | 200 | Estimate |
| "Buy last" table | 55 | 120 | Estimate |
| Filament, about 1.25 kg in three colours | 90 | 210 | Estimate. Three colours means three rolls, and one colour is cheaper |
| Cables, foam, ties and other extras (A8) | 50 | 100 | Estimate |
| **Total** | **about 1,430** | **about 2,540** | |

**What drives the cost:** the computer is the largest item, then the lidar. Together they are about half. Everything else adds up to roughly RM 640 to RM 1,340.

**Ways to spend less, without dropping a safety fix:**

- Buy a used computer, if the seller shows it booting. The spec already allows this.
- Use a cheap board on the robot, and run mapping, navigation and detection on your PC over Wi-Fi. This changes the "onboard" requirement, and the robot must stop when Wi-Fi drops. The 0.5 s cutoff already covers that.
- Print everything in one colour.
- Leave out the hub.

The safety fixes here are cheap. The resistors for A2 and A9 cost about RM 1 in total. Don't save money on the battery, the charger or the switch.

## Details

### A1. 5 V converter (Blocker)

**What the documents say.** Line 201 asks for a fixed 5 V converter, "5 A continuous or more", no taller than 15 mm. State.md already holds this row back. The model draws a 51 × 26 mm board under the computer.

**What I found.**

- The computer may take up to 5 A. The lidar takes up to 0.3 A ([Waveshare](https://www.waveshare.com/product/robotics/drivers-sensors/d200-lidar-kit.htm)). Two cameras and the ESP32 add roughly 0.6 to 1.0 A (estimate), and the arm camera adds more later.
- Worst case with a separately powered hub: about 6.1 to 6.7 A. A 5 A converter is too small for that.
- With a Raspberry Pi 5 and no hub, 5 A is just enough on paper, because the 5 A supply rating includes up to 1.6 A for USB devices ([Raspberry Pi white paper](https://pip-assets.raspberrypi.com/categories/685-app-notes-guides-whitepapers/documents/RP-009856-WP-1-USB%20Power%20delivery%20on%20Raspberry%20Pi%205.pdf), search summary). That leaves no spare.
- A sealed 5 V 10 A module found in the search measures about 46 × 32 × 18 mm (search summary). The drawn space is 26 mm wide. The boards sit 25.5 mm above the floor and the computer's plate starts at 42 mm, so there is only 16.5 mm of height.
- At 6.7 A and 90% efficiency, the converter gives off about 3.7 W. A 15 mm tall one would have 1.5 mm of air above it, inside PETG parts that soften at about 80 °C.

**Confidence:** calculated. I tried to disprove this one. It is only avoided by pairing a Pi 5 with no hub and a converter that truly delivers 5 A, which seller ratings often don't.

**Fix.** Ask for "fixed 5 V (5.0 to 5.2 V), 8 A continuous or more, 9 to 13 V input", and remove the 15 mm limit until the part has a new place. Options:

- **One 8 to 10 A module** in a more open spot, such as the left rear. About RM 20 to RM 45 (estimate). Simplest wiring.
- **Two converters:** one for the computer, one of 3 A for the USB devices. About RM 15 to RM 25 more (estimate). Each runs cooler, and a fault in one leaves the other working.

### A2. Battery protection and low-battery warning

**What the documents say.** Line 180 asks for a protection board with "overcharge cutoff and cell balancing".

**What I found.** It doesn't name over-discharge cutoff or short-circuit protection. Recharging cells that were drained too far is a fire risk. Most 3S boards include both, so a wrong purchase is unlikely, and I lowered this from Blocker for that reason. But the shopper is told to check only what is written.

Nothing on the robot measures the battery either. When the protection board cuts out, the computer loses power without warning, which can damage its memory card.

**Confidence:** confirmed from the text and the wiring steps.

**Fix.** Add "over-discharge cutoff and short-circuit protection" to the row. Add a 47 kΩ and a 10 kΩ resistor from the switched battery line to an ESP32 analogue pin (2.2 V at 12.6 V), and have the firmware stop driving and warn at about 10 V.

**The size limit is realistic.** One protected 5200 mAh 3S2P pack is listed at 70 × 56 × 37 mm (KeepPower, search summary), inside the 73 × 60 × 40 mm limit. Its current rating wasn't shown, so still ask for 10 A continuous.

### A3. Wheel motor

**What the documents say.** Line 178 asks for 1.2 kg·cm rated torque and gives the JGB37-520 as the example. It notes that one listing is only 0.84 kg·cm.

**What I found.**

- That example is listed at 107 rpm, 0.84 kg·cm at 0.15 A, and **stall** at 3 kg·cm and 1.2 A ([Seeed](https://www.seeedstudio.com/Geared-Motor-ASLONG-JGB37-520-107RP-p-2167.html)). Another seller gives 0.15 kg·cm for what looks like the same motor (search summary). "Rated torque" can't be compared between sellers.
- My torque figures agree with the spec's: 0.57 and 1.19 kg·cm at 3.5 kg. Those use 3% rolling resistance. Steel ball casters on carpet can be much worse:

| Torque per wheel, 3.8 kg robot (kg·cm) | 3% | 6% | 10% |
|---|---|---|---|
| Flat, speeding up | 0.62 | 0.85 | 1.16 |
| 5° ramp, steady | 0.90 | 1.13 | 1.44 |
| 5° ramp, speeding up | 1.29 | 1.52 | 1.83 |

- The example can climb the ramp on a hard floor, but at about 40% of its stall torque. Its speed would drop to about 0.27 m/s.
- A better match exists. The GM37-520 with a 1:90 gearbox is listed at 4.2 kg·cm rated, 16 kg·cm stall and 2.4 A stall (search summary, for the version without an encoder). So the requirements can be met by one product.
- The row doesn't mention the shaft. The model needs about 21 mm of shaft beyond the gearbox face, including the raised collar. With a shaft of 15 mm in total, the coupling's screw would barely reach it.
- The steps feed the encoder 3.3 V, but the row doesn't require an encoder that works at 3.3 V.
- The 66 mm length limit is stricter than it needs to be. Each motor ends 12 mm from the robot's centre line in the model, so 24 mm is free between them. One listed motor without an encoder is 53 mm long, and a listed encoder adds 11.75 mm, so about 65 to 69 mm is likely.

**Confidence:** torque calculated, listings confirmed or from search summaries as marked.

**Fix.** Replace the torque wording with: "stall torque 6 kg·cm or more; stall current 3 A or less; 6 mm D shaft, offset from the centre, reaching 20 mm or more beyond the gearbox face; encoder works at 3.3 V; up to 70 mm long if the encoder's plug faces sideways." Ask for the drawing.

### A4. Power switch

**What the documents say.** Line 205: 10 A or more at 12 V DC, for a 19 × 13 mm opening.

**What I found.** Common switches of this size (KCD1 type) are rated 6 A at 250 V AC and 10 A at 125 V AC. I found none with a 10 A DC rating. An [LCSC guide](https://www.lcsc.com/blog/kcd1-switches-rocker-switches-guide/) says to use a much lower figure for DC, and gives about 5 A at 30 V DC as an example for a 10 A AC switch (search summary). Shoppers will see "10 A" and assume it fits.

Normal use without the arm is about 2 to 4 A, so such a switch would probably work at first. It isn't rated for the 10 A fuse in front of it.

**Confidence:** likely.

**Fix.** Ask for "rated 12 V DC, 15 A or more", and drop the opening size. Round 20 mm car rocker switches are widely sold for this, at about RM 5 to RM 15 (estimate). The opening is in a printed part, so changing it is free.

### A5. USB hub

**What the documents say.** Line 188 asks for 3 ports plus a powered hub. Build it says a hub is needed "only if the computer has fewer than four USB ports". Line 93 says the devices are powered by the computer.

**What I found.** luchs alone has four USB devices: the ESP32, the lidar and two cameras. The arm camera is the fifth.

| Board | USB-A ports | Hub needed for luchs? |
|---|---|---|
| Raspberry Pi 5 | 4 | No |
| Orange Pi 5 Pro | 4: one USB 3, three USB 2 ([CNX Software](https://www.cnx-software.com/2024/04/12/orange-pi-5-pro-low-cost-rockchip-rk3588s-sbc-16gb-lpddr5-ram-dual-hdmi/), search summary) | No |
| Orange Pi 5B | 3, plus one USB-C (search summary) | Yes, or an adapter |

**Confidence:** Pi 5 from my own knowledge, the others from search summaries.

**Fix.** Require four USB-A ports, and move the hub to the greif list. It then needs no mount or wiring now. If a hub is used later, it needs its own 5 V feed and a place in the model.

### A6. Cost

See [Cost check](#cost-check). The computer with its extras (RM 542 to RM 887) takes more than half of RM 1,000. Decide on it first, because it sets what is left for the rest.

### A7. Computer advice

**What the documents say.** Line 193: about 66 ms per image on an RK3588 and 67 ms on a Raspberry Pi 5, "so the NPU isn't faster".

**What I found.**

- Ultralytics' pages now show faster and different figures, for YOLO26n at 640 px on the Pi 5:

| Board | Time per image |
|---|---|
| Raspberry Pi 5, [CPU](https://docs.ultralytics.com/guides/raspberry-pi/) | 65 ms (NCNN FP16), 56 ms (LiteRT INT8) |
| RK3588, [NPU](https://docs.ultralytics.com/integrations/rockchip-rknn/) | 58.5 ms (FP16), 41.2 ms (INT8, from an older export) |

- So the NPU can be faster, and it leaves the CPU free. On the Pi 5, two cameras would take about 110 to 130 ms per pair while navigation needs the same CPU.
- **Raspberry Pi 5:** Ubuntu 24.04 is official and certified ([ubuntu.com](https://ubuntu.com/download/raspberry-pi), search summary). This is the safest choice for software.
- **Orange Pi 5 Pro and 5B:** the `ubuntu-rockchip` project was archived on 29 April 2026 ([GitHub](https://github.com/Joshua-Riek/ubuntu-rockchip), confirmed). Orange Pi's own 24.04 image for the 5 Pro is reported by [a community project](https://github.com/mack42/OrangePi5Pro). Armbian lists 24.04 images for both boards, but marks the 5B as community-supported (search summary).
- An Orange Pi 5 Pro 8 GB was US$157 to US$231 at Newegg, about RM 660 to RM 970 (search summary). It may not be cheaper than the Pi 5.

**Fix.** Update the speeds. Add "the seller or maker links a 24.04 image less than a year old" to the must-have list. Suggested default: a Raspberry Pi 5 with 4 GB at about RM 482. The dearer option is an RK3588S board, if the free CPU matters more than easy setup.

### A8. Parts missing from "To buy"

These are in Build it, or are needed, but are in no table of the spec:

- a 5 V lead for the computer **rated 5 A**. Many cheap USB-C leads are rated only 3 A
- four USB data cables, 15 to 30 cm, one with a right-angle plug for the ESP32 (A11)
- PETG filament, about 1.25 kg
- M2.5 screws and nuts, 8 to 12 mm, 16 of each
- 20 female-to-female jumper wires
- two spare 10 A fuses
- foam sheet, heat-shrink tube, cable ties and threadlocker
- a fourth lever connector. The five places on the minus connector are all used: battery, converter, motor driver, relay and charging socket
- the resistors for A2 and A9

The spec says the screw numbers are in Build it, but its text doesn't state them. Counted from `project/main.asm.txt`:

| Part | Number, without spares |
|---|---|
| M3 × 10 mm flat screws | 60 |
| M3 × 16 mm flat screws | 4 |
| M3 button-head screws | 1 × 6 mm, 16 × 8 mm, 8 × 10 mm |
| M3 heat-set inserts | 69 |
| 2.5 × 6 mm self-tapping screws | 12 |

**Confidence:** confirmed.

### A9. Restart after an emergency stop

**What I found.** The stop relay cuts the motor supply, but no wire tells the ESP32. While stop is pressed, the computer and ESP32 keep running and may keep asking for speed. The firmware's speed control then asks for more and more power, because the wheels don't turn. When someone presses START, the motors could jump to full power while that person's hand is at the robot. The 1 s "encoder stopped" rule would help, but only if it stays off until it is reset.

The robot is light and slow, so serious injury is unlikely.

**Confidence:** confirmed from the wiring steps. The jump depends on firmware that isn't written yet.

**Fix.** Put a 47 kΩ and a 10 kΩ resistor from the motor driver's plus to an ESP32 input pin. Firmware rule: when the motor supply is off, set both motor outputs to zero, reset the speed control, and accept new commands only after the supply returns **and** a fresh command arrives. The same wire shows a relay that is stuck on. About RM 1.

### A10. Resettable motor fuses

**What I found.**

- They trip reliably only well above their "trip" current. For a motor with a 1.2 A stall, the spec suggests 0.5 A hold and 1 A trip. With the battery at 9.6 V, that motor stalls at only 0.96 A, and about 0.78 A once its winding is hot. The fuse might never trip.
- A typical 0.5 A part takes up to 4 s to trip at 2.5 A (RXEF050, search summary). At 1 A it takes far longer.
- For a motor with a 2.4 to 3 A stall, 1.1 A hold and 2.2 A trip works better, but has the same weakness at low battery.
- Build it puts them "near the driver", with 10 mm of free air all round. The driver sits in a gap 20.5 mm high, between the PETG tray and the computer's plate. A 3 mm part with 10 mm on both sides needs 23 mm.

**Confidence:** calculated.

**Fix.** Keep them, but state plainly that the firmware cutoff is the real protection, and test it before every first use of new firmware. Place them above the gap between the two motors, and check the 10 mm there. A motor driver with its own current limit would be a better backup. The MDD3A has none: its [datasheet](https://cdn.shopify.com/s/files/1/0176/3274/files/MDD3A_Datasheet.pdf) lists only reversed-polarity protection.

### A11. ESP32 USB plug

**What I found.** In `project/board_tray.part.txt`, the ESP32's USB port ends 24 mm left of centre, and the converter's board starts at 34.5 mm. That leaves 10.5 mm for the plug. A straight micro-USB plug needs about 25 mm with its cable. The steps also connect this cable after the computer's plate covers the board.

**Confidence:** calculated from the model. The real boards may differ.

**Fix.** Turn the ESP32 round or swap it with the converter, which A1 may move anyway. Otherwise use a right-angle plug. Either way, plug the cable in before fitting the computer's plate.

### A12. Motors off at start-up

**What I found.** A resistor to ground means "off" only if the driver treats low inputs as stop. The MDD3A does: both inputs low means brake ([datasheet](https://cdn.shopify.com/s/files/1/0176/3274/files/MDD3A_Datasheet.pdf), confirmed). Line 200 accepts any driver, and some use an enable pin or inverted inputs.

The MDD3A counts a signal as low only below 0.5 V. Some ESP32 pins have a built-in pull-up at start-up, about 45 kΩ (from my own knowledge). Against a 10 kΩ resistor, that gives about 0.6 V, which isn't clearly "off".

**Confidence:** driver confirmed, pin voltage calculated.

**Fix.** Add to line 200: "both inputs low = motor stopped; two inputs per motor". Use 4.7 kΩ resistors (0.3 V). On an original ESP32, use pins such as 16 to 19, 21 to 23, 25 to 27, 32 and 33 for the motors, and avoid 0, 2, 5, 12, 14 and 15. An S3 board needs its own list.

Also keep fingers off the MDD3A's four test buttons. They run a motor at full speed whatever the ESP32 says.

### A13. Lidar and arm bolts

**What I found.** The lidar stands at 92 mm, so a 42 mm lidar ends at 134 mm. The top deck's underside is at 139 mm. The 5 mm of bolt allowed by line 157 ends at 134 mm too: **no gap**. State.md says about 2 mm.

greif's Build it also says its bolts "suit a deck about 4 mm thick", but the deck is 6 mm. Its 14 mm bolt ends 3 mm below the deck, and a normal M3 lock nut is 4 mm high. So the nut wouldn't lock. A 16 mm bolt would, but it reaches 5 mm.

The LD14P avoids all this. It is 38.8 mm high, and its turning head is narrower than the bolt circle.

**Confidence:** calculated.

**Fix.** Change the limit in line 179 to 40 mm high. Correct the greif note to 6 mm, and use 16 mm bolts.

### A14. Rocking between casters

The casters sit 1.5 mm above the floor, so the robot rests on one of them and can tilt 0.95° each way. Its balance point is only 1 mm ahead of the axle, and braking at 0.5 m/s² moves the load by about 5 mm. So it will rock at most starts and stops. Tilted forward, the lidar's beam meets the floor at about 7.4 m, which shows up as a false wall. Calculated.

**Fix.** Move the battery or other weight so the balance point is 8 to 10 mm ahead of the axle, or cut the gap to about 0.8 mm. Limit the lidar range used for mapping to 6 m.

### A15. Camera tilt

With a 90° lens and a 640 × 480 image, at 0.9 m from a person:

| Tilt | Highest point in view | Distance to see a 1.7 m person fully | Nearest floor in view |
|---|---|---|---|
| Level | 0.73 m | 2.2 m | 0.07 m |
| 15° up | 1.21 m | 1.3 m | 0.16 m |
| FYP camera at 250 mm, level | 0.93 m | about 1.9 m | |

The FYP's detector test confirms the miss at 0.9 m, when only the legs were in view (`chapters/research/q11_detector/README.md`, commit `bbbef8d`). A level camera at the new height would be worse there, and a tilted one better. Calculated.

**Fix.** Start with 15°, then test.

### A16. 5.0 or 5.1 V, and the Pi 5 setting

Line 201 wants a fixed 5 V converter. Build it is titled "Set the converter to 5.1 V" and later expects 5.1 V. Use "5.0 to 5.2 V, measured" everywhere.

A Raspberry Pi 5 on a plain converter can't recognise a 5 A supply, and limits its USB ports to 0.6 A in total. Setting `usb_max_current_enable=1` raises this to 1.6 A ([Raspberry Pi white paper](https://pip-assets.raspberrypi.com/categories/685-app-notes-guides-whitepapers/documents/RP-009856-WP-1-USB%20Power%20delivery%20on%20Raspberry%20Pi%205.pdf), search summary). Without it, the lidar and cameras may drop out. Only do this with a converter that really supplies the current.

### A17. micro-ROS

Version 24 of the micro-ROS component for ESP-IDF supports Jazzy ([Espressif](https://components.espressif.com/components/micro-ros/micro_ros_espidf_component), search summary). For the ready-made Arduino library, I only found a request for a Jazzy release. Plan the firmware on ESP-IDF, or check the Arduino releases first.

### A18. Single faults in the stop circuit

I traced the circuit from the Build it steps:

- **Supply:** battery → 10 A fuse → switch → plus connector → converter and relay blade 30.
- **Motors:** relay blade 87 → third connector → motor driver.
- **Start:** blade 30 → START → shared wire → stop button (closed) → blade 86 → coil → blade 85 → minus.
- **Hold:** blade 87 → diode → shared wire → stop button → coil.
- **Charging:** socket → 3 A fuse → the line between the 10 A fuse and the switch.

The logic is right. What each fault does:

| Fault | Result |
|---|---|
| Stop wire broken, or the box's plug pulled out | Motors off. Safe |
| Diode open | Relay drops when START is released. Safe |
| Diode shorted | START feeds the motors directly while it is held, even with stop pressed |
| START stuck closed | Stop works while pressed, but releasing it restarts the motors |
| The stop button's two wires shorted together, or the blade 86 wire shorted to the blade 30 wire | **Stop no longer works, with no sign** |
| Relay stuck closed | **Stop no longer works.** The main switch still cuts the motors |
| Robot pushed fast with stop released | The motors could pull in the relay, from about 0.35 m/s (calculated, with a 7.2 V relay). The spec already warns about this |
| 10 A fuse blown, charger connected, switch on | The charger runs the robot directly, up to 2 A. Not dangerous, but confusing |
| Stop pressed while charging | No effect on charging |
| Power lost and restored | Motors stay off until START. Safe |

**Fix.** Press stop with the wheels turning slowly at the start of each session. Protect the three wires to the top deck where they pass the post. The sense wire in A9 would also show a stuck relay.

### A19. Mass

2.56 kg leaves out wiring by its own note. Four USB cables, the main wiring and connectors add about 0.2 to 0.25 kg (estimate). Use 2.8 kg alone, and 3.7 to 3.8 kg with the arm and its load. A3 already uses 3.8 kg.

### A20. Charging connector

The row rightly asks for female contacts on the panel half, because those contacts stay live. Real SP13 parts come both ways: SP1312/S2 has sockets and [SP1312/P2](https://www.digikey.com/en/products/detail/weipu-connector/SP1312-P2-C/24639200) has pins (search summary). Ask for a photo of the panel half, and don't accept pins there.

### A21. greif shoulder servo

greif's spec gives 13.2 kg·cm at the shoulder with 200 g at full reach, and calls it 44% of stall. But the 12 V, 30 kg·cm version is rated for only 10 kg·cm of continuous load ([Waveshare](https://www.waveshare.com/st3215-servo.htm), search summary). The steady load at full reach is about 11 kg·cm by my estimate. It can lift 200 g, but holding it fully stretched will overheat it.

**Fix.** Limit holding time at full reach in software (no cost), or choose a stronger shoulder servo and redraw that bracket. luchs doesn't need to change for this.

### A22. Arm power

State.md's gap 3 is right. Four servos at 2.7 A stall draw 10.8 A. With two stalled motors (up to 6 A) and the converter (3 to 4 A), the total is about 20 A. The spec's 16 to 19 A is close.

luchs needs no change now, except to leave room for one more fuse holder and a lever connector after relay blade 87. Later, give the arm its own fuse of about 5 A and limit servo current in software, so that the total stays under 10 A. The relay (30 A) is large enough.

### A23. Tipping

My estimate of the standing margin with 200 g at full reach is 17 to 26 mm, which supports the stated 22 mm and the 19 mm hand estimate. The tipping line is 67 mm from the centre in the worst direction. The centre of mass is about 101 mm high, so movement uses up the margin:

| Effect | Uses |
|---|---|
| Braking at 0.5 m/s² | 5 mm |
| Standing on a 5° slope | 9 mm |
| Rocking on the casters | 2 mm |
| **Left of 22 mm** | **about 6 mm** |

With the arm folded, the wheels would slip at about the point where the robot could tip, so normal braking is safe. Make the software refuse to drive unless the arm is folded.

## Checked and fine

| Item | Result |
|---|---|
| Top speed | 0.453 m/s at 107 rpm. About 0.38 m/s with a 10 V battery |
| Torque figures at 3% rolling resistance | 0.57 and 1.19 kg·cm, matching 0.6 and 1.2 |
| Deck heights | 85, 89, 139 and 145 mm add up. Casters end 1.5 mm above the floor |
| Gaps above the boards | 10, 11.9, 4.9 and 3.9 mm, all matching |
| Camera height | 56 mm level and about 65 mm at 15°, matching |
| Print bed | 240 mm decks leave 8 mm each side on the 256 mm bed |
| Motor driver | 4 to 16 V, 3 A continuous, 5 A for 5 s, 1.7 V logic. Suits a 3S battery and 3.3 V signals. Board size matches the model |
| LD14P lidar | 0.1 to 8 m, 6 Hz, 5 V, 0.3 A, Class 1, 96.3 × 59.8 × 38.8 mm. Meets every requirement |
| LD14P on ROS 2 | The maker's [ldlidar_sl_ros2](https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2) names the LD14P, for "foxy and above". Jazzy isn't named, so build it once before relying on it. This closes state.md's open item |
| Caster | CY-15A: 21 mm high, 50 × 32 mm, holes 39 mm apart, 10 kg load (search summary) |
| 10 A fuse without the arm | Two stalled motors (6 A) plus the converter (up to 3.9 A) is about 10 A. Normal use is about 2 to 4 A |
| Charging | 2 A charger, 3 A fuse and 22 AWG wire suit each other. About 1 A per cell |
| Main wire | 18 AWG silicone is enough for 10 A |
| Running time | About 1.8 to 2.0 hours at 25 W, and 1.4 hours at 32 W |
| View blocked by the posts | Four slices of about 9°, 35° in total |
| FYP figures | 124 mm body, camera at 250 mm and the 0.9 m miss all match the FYP files |

## Not checked

- **Shopee and Lazada listings and prices.** I couldn't see any, so most prices are estimates.
- **The model itself.** I read its files but didn't run its stress tests, collision check, mass calculation or simulation. The strength figures, 2.56 kg and 1 mm balance point are taken as stated.
- **Typical part sizes.** Coupling, O-rings, buttons, relay, fuse holder and the ESP32's mounting holes weren't compared with a datasheet.
- **LD14P scan height.** Waveshare's manual could not be opened, so "about 120 mm" is still unconfirmed.
- **Motor drawing.** No drawing with the encoder's length was found.
- **Real current draw** of the computer, cameras and ESP32, and the temperature of a tripped motor fuse.
- **FYP repository.** It isn't under `/home/nic/projects`. I read a copy at commit `bbbef8d`, the commit named in the old spec.
- **greif** beyond A13, A21, A22 and A23. It has still had no safety check.
- **Battery and charging wiring by a qualified person.** This audit doesn't replace that.

"Search summary" means I read a search engine's summary, not the page itself.
