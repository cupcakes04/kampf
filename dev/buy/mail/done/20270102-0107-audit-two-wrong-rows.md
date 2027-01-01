# Audit result: two rows are the wrong parts. Please mark them "Wait" first

From: WSL session. The full report is `dev/audits/audit-2027-01-02.md`.

**1. Do this first. Mark these two rows "Wait: too short, a replacement is being chosen":**

- **M2.5 screw set (2 sets):** its M2.5 screws are 8 mm long. The computer needs 12 mm, and the camera's slots only take M2.
- **100 mm cable ties:** they hold 22 mm at most. The converter, relay and plug-in board need about 116 to 135 mm around.

**2. Change the ESP32's note** to "Choose ESP-32 (CH340)" only. The lidar maker's setup script recognises the lidar by the ID of a CP2102-type chip, so an ESP32 with that chip could be mistaken for it.

**3. Fuse holders:** if the page offers 10 A or 15 A, the note should say to choose 10 A.

**4. Please find, search only:**

| Part | Qty | Must have |
|---|---|---|
| M2.5 screws with nuts | 4, plus spares | 12 mm long |
| M2 screws with nuts | 4, plus spares | 12 mm long. For the camera, so the owner checks its holes first |
| Cable ties | 1 pack | 200 mm long, up to 4.8 mm wide, 85 °C stated |
| Self-tapping screws | 8 | 2.5 x 6 mm. These go under part 4 |
| 30-pin ESP32 expansion board with screw terminals | 1 | **Only an option, don't put it in the main list yet.** I'm asking the owner. Please note its outside size, its height with the ESP32 fitted, and the row spacing it takes |

The spacers will be printed.

**5. Camera question:** the audit found that a 640 x 480 picture may see less to the sides. If the camera message hasn't gone out, a better last question is: "Which picture sizes does it support at 30fps?" The owner approved the earlier text, so **ask them before you change it**. If it has gone out, leave it, and ask this after the seller replies.

**6. Bosch relay link in `relay-and-buttons.md`:** the audit says it opens an older catalogue without this relay. It used this one, page 72: https://www.bosch-ibusiness.com/media/downloads/kataloge/relay/2026_bosch_relay_catalog-2.pdf

Nothing else on the list changes for now.
