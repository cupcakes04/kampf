# greif: spec sheet

Robot arm with 3 joints, a gripper and a camera, mounted on [luchs](../luchs/README.md).

**Build rule:** 3D print what can be printed, buy the rest online.

**Status:** proposed design, drawn in 3D. Nothing has been bought, printed or measured.

**Where it stands and what's next:** see its [state](state.md).

**On hold: luchs is built first.** Don't buy or print the arm's parts yet. The buying list below is kept for when its turn comes.

**3D model:** [Greif robot arm](https://claude.ai/artifact/BRNozZQwzafar8JPqpgE7W), with the assembly steps and print files in its Build it tab.

**Source column:** *choice* = our own pick or estimate, *calculated* = worked out from the other numbers, *listing* = seller's page, not confirmed, *model* = measured or simulated in the 3D model.

> **To fix when greif's turn comes** (from the [audit](../dev/audits/audit.md), not done yet):
>
> - **Bolts:** luchs's top deck is 6 mm thick, not 4 mm as the 3D model's steps say. Use 16 mm M3 bolts.
> - **Shoulder servo:** holding 200 g at full reach needs about 11 kg·cm all the time, and this servo is rated for about 10. Limit the time at full reach, or choose a stronger one.
> - **Power:** the arm needs its own fuse of about 5 A after luchs's stop relay, and a current limit in software.
> - **Driving:** luchs may only drive with the arm folded.

## Arm

| | Value | Source |
|---|---|---|
| Joints | 3: base turn, shoulder, elbow | choice |
| Shoulder to elbow | 130 mm | choice |
| Elbow to gripper tip | 150 mm | choice |
| Position on luchs | centre of the top deck | choice |
| Shoulder position | 69 mm above the base flange, 28 mm forward of the turning axis | model |
| Shoulder height above the floor, on luchs | 214 mm | model |
| Joint limits | turn ±120°, shoulder −85° to 125°, elbow 0° to 130° | model |
| Mass, with the camera | 0.735 kg | model |
| Mounting | 90 mm round flange, four M3 screws on a 76 mm circle, 20 mm cable hole | choice |

## Reach and load

| | Value | Source |
|---|---|---|
| Full reach from the shoulder | 280 mm | calculated |
| Reach past the front of luchs, arm level | 188 mm | model |
| Reach past the front of luchs, 20 mm above the floor | about 105 mm, with the elbow bent over the deck edge | calculated |
| Target payload | 150 g | choice |
| Maximum payload | 200 g | choice |
| Shoulder torque at 200 g, full reach | 1.29 N·m peak (13.2 kg·cm), 44% of stall | model |
| Elbow torque at 200 g, forearm level | 0.52 N·m peak (5.3 kg·cm), 18% of stall | model |

## Gripper

| | Value | Source |
|---|---|---|
| Type | two fingers on parallel links, driven by one servo, so the pads stay square | model |
| Opening | 61 mm | model |
| Widest object tried in simulation | 58 mm, 200 g block | model |
| Palm width | 78 mm | model |

## Servos

| | Value | Source |
|---|---|---|
| Type | 12 V serial bus servo, 30 kg·cm stall torque or more | choice |
| Quantity | 4: one per joint, one for the gripper | choice |
| Size the brackets are drawn for | 45.2 × 24.7 × 35 mm (Feetech STS3215) | listing |
| Mass | 55 g each | listing |
| Stall current | 2.7 A each | listing |
| Control board | servo bus board, connected to the ESP32 on luchs | choice |
| Base bearing | 40 × 52 × 7 mm, takes the tilting load off the base servo | choice |

Many of these servos also come in a 7.4 V, 19.5 kg·cm version. It is too weak here: 200 g at full reach would need about 67% of its stall torque.

## Camera

A small USB camera on a printed mount above the palm, looking down 45° at the fingertips. It moves with the arm.

| | Value | Source |
|---|---|---|
| Largest camera | 32 × 32 × 25 mm including the lens, about 15 g | model |
| Clear picture, gripper open | 83%, both fingertips visible | model, with a 90° lens |
| Clear picture, gripper closed | 63%, only the very tips visible | model, with a 90° lens |
| Cable | along the outside of the upper link, with a loose loop at each joint | model |

A held object hides part of the view. The mount has not been stress tested.

## Strength

Estimates from the 3D model's stress tests, one part at a time, with a target safety factor of 2. Drops, collisions, screws, gear teeth and wear were not tested.

| Load | Safety factor |
|---|---|
| Sideways shove of 20 N at the gripper, on the upper link | 3.2 |
| Gripper crank at full force (72 N) | 2.45 |
| Gripper finger at full force (72 N) | 3.2 |

## Printing

Printer: Bambu Lab A1. Every arm part fits on the bed. Material: PETG. The base, turret and upper link need some supports.

**Don't print until a real servo is measured.** Its shaft position, case depth, horn size and horn screw circle are typical figures.

## Safety

The joints and gripper can pinch hard. Start at low speed and torque, and keep fingers clear while the arm is powered.

## Open points

- **Gripper angle:** with 3 joints, the gripper's tilt can't be set separately from its position. A wrist servo would fix that, but it adds weight and lowers the payload.
- **What to pick up:** not decided. Smooth or slippery objects may need rubber pads.
- **Bench use:** with the arm laid straight back, the camera mount reaches about 6 mm below the base, so it would touch a table.
- **Base servo:** it can only be replaced after taking the shoulder servo out.

## To buy (later, separately from luchs)

Any model that meets the requirements is fine. Choose and record parts as described in the [luchs spec](../luchs/README.md#to-buy).

| Part | Qty | Must have | Example |
|---|---|---|---|
| **Servo** (first of the arm parts) | 4, same model | Works at 9 to 12.6 V; 30 kg·cm stall torque or more **at 12 V**; serial bus control; reports its position; metal gears; 45.2 × 24.7 × 35 mm body; horn and screws included | Feetech STS3215 12 V, Waveshare ST3215 |
| Servo bus board | 1 | Matches the servo's protocol; 9 to 12.6 V input; serial (UART) input for the ESP32 | Waveshare Bus Servo Adapter (A) |
| Arm camera | 1 | USB, works without a driver (UVC); 640 × 480 at 30 fps or better; about 90° horizontal view; **32 × 32 × 25 mm or smaller**; mounting holes up to 29 mm apart | USB camera module. The same model also fits luchs's front cameras |
| Base bearing | 1 | 40 mm inside, 52 mm outside, 7 mm thick; sealed | 6808-2RS |

A servo with a different body size can still work, but the printed brackets would have to be redrawn. Note that in the price comparison.

### Chosen parts

| Part | Chosen model and link | Real size | Full price (RM) |
|---|---|---|---|
| | | | |
