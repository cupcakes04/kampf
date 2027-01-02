# luchs: spec sheet

AMR (autonomous mobile robot) that carries the [greif](../greif/README.md) arm: two driven wheels, two casters, lidar, a front camera and a Raspberry Pi 5 running ROS 2.

**Build rule:** 3D print what can be printed, buy the rest online. Parts are bought by requirement, not by model name: see [To buy](#to-buy).

**Where it stands and what's next:** see its [state](state.md).

**What to buy:** see the [shopping list](buy/README.md), with links, prices and what to ask first.

**Status:** proposed design, drawn in 3D. Nothing has been bought, printed or measured.

**Order of work:** luchs is built first. The greif arm comes later and is bought separately.

> **Before printing anything, check this list** (updated 2027-01-01).
>
> | Part | Print? | Waiting for |
> |---|---|---|
> | All luchs parts | No | The real bought parts, to be measured first |
> | All greif parts | No | luchs is built first. Then measure a real servo and camera |

**3D model:** [Luchs robot base](https://claude.ai/artifact/CJpxCaJ6LSbbgd2VKpj1S8), with the assembly steps and print files in its Build it tab. A readable copy of its design files is in [model](model).

**Redesigned on 2027-01-01** after the [audit](../dev/audits/audit.md): one front camera instead of two, a Raspberry Pi 5, no USB hub, a stronger 5 V converter in open air, and wiring that lets the ESP32 see the battery and the stop button.

This replaces the 124 mm body copied from the FYP simulation. That body is too small for the arm: by calculation it tips over when the arm reaches forward, even with an empty gripper. The old numbers are in this file at commit `7dddf9d`. The simulation still uses them, so it no longer matches this robot.

**Source column:** *choice* = our own pick or estimate, *calculated* = worked out from the other numbers, *listing* = seller's page, not confirmed, *model* = measured in the 3D model.

## What it looks like

A round robot, 240 mm across, made of three printed decks held apart by posts.

| Level | Height above the floor | What is there |
|---|---|---|
| Bottom deck | 15 to 85 mm | Camera at the front, with the battery behind it. Motors across the middle. Motor driver and plug-in board at the back, with the computer between and above them |
| Middle deck | 85 to 139 mm | Lidar, looking out between the posts. ESP32 on the left and 5 V converter on the right, both below the lidar's view. Power switch at the back, charging socket under the right rear |
| Top deck | 139 mm and up | greif, at the centre. Emergency stop and start buttons at the back |

The wheels sit inside the round outline, so nothing sticks out when the arm is folded.

## Body

| | Before | Now | Source |
|---|---|---|---|
| Shape | one cylinder | three round decks on posts | choice |
| Diameter | 124 mm | 240 mm | choice |
| Deck thickness | | top deck 6 mm, the others 4 mm, plus ribs | model |
| Height to the top of the top deck | 85.7 mm | 145 mm | model |
| Highest point without the arm | | about 183 mm, the stop button | model |
| Floor clearance | 14.9 mm | 15 mm | choice |
| Radius used for navigation, arm folded | 75 mm | 120 mm, plus a safety margin | calculated |
| Mass without the arm | 0.86 kg | 2.70 kg, or about 2.8 kg with wiring | model, wiring estimated |
| Mass with the arm, gripper empty | | about 3.5 kg | calculated |
| Centre of mass, without the arm | 15 mm behind the axle | over the axle, within about 1 mm | calculated from the model |

## Drive

| | Before | Now | Source |
|---|---|---|---|
| Type | 2 driven wheels, 1 caster | 2 driven wheels, 2 casters | choice |
| Wheel diameter, tyres fitted | 43 mm | 80.9 mm | model |
| Tyres | O-ring | 2 O-rings per wheel, 80 mm outside, 5 mm thick | choice |
| Distance between wheels, centre to centre | 105 mm | 200 mm | choice |
| Casters | back | front and back, 90.5 mm from the centre, 1 mm above the floor | model |
| Motors | N20 | 37 mm geared motor, 12 V, about 107 rpm, with encoder | choice |
| Room for each motor | | 37 mm diameter, up to 70 mm long without the shaft | model |
| Top speed, no load | 0.41 m/s | 0.45 m/s | calculated |
| Acceleration and braking limit | 2.0 m/s² | 0.5 m/s² | choice |
| Torque needed per wheel, flat floor, with arm and load (3.8 kg) | | 0.6 kg·cm on a hard floor, up to about 1.2 on carpet | calculated |
| Torque needed per wheel, 5° ramp, with arm and load | | 1.3 kg·cm on a hard floor, up to about 1.8 on carpet | calculated |

## Computers and sensors

| Job | Runs on | Connection |
|---|---|---|
| ROS 2, mapping, navigation, object detection (YOLO26 nano) | Raspberry Pi 5 | Wi-Fi to the PC |
| Wheel motors and encoders | ESP32 with micro-ROS | USB to the computer |
| Arm servos | ESP32, through a servo bus board | Serial |
| Lidar | | USB to the computer, through its adapter |
| Front camera, and later one on the arm | | USB to the computer. These four devices fill its four ports, so no hub is needed |

- **ROS 2 version:** Jazzy, on Ubuntu 24.04. The older Humble (Ubuntu 22.04) reaches end of support in May 2027. The computer, the PC and micro-ROS on the ESP32 should all use the same version.
- **Lidar position:** middle deck, centred on the turning axis, scanning about 122 mm above the floor. It stands on four printed posts, because the YDLIDAR X3's motor hangs 13.5 mm below its feet. All this comes from the maker's 3D model, so measure the real part. The deck posts block a few thin slices of the view, so filter those angles out in software.
- **The lidar misses low things:** anything shorter than about 120 mm, such as shoes. The camera has to spot those.
- **Front camera:** one, in the middle, looking straight ahead. With a 90 to 100° lens it sees 45 to 50° to each side. The sensor is wide (16:9), so a 640 × 480 picture may be cropped and see only about 42° to each side. Plan on 1280 × 720. The lidar sees all round, but not low things at the sides, so luchs turns to face a direction before it drives that way. This differs from the two cameras that the FYP is leaning towards (Q15).
- **Camera tilt:** start at 15° up, the most the mount allows. By calculation, it then sees up to 1.2 m high on a person 0.9 m away, and the floor from about 0.16 m ahead. Level, it would see only up to 0.73 m.
- **Camera height:** the lens is about 65 mm above the floor at 15°, against 250 mm in the FYP simulation. The detector was only tested at 250 mm, and it already missed a person at 0.9 m, when only the legs were in view. Test it again at the real height.
- **Detector load:** about 55 to 65 ms per image for YOLO26 nano on the Raspberry Pi 5's CPU, by Ultralytics' figures. Navigation uses the same CPU, so expect less in practice.

## Power

| | Value | Source |
|---|---|---|
| Battery | 3S lithium-ion, 11.1 V, about 5 Ah (55 Wh) | choice |
| Motors and arm servos | straight from the battery, through a 10 A fuse and a switch | choice |
| Charging | through a keyed plug at the right rear with its own 3 A fuse, without removing the battery | model |
| Emergency stop | button on top, at the back. Releases a relay that feeds the motors, and later the arm. The computer stays on. After a stop, press START to get power back | model |
| Computer | 5 V from a step-down converter, through a lead of about 30 cm. At 5 A, 1 m of thin wire would lose about 0.5 V. Set `usb_max_current_enable=1` in the Raspberry Pi's config.txt, or its USB ports stay limited to 0.6 A in total | choice |
| ESP32, lidar and camera | 5 V over USB from the computer. No hub | choice |
| Measuring | two ESP32 analog pins read the battery's voltage and the motors' supply, each through a 47 kΩ and a 10 kΩ resistor. 12.6 V reads as about 2.2 V | choice |
| Low battery | warn below 10.8 V. Below 10.5 V for a few seconds, stop the motors and shut the computer down. The converter may cut out at 10 V | choice |
| Running time | about 1.6 to 1.8 hours, if it averages 25 W and stops at 10.5 V | calculated from an estimate |

If every motor and servo stalled at once, they would draw about 16 to 19 A, more than the 10 A fuse, switch and battery allow. Never fit a bigger fuse. Plan the arm's power supply and limit the servo current in software before fitting the arm.

## Wiring

Changed on 2027-01-02, because the owner finds soldering hard. The steps are in the 3D model's Build it tab.

| Joints | How |
|---|---|
| Battery power, relay, diodes, 47 kΩ resistors | Lever connectors: three 5-way and eight 3-way, taped under the middle deck and to the sides of the battery box |
| ESP32 | Screw terminals on its expansion board |
| Motor signals, 4.7 kΩ and 10 kΩ resistors, encoder supply | A plug-in board (mini breadboard) on a printed stand at the left rear |
| Switch and relay | Crimped terminals |
| Stop box | One 4-pin plug. Its wires, side by side: PLUS, SHARED, **unused**, COIL PLUS. Keep this order: if COIL PLUS touched one of the first two, the stop button would do nothing. Crimped splices make the wires longer inside the box |
| **Soldered:** the motors' two resettable fuses (4 joints), the charging socket and its plug (4), and the buttons if they only have pins (4) | 8 to 12 joints, against about 40 before |

## Safety rules

From the audits and four safety checks, the last one on the new wiring ([report](../dev/audits/safety-check-2027-01-02.md)). They can miss things, so have someone qualified check the battery and charging wiring before first use.

- **Motor cutoff, in the ESP32 firmware:** stop both motors if no command comes for 0.5 s, or if a driven wheel's encoder stops counting for 1 s. A jammed motor can get hot enough to soften its bracket, and the fuse won't blow. Turn on the ESP32's hardware watchdog too. Test the cutoff by closing the program that sends commands, with the USB cable left in.
- **Motor cutoff, in hardware:** a resettable fuse (PTC) in one lead of each motor. It is only a slow backup: it takes roughly half a minute to trip. It gets very hot when it trips, so it hangs in the open space at the front right, at least 10 mm from plastic, other wires and the battery.
- **Motors off at start-up:** a 4.7 kΩ resistor from each motor driver input to ground, on the plug-in board. The driver's datasheet mentions no such resistors of its own. Check all four with a multimeter at the driver's end. Don't use ESP32 pins 0, 2, 5, 12, 14 or 15 for the motors.
- **A wheel that runs by itself, in the ESP32 firmware:** if a signal wire comes off the motor driver, that wheel might run at full speed. After 0.5 s, the firmware switches both inputs of each motor on, which brakes it. Tape the plugs down at the driver.
- **After an emergency stop, in the ESP32 firmware:** when the motors have no supply, set both outputs to zero and reset the speed control. Accept new commands only once the supply is back and the computer has asked for zero speed, or gone quiet for 0.5 s. Otherwise the robot could jump when START is pressed.
- **Test the stop button at the start of every session,** with the wheels turning slowly. They must stop, and `/base_status` must say `NO_SUPPLY`, both while the button is pressed and after you release it. Otherwise, don't drive. A stuck relay, a short between the button's wires, or a loose wire at ESP32 pin 35 would give no other sign.
- **The computer's cut USB-C lead:** it has thin wires besides plus and minus. Cover each one on its own. One touching plus could destroy the computer.
- **5 V converter:** it gets warm, so cover nothing but its terminals, with the printed cover. A 7.5 A fuse in its 5 V plus wire protects the computer's lead.
- **Pushing or carrying:** press the stop button first. Turning the motors by hand makes them generate power, which could switch the relay on.
- **Firmware first:** the [firmware](firmware/README.md) has the motor cutoffs, the watchdog and the restart rule above, but it has only been tested in simulation. Do the tests in its README, wheels off the floor, before luchs drives.
- **Battery plug:** tie it where it can be reached and pulled with the robot closed. Plug it in last, and unplug it before opening any deck.
- **Charging:** switch the robot off first, because a running robot could keep the charger from finishing. Use only the certified 12.6 V charger, with its plug replaced by the one that fits the robot's keyed connector. Charge on a hard floor that can't burn, stay nearby, and never charge while asleep or out.
- **Stairs:** the robot can't sense them, so block them off.
- **Emergency stop:** reach for the button from behind, since a folded arm leaves only about 33 mm above it. The arm drops when it loses power, so keep hands out from under it.

## Stability

| | Value | Source |
|---|---|---|
| Worst case, 200 g held at full reach | centre of mass stays about 22 mm inside the tipping line | calculated |
| Worst case, gripper empty | about 38 mm inside | calculated |

These are for standing still, with the arm pointing in the worst direction. Braking, a 5° slope and rocking on the casters can use up all but about 6 mm of the 22 mm. So the software must refuse to drive unless the arm is folded.

## Cooling

Room measured in the 3D model. The heat itself was not simulated.

| | Free space above | Heatsink |
|---|---|---|
| Computer | about 15 mm above its cooler | The active cooler is needed. Air enters at the open sides and leaves through slots in the deck above |
| ESP32 | open air on top | Not needed. Nothing may stand more than about 117 mm above the floor here, or it gets in the lidar's view |
| Motor driver | 4.9 mm | No room for a tall one |
| 5 V converter | open air on top, 2 mm or more below | None. It lies on the middle deck, away from the battery |

## Strength

Estimates from the 3D model's stress tests: one part at a time, under a steady load. Drops, screws, inserts and repeated loads were not tested.

| Load | Safety factor | Target |
|---|---|---|
| Arm stalls while pulling up on the top deck | 4.9 | 2.5 |
| Someone leans on the top deck's edge (100 N, about 10 kg) | 3.8 | 2 |
| The same on the middle deck, after the redesign | 3.6 | 2 |
| The same on the bottom deck | 3.2 | 2 |
| A hard hit on the stop button (150 N) | 3.1 | 2 |

The stop button's box, the camera mount, and the converter's mount and cover were not tested. Don't lift the robot by the top deck.

## Printing

Printer: Bambu Lab A1, 256 × 256 mm bed. Each deck prints in one piece. Material: PETG, about 1.25 kg in total.

Print: decks, posts, wheels, motor brackets, caster housings, battery box, the trays and mounts for the boards, ESP32, computer, converter, lidar and camera, the plug-in board's stand, and eight small spacers for the computer and the camera. The files are in the 3D model's Build it tab.

**Don't print until the bought parts are measured.** The motors, couplings, casters, switch, charging socket, fuse holder, relay, ESP32 and converter are drawn from sellers' or typical sizes.

## Open points

- **ESP32's place:** since 2027-01-02, it stands on an expansion board with screw terminals, on the middle deck. The board's holes in the drawing are a guess, so measure the real one before printing the mount. With the ESP32 on, it may be up to 23 mm tall.
- **Battery access:** removing the battery means taking off the top two decks.
- **Mounting holes:** the lidar's plate is drawn for the YDLIDAR X3. The shop's tables call it an X3 Pro, so compare its feet before printing. The camera's mount has slots to suit several models, but may need redrawing for the one chosen.
- **Arm screws:** they may stick out at most 5 mm below the top deck, nuts included. That leaves about 2.5 mm above the 40.5 mm YDLIDAR X3.
- **Relay:** the one found (Bosch 0986AH0140) has a mounting tab that doesn't fit the holder. Cut it off, or find one without.

## To buy

**To see what to buy, open the [shopping list](buy/README.md).** This section is the requirements behind it.

For whoever does the shopping: **any model that meets the requirements is fine.** The examples only show what kind of part is meant. Nothing has been bought.

**Status (2027-01-02):** most parts are settled: see [Chosen parts](#chosen-parts). Other candidates and prices are in [findings](buy/findings/). Leave "Buy last" until the motors are chosen. Find and compare only: the owner decides what to buy.

How to choose:
1. Every "must have" has to be stated in the listing, or confirmed by the seller. If it isn't, skip it.
2. Compare the full price in RM: item, shipping and tax, after vouchers.
3. Prefer sellers with many ratings and real buyer photos. Used is fine for the computer, if the seller shows it booting.
4. Record the choice under [Chosen parts](#chosen-parts), including its real size. The 3D model depends on it.

The arm's parts are bought later. They are in the [greif spec](../greif/README.md#to-buy-later-separately-from-luchs).

### Buy first: these set the printed dimensions

| Part | Qty | Must have | Largest size | Example |
|---|---|---|---|---|
| **Computer** | 1 | Raspberry Pi 5, **8 GB**, with its active cooler. Chosen 2027-01-01: see [below](#why-the-raspberry-pi-5) | 85 × 56 mm board | |
| **Wheel motor** | 2, same model | 12 V geared DC motor; 100 to 110 rpm no-load; stall torque 6 kg·cm or more; stall current 3 A or less; encoder with two channels (usually 6 wires) that works at 3.3 V; 6 mm D shaft, off-centre, reaching 20 mm or more beyond the gearbox face | 37 mm diameter, 70 mm long with the encoder, without the shaft. Ask for the drawing | JGB37-520 or GM37-520 with a 1:90 gearbox and encoder |
| **Lidar** | 1 | 360°; range 8 m or more; sees from 0.15 m or closer; 5 scans per second or more; 5 V; Class 1 (eye-safe) laser; USB, or serial with a USB adapter; a ROS 2 driver that exists for that exact model; its beam 25 mm or more above its base, or the converter blocks it | 100 × 70 × 41 mm | LDROBOT LD14P (Waveshare D200 kit) |
| **Battery** | 1 | 3S lithium-ion, 11.1 V (12.6 V full); 5000 mAh or more; built-in protection board rated 10 A continuous or more, **common port** (charges and discharges through the same two wires), with cutoffs for overcharge, over-discharge and short circuit, and cell balancing; charging at 2.4 A or more accepted; 10 A continuous confirmed for the whole pack, not only its board; IEC 62133 or UN 38.3 test report shown (the owner accepted one for the cells only, 2027-01-02); its plug fitted by the seller, with enclosed (female) contacts on the battery's half | 73 × 60 × 40 mm | 3S2P 18650 pack |
| **Front camera** | 1 | USB, works without a driver (UVC); 640 × 480 at 30 fps or better; 90 to 100° horizontal view | Board 40 × 40 mm with parts up to 10 mm high; lens up to 20 mm wide; 30 mm deep in all. A 32 × 32 × 25 mm model would also fit the arm later | USB camera module |

#### Why the Raspberry Pi 5

- **Price:** nothing cheaper that meets the needs was found on Shopee, Lazada or Cytron on 2027-01-01. The Orange Pi 5 Pro was RM 1,775, and the Radxa ROCK 4D isn't sold there.
- **Software:** Ubuntu 24.04 is official for it, which ROS 2 Jazzy needs.
- **USB:** four ports, which is enough for the ESP32, lidar, front camera and arm camera without a hub.
- **Memory:** 8 GB, the owner's choice (RM 776, against RM 488 for 4 GB). It can't be upgraded later, and how much luchs will use hasn't been measured.
- **Memory card:** 32 GB is enough to start, and the owner has one. Recording sensor data needs 64 GB or more.

### Electrical parts

| Part | Qty | Must have | Example |
|---|---|---|---|
| Microcontroller | 1 | ESP32 (original or S3), 30 pins or more, USB | ESP32 DevKit V1 |
| Expansion board | 1 | For a 30-pin ESP32, with a screw terminal for every pin; its sockets match the ESP32's pins; up to 66 × 63 mm, and up to 23 mm tall with the ESP32 on it | "Terminal adapter" for the ESP32 |
| Motor driver | 1 | 2 channels with two inputs each; both inputs low = motor stopped; works at 12.6 V; 3 A continuous per channel; 3.3 V logic | Cytron MDD3A |
| Step-down converter | 1 | **Fixed** output between 5.0 and 5.2 V, not adjustable; works down to 10 V input or lower, up to 13 V or more; 15 A or more stated, because sellers give only a maximum and it must carry 5 A all the time; protected against short circuit and overheating; up to 55 × 50 × 20 mm with its tabs | AOKIN 12 V to 5 V 15 A, 52 × 48 × 19 mm |
| Battery charger | 1 | 12.6 V CC/CV output for 3S lithium-ion; 2 A; safety-certified, with the certificate named and shown. For the Mascot 3546, the owner accepted the maker's own declaration (2027-01-02). Its own plug gets replaced by the one matching the charging connector | 12.6 V 2 A charger |
| Fuse and holder | 1 | 10 A blade fuse from a named maker, such as Littelfuse, with its rating marked on it; in-line holder with a lid and wire leads, 18 AWG or thicker, about 28 × 20 × 11 mm. A cable tie holds it | |
| Power switch | 1 | Rated 15 A or more at 12 V **DC**, as sold for cars. Ignore AC ratings; round, for a 20 mm hole | 20 mm round rocker switch |
| Charging connector | 1 pair | 2-pin; keyed and locking; 13 mm panel hole; female contacts on the panel side (ask for a photo, and don't accept pins there); 5 A or more; about 20 mm deep behind the panel; with a cap and matching plug | SP13 type |
| Stop button | 1 | 16 mm hole; latching, twist to release; **normally closed** contact, 1 A or more at 12 V DC; head up to 30 mm wide, up to 32 mm deep behind the panel | 16 mm emergency stop |
| Start button | 1 | 12 mm hole; momentary; normally open; flat head; 1 A or more at 12 V DC; up to 26 mm deep | 12 mm push button |
| Relay | 1 | 12 V automotive; normally open, 4 blades (30, 85, 86, 87); 30 A or more; 6.3 mm blades; no mounting tab, or one that can be cut off; body up to 30 × 30 × 28 mm | 12 V 30 A car relay |
| Small wiring parts | 1 set | Two in-line blade fuse holders, one with a 3 A fuse and one with a 7.5 A fuse; four insulated fork terminals for the converter's screws; two 1N4007 diodes; one 4-pin JST-SM plug pair with 15 cm of wire or more on each half, 22 to 20 AWG; five red insulated butt splices for 22 to 18 AWG; 2 m of 22 AWG wire in each of two colours; lever connectors rated 20 A or more, from a known brand (WAGO 221 type): four 5-way and ten 3-way; mini breadboard with 170 holes, about 47 × 35 × 8.5 mm; thin double-sided foam tape; **fully** insulated female spade terminals, with the metal blade covered too: two **blue 4.8 mm** (16 to 14 AWG) for the power switch, two **blue 6.3 mm** (16 to 14 AWG) for relay blades 30 and 87, two **red 6.3 mm** (22 to 18 AWG) for relay blades 85 and 86, and a few spares. **The two blue sizes look alike, so don't mix them:** a loose one gets hot; two spare 10 A fuses | |
| Resistors | 1 set | 4 × 4.7 kΩ, 2 × 47 kΩ, 2 × 10 kΩ, any through-hole type | |
| Computer power lead | 1 | USB-C, rated **5 A**, right-angle plug if possible. It gets cut to about 30 cm. Many cheap leads are only rated 3 A | |
| USB data cables | 3 | 15 to 30 cm, for the ESP32, the camera and the lidar's adapter | |
| Jumper wires | 20 + 10 + 4 | 20 male to female, **30 cm**; 10 male to male, 20 to 30 cm; 4 male to male, 10 cm | |
| Filament | about 1.25 kg | PETG. One colour is cheaper than the three in the model | |
| Lidar screws | 4 | M2.5 × 10 mm, flat head (ISO 7046) | |
| Other | | Foam sheet 3 to 5 mm; heat-shrink tube; cable ties **200 mm** long, up to 4.8 mm wide, rated for 85 °C; medium threadlocker; four M2.5 × **12 mm** screws with nuts for the computer; four **M2** × 12 mm screws with nuts for the camera, once its holes are checked | |
| Wire and connectors | 1 set | **16 AWG** silicone wire, red and black, for everything behind the 10 A fuse alone. Not 18 AWG: a 6.3 mm spade terminal is tested at 10 A with 16 AWG, but only 7 A with 18 AWG (TE 108-106496 and 108-2043). XT60 lead, male, with 16 AWG or thicker wires already fitted | XT60 |

### Buy last

These match the 3D model as it is now. Buy them once the motors are chosen and measured.

| Part | Qty | Must have |
|---|---|---|
| Resettable fuse (PTC) | 2 | 16 V or more; holds above the motor's running current and trips below its stall current. For a stall of about 2.4 A: 0.75 A hold and 1.5 A trip. Measure the real motor's stall current first: the trip current must be 75% of it or less, even with a nearly empty battery |
| Shaft coupling | 2 | 6 mm bore; 22 mm flange; four M3 threaded holes on a 16 mm circle |
| Tyre O-ring | 4 | 80 mm outside, 5 mm thick, rubber |
| Ball caster | 2 | Steel ball; 21 mm high; 50 × 32 mm plate; holes 39 mm apart (CY-15A type) |
| Screws and inserts | | Without spares: M3 flat-head screws, 60 × 10 mm and 4 × 16 mm; M3 button-head screws, 16 × 8 mm and 8 × 10 mm; 68 M3 heat-set inserts, 5 mm long; 8 self-tapping screws, 2.5 × 6 mm |

### Chosen parts

Settled up to 2027-01-02. **Nothing has been bought or measured yet:** the sizes are from sellers, makers or drawings, so correct them when the parts arrive. Prices are before shipping unless stated. What to choose on each page, and the small parts, are in the [shopping list](buy/README.md).

| Part | Chosen model and link | Size, not measured yet | Price (RM) |
|---|---|---|---|
| Computer | Raspberry Pi 5 with active cooler, [Cytron](https://my.cytron.io/p-raspberry-pi-5-with-8gb-ram), 8 GB | 85 × 56 mm | 798.50 with the cooler |
| Wheel motors, 2 | [JGB37-520, 12 V, 110 rpm, with encoder](https://shopee.com.my/product/1079294791/29784895202) | 37 mm across, about 56 to 58 mm long (estimated), shaft 21 mm | 90.42 for both |
| Lidar | [YDLIDAR X3](https://shopee.com.my/product/957629053/25964631043) | 94.08 × 66 × 40.5 mm, beam at 31.2 mm | 289.93 with shipping |
| 5 V converter | [AOKIN, 12 V to 5 V, 15 A](https://www.lazada.com.my/products/i15044660756.html) | 52 × 48 × 19 mm | 34.73 with shipping |
| Motor driver | [Cytron MDD3A](https://my.cytron.io/search?search=MDD3A) | | 39.06 |
| ESP32 | [MakerHub, 30 pins, CH340 version](https://shopee.com.my/product/1165814930/22789260417) | Not stated | 25.16 |
| Expansion board | [Grant Electronic, "Terminal Adapter"](https://shopee.com.my/product/35009139/24271431525) | 66 × 63 mm, about 19 mm tall with the ESP32 on it (estimated) | 10.00 |
| Relay | [Bosch 0986AH0140](https://shopee.com.my/product/91836532/20513014003), with its tab cut off | Body 26.4 × 26.4 × 25 mm | 7.35 |
| Stop button | [LA16-11ZS, TechMakers](https://www.lazada.com.my/products/pdp-i3048758180-s15153431058.html) | 16 mm hole, head about 23.6 mm, about 22 mm deep (another maker's figures) | 9.50 |
| Start button | [12 mm flat head](https://www.lazada.com.my/products/i14980124888.html) | Head 13.8 mm, 19 mm deep to the pins | 5.80 |
| Power switch | [LAFVIN, round](https://shopee.com.my/product/365942974/26957985280) | 20 mm hole, head 22.83 mm, 26.97 mm tall in all | 2.48 |
| Main fuse holder | [DaierTek, in-line, "10A"](https://www.lazada.com.my/products/i3898587554.html) | Not stated | 10.98 for 5 |
| Battery | Custom 3S2P pack, Samsung INR18650-35E cells, 7000 mAh, 15 A board, female XT60. Quoted by the seller in chat | 68 × 60 × 40 mm | 128.00 before delivery |
| Battery charger | [Mascot 3546, 3-cell](https://my.element14.com/mascot/3546135000/battery-charger-sm-3-cell-2-2a/dp/3267245), with its UK plug. The battery's seller confirmed charging at 2.4 A | Not part of the robot | 340.42 |

**Not chosen yet:** the front camera and the charging connector wait for their sellers' answers. The parts under [Buy last](#buy-last) wait for the real motors.
