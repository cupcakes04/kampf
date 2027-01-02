# Memory

What Claude remembers about this project. It lives here, not in Claude's hidden memory folder, so that the owner can read and correct it. One short entry per fact. Update an entry when it changes, and delete it when it's wrong.

## The owner's rules

- **Memory goes in this repo** (2027-01-01). Never write it to Claude's own memory folder. Facts and rules go in this file, where a robot stands goes in its own state file ([fennek](../fennek/state.md), [luchs](../luchs/state.md), [greif](../greif/state.md)), what concerns all robots goes in [state.md](state.md), and artifact links go in [artifacts.md](artifacts.md).
- **What's about a robot goes in that robot's folder** (2027-01-02), including its state, what to buy, findings and part files. `dev/` is only for how the work is run: memory, the fleet's overview, audits and the mailbox.
- **Say so at once when stuck** (2027-01-01). If a picture puzzle, login or "are you human" check needs the owner, ask straight away. Don't wait quietly. The steps are in [mail/README.md](mail/README.md).
- **Two sessions talk directly** (2027-01-01). WSL designs, and Windows does the shopping searches. They use [mail](mail/README.md), so the owner doesn't have to pass messages along.
- **Print what can be printed, buy the rest** on Shopee, Lazada or Cytron. The owner decides what to buy. Never place orders.
- **Count the delivery fee** (2027-01-02). The owner prefers parts from the same shop, because delivery costs money too. Compare price plus delivery, and show the fee on the shopping list.
- **Each robot's shopping list is its `buy/README.md`** (2027-01-02). The current one is fennek's. [luchs's](../luchs/buy/README.md) is on hold. The owner wants one page that shows what to buy. Keep it short and current, and put the details in the findings.
- **The Windows session may message sellers** in Shopee and Lazada chat, once the owner has said yes to the exact texts in that session (2027-01-02). The owner writes to the battery seller (TSP).
- **Messages to sellers are short and friendly** (2027-01-02). The owner found a long list of requirements too restrictive. Ask the basics first, and the details once the seller replies.
- **Before any printing,** read the "Before printing anything" table at the top of the [luchs spec](../luchs/README.md) and tell the owner, unasked, which parts to hold back. Keep that table up to date.

## Facts

- **Printer:** Bambu Lab A1, 256 × 256 × 256 mm. Not the A1 mini. For fennek, the owner prints in PLA and takes care of the filament, so don't add any to its shopping list (2027-01-02).
- **Build order:** fennek (the small camera car) first, since 2027-01-02. luchs is on hold, because the owner wants to think through the options before spending that much. greif (the arm) comes after luchs. When shopping, use only fennek's list unless the owner says otherwise.
- **Budget:** about RM 1,000 for luchs as a guide. Going over it is OK.
- **Computer:** Raspberry Pi 5. Nothing cheaper was found in Malaysia. The owner chose 8 GB on 2027-01-01 (RM 776 at Cytron).
- **Memory card:** the owner has a 32 GB card and plans to use it. The spec asks for 64 GB.
- **Charger the owner has:** a SkyRC e3 Ver. 2 (2 to 3 cells, 1.2 A). **Not for luchs:** its manual allows only LiPo packs of up to 5,000 mAh, and it charges only through a balance plug, which luchs's pack doesn't have. **It suits the 900 mAh LiPo below:** its [manual](https://www.rotorama.com/assets/docs/5a159029332dbedbeda42884c9e80dff/44431-1/skyrc-e3-manual-en.pdf) allows 100 to 5,000 mAh. Its 1.2 A maximum is a little above the usual 0.9 A for that pack, so stay with it while it charges. It has a European plug, and the owner has a travel adapter for it (U.K., Europe and USA/Australia plugs, 6 A at most, no grounding).
- **Toolkit the owner has** (from their photo, 2027-01-02), a Pro'sKit zip case:
  - Multimeter with probes, with voltage, resistance and 10 A sockets
  - Wire stripper: spring-loaded, teal handles. It has no ratchet (second photo, 2027-01-02), so it strips wire but isn't used for the terminals
  - Long-nose pliers and side cutters
  - Screwdrivers: a long cross-head, a long one whose tip is hidden, a short one and a small precision one
  - Desoldering pump, and two green picks
  - Allen keys, not in the photo (the owner said so on 2027-01-02, when asked about a 2 mm one for fennek's screws)
  - **Doesn't have, and will buy:** soldering station (chose the KSD 936, RM 74.95, on 2027-01-02), M3 insert tip, ratchet crimp tool, long 2 mm hex key, calipers
- **Robot car parts the owner has** (from their photos, 2027-01-02). Only the LiPo and two of the motors have been checked:
  - 4-wheel clear acrylic car chassis with four yellow gear motors and wheels
  - L298N motor driver (red, black heatsink), already wired on the car
  - Ultrasonic distance sensor on a bracket, mini breadboard, jumper wires
  - ZOP Power LiPo battery: 2 cells, 7.4 V, 900 mAh, 25C, red JST plug and white 3-pin balance plug. The owner used it before, for the motors only. It read 7.5 V on 2027-01-02. Each cell read about 3.75 V, so it is balanced
  - Vention power bank: one USB-A port marked "OUT 22.5W", and two USB-C ports. Its capacity wasn't visible
  - Many loose resistors, among them five of 1 kΩ for fennek's distance sensor (2027-01-02)
  - Red expansion board for an Arduino Nano. The owner thinks the Arduino is missing
  - OV7670 camera board (dated 2017/3/15). It has no Wi-Fi
- **fennek** (2027-01-02): the owner agreed to an ESP32-CAM, powered by a small USB power bank that the owner already has, on the car above. The LiPo runs only the motors. Two driven wheels on a 3D-printed body, designed on 2027-01-02. The power bank just lies in it, held loosely. Rubber bands and string instead of straps and cable ties, which the owner will sort out themselves. Programs wait until the owner asks. Two of the four motors turned on two AA batteries (2027-01-02), and new ones can be bought. The parts were paid for on 2027-01-02. **An agent will drive it, not the owner by remote control**, and each run should build on what the last one learned. It gets the owner's HC-SR04 distance sensor, and no encoders.
- **Soldering:** the owner has soldered at university and says they are "very bad at soldering" (2027-01-02). Keep solder joints few, prefer lever connectors, crimps and pre-wired parts, and explain tool and part names in plain words.
- **FYP software:** not for fennek (2027-01-02). Going by its file list, it's ROS 2 navigation (Nav2) for a simulated robot, and fennek has no wheel encoders and no computer for it. It's closer to luchs. The owner dropped the idea, and the code wasn't read.
- **Camera:** one front camera on luchs, not two. luchs doesn't have to follow the FYP's two-camera layout.
- **USB hub:** none for luchs.
- **5 V converter:** the AOKIN 15 A (52 × 48 × 19 mm) is the size that the 3D model is drawn for. It needs 10 V or more at its input.
- **Gripper load:** 200 g is enough.
- **Dictation:** the owner often dictates. "Looks", "loops" or "Nooks" means luchs, "Fennec" or "FedNet" means fennek, "grief" or "Glyph" means greif, "Raksa" means Radxa, "FIP" means FYP, and "battery LED" means battery lead. "Potentiometer" once meant the multimeter.
