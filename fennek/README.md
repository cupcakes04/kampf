# fennek

**Shopping list:** [buy/README.md](buy/README.md), all paid on 2027-01-02, RM 107.32 with delivery.

A small, cheap robot car that drives around and streams live video. It reuses parts of an old car that the owner already has, on a new 3D-printed body. It is for finding out what the owner wants from a robot before spending about RM 2,150 or more on [luchs](../luchs/README.md).

Where it stands: [state.md](state.md). How to print it: [print/](print/README.md). How to build it: [build.md](build.md).

## What it should do

1. **Stream:** send live video over Wi-Fi to a laptop.
2. **Drive:** be driven from a web page that also shows the video. It stops by itself when the connection drops.
3. **Look for things:** the laptop finds objects in the video. This needs no new parts.
4. **Search by itself:** it turns, looks, and drives towards what it finds.

Each step works before the next one starts. It won't map rooms or know exactly where it is. That is luchs's job.

## Parts

| Part | What | Have it? |
|---|---|---|
| Body | New 3D-printed chassis, in place of the clear acrylic one | Designed, to print |
| Motors and wheels | Two of the four yellow gear motors on the old car, with their wheels. The other two are spares | Yes. Two turned on two AA batteries on 2027-01-02 |
| Third support | A 3D-printed smooth foot at the back | Designed, to print |
| Battery fuse | 3 A blade fuse in an inline holder, and a lever connector, in the LiPo's red wire | To buy |
| Battery lead | Short red and black wire with the plug that fits the LiPo's red plug | To buy. The owner has none |
| Screws and nuts | M3. Counts and lengths are in the [findings](buy/findings/body_parts.md#6-m3-screws-and-nuts) | To buy. The old car doesn't have enough |
| Motor driver | L298N, red board with a black heatsink, already on the car | Yes |
| Motor battery | ZOP Power LiPo, 2 cells, 7.4 V, 900 mAh, 25C, red JST plug | Yes. Read 7.5 V on 2027-01-02, with about 3.75 V in each of its two cells: healthy and balanced |
| Battery charger | SkyRC e3 Ver. 2, with a European plug | Yes |
| Distance sensor | HC-SR04, older 5 V type, in the snout. With three 1 kΩ resistors on a mini breadboard | Yes, all of it |
| Brain and camera | ESP32-CAM with its camera (OV2640, OV3660 or OV5640: the shop picks), its pins already soldered, and its USB programming base (ESP32-CAM-MB) | To buy |
| Power for the ESP32-CAM | Vention power bank. Use its **red USB-A port**, marked "OUT 22.5W". The power cable has no data wires, so the port should stay at 5 V | Yes. Size and weight not measured |
| Power cable | USB-A plug with screw terminals and two cut jumper wires: [how to make it](buy/README.md#making-the-power-cable) | To buy |
| Jumper wires | Female to female, about 20 cm | To buy, unless the ones on the car fit |
| Loading cable | Micro-USB cable that carries data, for the programming base | To buy. The owner has none |
| Plug adapter | The owner's travel adapter, slid to "U.K.", for the charger | Yes |
| Battery alarm | LiPo low-voltage alarm that plugs into the white 3-pin plug and beeps | To buy |

Not used: the OV7670 camera board, which has no Wi-Fi and sends uncompressed video, and the Arduino Nano expansion board, because the Arduino is missing.

## The printed body

Decided by the owner on 2027-01-02: fennek drives on **two wheels** and gets a **3D-printed chassis**. What can be printed is printed, and only the rest is bought. The printer is a Bambu Lab A1, 256 × 256 × 256 mm, and the plastic is **PLA**. The owner takes care of the filament, so it isn't on the shopping list. PLA goes soft in heat, so don't leave fennek in a hot car or strong sun.

**Designed on 2027-01-02:** see the [3D model](https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE) and [state.md](state.md). Nothing has been printed. The first idea was:

- One flat tray, printed in one piece, with low walls.
- The two motors at the front, one on each side, held in printed pockets.
- The power bank lying low in the middle, since it is probably the heaviest part. The LiPo beside or behind it, easy to lift out for charging.
- The motor driver on top, with air around its heatsink.
- The ESP32-CAM on a short post at the front, tilted up a little, with its programming side easy to reach. Its antenna stays clear of the batteries and metal.
- A smooth printed foot at the back. If it drags too much, a printed holder with a loose ball.

**The sizes the design needed**, in mm. What is known, and what is still a guess, is in [state.md](state.md#pick-up-here-the-body-is-designed-and-the-test-piece-comes-first):

- Power bank: length, width, thickness, and where the USB-A port is
- LiPo: length, width, thickness, and how long its wires are
- One motor: length, width, height, and where its two screw holes are. One wheel: diameter and width
- Motor driver: length, width, height, and the spacing of its four holes
- ESP32-CAM: once it's here, or from a drawing of the exact one chosen

**Motors:** two of them turned on two AA batteries on 2027-01-02. If one fails later, a spare goes in, or a new one is bought. They have no encoders, so fennek can't measure how far it has driven.

## Power

Two separate supplies, so that starting motors can't make the ESP32-CAM restart:

- **LiPo → L298N → motors**
- **Power bank → USB cable → the ESP32-CAM's 5V and GND pins**

The two supplies share **ground only**: one wire from the ESP32-CAM's GND to the L298N's GND. Don't connect the L298N's 5 V terminal to the ESP32-CAM.

The programming base covers all of the ESP32-CAM's pins, so it can't stay on while the motors are wired. Use it to load the program, then take it off and power the board through the cable.

**The ESP32-CAM's camera chip** should be an OV2640. An OV3660 or OV5640 also works: [Espressif's camera driver](https://github.com/espressif/esp32-camera) supports all three, and all three compress the video themselves. Avoid others, such as the GC2145, which doesn't compress.

**Before the power cable goes on the ESP32-CAM,** measure its two ends: about +5 V with the meter's red probe on the red wire. Swapped wires can destroy the board. The jumper wire is thin, so strip about 10 mm, fold the bare part double, and tug it after tightening the screw.

## Wiring plan, not tested

| ESP32-CAM pin | L298N pin | Moves |
|---|---|---|
| 14 | IN1 | Left wheel |
| 15 | IN2 | Left wheel |
| 13 | IN3 | Right wheel |
| 12 | IN4 | Right wheel |
| GND | GND | Shared ground |

| ESP32-CAM pin | Distance sensor (HC-SR04) |
|---|---|
| 2 | Trig, the **white** wire |
| 3 (U0R) | Echo, the **black** wire, **only through the resistors** |

The sensor gives 5 V on Echo, and the ESP32-CAM takes only 3.3 V. On the mini breadboard, Echo goes through 1 kΩ to pin 3, and two more 1 kΩ in a row go from there to ground. Its orange wire (Vcc) and yellow wire (Gnd) go to the power cable. Steps are in [build.md](build.md).


- **For ground, never use an ESP32-CAM pin marked GND/R.** On some boards it is wired to reset. With everything unpowered, check with the meter that the chosen GND pin beeps to the GND beside 5V.
- The L298N's 5 V regulator jumper, near its screw terminals, stays on. It powers the driver's own logic from the LiPo.
- The L298N's ENA and ENB jumpers stay on. Speed is set through the IN pins.
- These pins are shared with the memory card slot, so leave that slot empty.
- Pin 12 must be low while the board starts, or it won't start. If that happens, unplug the wire from pin 12 and start it again.
- The wheels may twitch at power-on. Do the first tests with the wheels off the table.

## Safety

**Before the LiPo is used or charged**

1. If it's swollen, soft or damaged, don't use it. Take it to battery recycling.
2. Measure the two outer contacts of its white plug, on DC volts, without letting the probes touch each other. Below 6 V, don't charge it.

**Charging**

- Only the white plug goes into the charger, in its 2-cell port. The [manual](https://www.rotorama.com/assets/docs/5a159029332dbedbeda42884c9e80dff/44431-1/skyrc-e3-manual-en.pdf) allows 100 to 5,000 mAh.
- The charger's maximum of 1.2 A is a little above the usual 0.9 A for this battery. Stay with it the whole time.
- Charge on tile or another surface that can't burn.
- If all lights flash red, unplug the charger from the wall, then the battery.

**Driving**

- Plug the alarm in whenever the LiPo is in use, and stop when it beeps. This battery has no cutoff that we know of.
- Unplug the LiPo when the car isn't being used, and take the alarm off its white plug, because it can slowly drain it.
- **The program must** keep both motors off at start-up, and stop them if no command comes for 0.5 s. Check it with the wheels in the air before the car goes on the floor.
- If the wheels are stuck, let go. A stuck motor gets hot within minutes, and the fuse may not blow.
