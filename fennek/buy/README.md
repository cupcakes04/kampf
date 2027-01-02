# What to buy for fennek

Updated 2027-01-02. Prices are in RM, seen on 2027-01-02. **Nothing has been bought.** Tick a box when you've ordered the part.

**Total: about RM 94: RM 89 for the parts and RM 5.19 for shipping the screws and nuts.** That shipping is free if you pick them up at a Shopee collection point. The pages for the USB plug and lever connector showed no shipping fee, so check those at checkout. The others showed free shipping.

Everything is on Shopee, from seven shops. Details and other options are in [parts.md](findings/parts.md) and [body_parts.md](findings/body_parts.md). What each part must do is in the [fennek spec](../README.md#parts).

| ✓ | Part | Qty | Price | Note |
|---|---|---|---|---|
| ☐ | [ESP32-CAM set, HF Craft Tech](https://shopee.com.my/product/1174178785/29441585769) | 1 | 44.90 | Choose "Complete Set": board, OV2640 camera and USB base, with the pins already soldered in the photos. **Only 1 was left.** If it's gone, take [RobotEdu's](https://shopee.com.my/product/33091591/2283841191) "ESP32-CAM +USB BASE", 45.90. Its camera model is random, but an OV2640, OV3660 or OV5640 all work |
| ☐ | [Micro-USB cable, 30 cm, RobotEdu](https://shopee.com.my/product/33091591/524211312) | 1 | 5.00 | For loading the program. It carries data as well as power |
| ☐ | [Jumper wires, female to female, RobotEdu](https://shopee.com.my/product/33091591/460617425) | 1 set of 40 | 3.70 | Choose "20cm". Two of them also become the power cable. Same shop as the cable |
| ☐ | [USB-A plug with two screw terminals](https://shopee.com.my/product/126241109/50818945868) | 1 | 4.63 | For the power cable: see below. From China, 5 to 10 January |
| ☐ | [Battery alarm, RC Hopez](https://shopee.com.my/product/92575144/5611729806) | 1 | 8.79 | Choose **"BB 1-8S With Case"**. The bare "NO Case" one can short the battery. Plugs into the white 3-pin plug |
| ☐ | [Fuse holder, Macam Macam DIY](https://shopee.com.my/product/88779875/22620284115) | 2, the minimum | 4.30 | Choose "Mini" and "18 AWG". One is a spare |
| ☐ | [3 A fuses, Macam Macam DIY](https://shopee.com.my/product/88779875/19341177333) | 30, the minimum | 3.90 | Choose **"3A (Mini)"**, not "Medium". Same shop as the fuse holder |
| ☐ | [Lever connector, WAGO 221-412, Renew](https://shopee.com.my/product/749265058/42758992776) | 1 | 2.05 | Choose "221-412 (2-Pole)" |
| ☐ | [Battery lead, Macam Macam DIY](https://shopee.com.my/product/88779875/28805077086) | 5 "Male" and 5 "Female" | about 3.80 | Same shop as the fuse holder. Use the one that plugs into the LiPo's red plug. **Check with a meter that red meets red** |
| ☐ | [M3 round-head screws, VIRAL DIY](https://shopee.com.my/product/243397959/4057736472) | 10 of 12 mm, 6 of 16 mm, 6 of 30 mm | 5.52 | Choose "M3 (Allen Key 2mm)", then each length. The car needs 8, 2 and 4 |
| ☐ | [M3 flat-head screws, VIRAL DIY](https://shopee.com.my/product/243397959/3758037442) | 4 of 10 mm, the minimum | 0.68 | Choose "M3" and "10mm". The car needs 2, for the round foot |
| ☐ | [M3 nuts, VIRAL DIY](https://shopee.com.my/product/243397959/6051514471) | 20 | 2.00 | Choose "M3 (Spanner - 5.5mm)". The car needs 16 |

**Order the screws and nuts together**, so you pay that shop's shipping once. You need a 2 mm hex key for the screws.

**Measure the fuse holder before printing the deck**, because no page gives its size.

## Making the power cable

No ready-made USB cable with two female jumper ends was found, so this one is made without soldering:

1. Cut one end off a red and a black jumper wire, and strip about 10 mm. Fold the bare wire double, because it's thin.
2. Screw the bare ends into the USB plug: red to +, black to −. Tug each wire after tightening.
3. **Before connecting the ESP32-CAM**, plug it into the power bank and measure the two free ends. It must read about +5 V with the meter's red probe on the red wire.

You don't need to buy a power bank, a ball caster or a plug adapter.
