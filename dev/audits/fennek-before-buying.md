# Audit of fennek before buying, 2027-01-02

By a fresh Claude agent, not a qualified person, at the owner's request. It compared the [shopping list](../../fennek/buy/README.md) with the design files and with public sources. It couldn't see the cart or the Shopee pages.

**Result: nothing on the list was proven wrong, and no part is missing.** Totals, screw and nut counts, fuse, wire sizes, jumper wires and motor voltage were checked and are fine.

## To check before paying

**All settled on 2027-01-02.** The owner said the Allen key, the battery plug and the laptop's port are OK.

| Check | Why |
|---|---|
| ~~The USB plug with screw terminals is the male kind~~ **Yes, by its title and photo** | The same kind of part is sold female too |
| One of the owner's Allen keys is 2 mm | All the M3 screws need it. VIRAL DIY has one for RM 1.00 |
| The battery lead's photo matches the LiPo's red plug | The page only says "JST". In the photo it looks like a JST RCY |
| The owner has tape, a ruler and a small flat screwdriver | The steps use them, and the toolkit notes don't list them |
| The micro-USB cable's other end fits the laptop | It is USB-A, by its title and photo |

## To fix in the design or the steps

1. **Ground pin:** on some ESP32-CAM boards the pin marked GND/R is wired to reset. Never use it for ground. Now in the spec, not yet in the steps.
2. **L298N regulator jumper:** the steps don't say to leave it on. Now in the spec, not yet in the steps.
3. **Red lead:** 4 cm is too short with the connector as drawn. About 55 to 60 mm is needed.
4. **CT-212 connector:** it fits, but clears the tie slots by only about 0.35 mm each side and partly blocks the gate for the LiPo's wires.
5. **Fuse holder:** some are about 40 x 27 x 11 mm, and would have to stand on edge in the 20 mm lane. Measure it first.
6. **Power bank:** the tray assumes its USB-A port is on a short end. It is, but near a corner, so its plug probably hits a front column. The tray has to change before it's printed.
7. **Alarm:** the LiPo's white lead may need about 6 cm to reach it. Measure the lead.
8. **Left wheel:** it may spin at start-up, because pin 15 is normally high then. Connect the LiPo last, with the wheels in the air.

Not checked: the real sizes of the parts, and whether the power bank stays on with a small load.
