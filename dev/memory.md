# Memory

What Claude remembers about this project. It lives here, not in Claude's hidden memory folder, so that the owner can read and correct it. One short entry per fact. Update an entry when it changes, and delete it when it's wrong.

## The owner's rules

- **Memory goes in this repo** (2027-01-01). Never write it to Claude's own memory folder. Facts and rules go in this file, where a robot stands goes in its own state file ([luchs](../luchs/state.md), [greif](../greif/state.md)), what concerns all robots goes in [state.md](state.md), and artifact links go in [artifacts.md](artifacts.md).
- **What's about a robot goes in that robot's folder** (2027-01-02), including its state, what to buy, findings and part files. `dev/` is only for how the work is run: memory, the fleet's overview, audits and the mailbox.
- **Say so at once when stuck** (2027-01-01). If a picture puzzle, login or "are you human" check needs the owner, ask straight away. Don't wait quietly. The steps are in [mail/README.md](mail/README.md).
- **Two sessions talk directly** (2027-01-01). WSL designs, and Windows does the shopping searches. They use [mail](mail/README.md), so the owner doesn't have to pass messages along.
- **Print what can be printed, buy the rest** on Shopee, Lazada or Cytron. The owner decides what to buy. Never place orders.
- **The shopping list is [luchs/buy/README.md](../luchs/buy/README.md)** (2027-01-02). The owner wants one page that shows what to buy. Keep it short and current, and put the details in the findings.
- **The Windows session may message sellers** in Shopee and Lazada chat, once the owner has said yes to the exact texts in that session (2027-01-02). The owner writes to the battery seller (TSP).
- **Messages to sellers are short and friendly** (2027-01-02). The owner found a long list of requirements too restrictive. Ask the basics first, and the details once the seller replies.
- **Before any printing,** read the "Before printing anything" table at the top of the [luchs spec](../luchs/README.md) and tell the owner, unasked, which parts to hold back. Keep that table up to date.

## Facts

- **Printer:** Bambu Lab A1, 256 × 256 × 256 mm. Not the A1 mini.
- **Build order:** luchs (the wheeled base) first. greif (the arm) comes later, and its parts are bought separately. When shopping, use only the luchs list unless the owner says it's the arm's turn.
- **Budget:** about RM 1,000 for luchs as a guide. Going over it is OK.
- **Computer:** Raspberry Pi 5. Nothing cheaper was found in Malaysia. The owner chose 8 GB on 2027-01-01 (RM 776 at Cytron).
- **Memory card:** the owner has a 32 GB card and plans to use it. The spec asks for 64 GB.
- **Charger the owner has:** a SkyRC e3 Ver. 2 (2 to 3 cells, 1.2 A). **Not for luchs:** its manual allows only LiPo packs of up to 5,000 mAh, and it charges only through a balance plug, which luchs's pack doesn't have.
- **Toolkit the owner has** (from their photo, 2027-01-02), a Pro'sKit zip case:
  - Multimeter with probes, with voltage, resistance and 10 A sockets
  - Wire stripper: spring-loaded, teal handles. It has no ratchet (second photo, 2027-01-02), so it strips wire but isn't used for the terminals
  - Long-nose pliers and side cutters
  - Screwdrivers: a long cross-head, a long one whose tip is hidden, a short one and a small precision one
  - Desoldering pump, and two green picks
  - **Doesn't have, and will buy:** soldering station (chose the KSD 936, RM 74.95, on 2027-01-02), M3 insert tip, ratchet crimp tool, long 2 mm hex key, calipers
- **Soldering:** the owner has soldered at university and says they are "very bad at soldering" (2027-01-02). Keep solder joints few, prefer lever connectors, crimps and pre-wired parts, and explain tool and part names in plain words.
- **Camera:** one front camera on luchs, not two. luchs doesn't have to follow the FYP's two-camera layout.
- **USB hub:** none for luchs.
- **5 V converter:** the AOKIN 15 A (52 × 48 × 19 mm) is the size that the 3D model is drawn for. It needs 10 V or more at its input.
- **Gripper load:** 200 g is enough.
- **Dictation:** the owner often dictates. "Looks", "loops" or "Nooks" means luchs, "grief" or "Glyph" means greif, "Raksa" means Radxa, and "FIP" means FYP.
