# Parts for fennek

Prices are in RM, seen on 2027-01-02. Specs are sellers' claims, and nothing has been measured. All pages were opened unless marked "results only".

**"Free shipping" below means free pickup at a locker or collection point.** Delivery to the door cost RM 5.19 per shop (2027-01-02), so the list now takes the ESP32-CAM from RobotEdu, where the cable and jumper wires come from.

## ESP32-CAM set

Needed: ESP32-CAM, OV2640 camera and the ESP32-CAM-MB USB base, with the pins soldered on. All the boards below show soldered pins in their photos.

| Shop | Price | Camera | Notes |
|---|---|---|---|
| **[HF Craft Tech, Perak](https://shopee.com.my/product/1174178785/29441585769)**, "Complete Set" | 44.90, free shipping | **OV2640, named in the title, text and photo** | 5.0★ from 7 ratings, 34 sold. Micro-USB base with a CH340 chip. Arrives 3 to 4 January. Only 1 left |
| [RobotEdu, Selangor](https://shopee.com.my/product/33091591/2283841191), "ESP32-CAM +USB BASE" | 45.90, free shipping | **"OV\*\*\*\*(Random)"**. The title names OV2640, OV3660 and 5660 | 4.9★ from 858 ratings, 4k+ sold, 153 in stock. Arrives 3 to 4 January. Buying it here means one shop fewer |
| [Sainapse, Selangor, Lazada](https://www.lazada.com.my/products/i2627938187.html) | 44.99 + 9.80 for the base with a cable, + 4.90 shipping | OV2640 in the title | 5.0★ from 10 reviews, seller 98%. The base without a cable is 6.90 |
| [MakerHub, KL](https://shopee.com.my/product/1165814930/24060629884) | 39.95 | **Not suitable:** only the RHYX-M21-45 camera is in stock. Its OV2640 option is greyed out | Same-day delivery |
| Ai Thinker 3-in-1, Penang, Shopee | 46.66 | OV2640 in the title | Results only. 4.8★, 128 sold |

- **Which cameras work:** OV2640, OV3660 and OV5640 are on the list in Espressif's esp32-camera README, and an "OV5660" isn't (checked by the WSL session). So RobotEdu's random camera is an acceptable backup.
- **Cytron** has no ESP32-CAM. Its ESP32-S3 camera board is out of stock.
- **USB plug on the base:** micro-USB. No cable is listed with the HF or RobotEdu sets.
- **Size:** HF's page gives none. Sainapse's photo marks its board 40.5 × 27 mm, and it looks the same. Measure the real one before drawing its mount. Height with the camera isn't stated.
- **Certification:** HF's page says no SIRIM certificate, and RobotEdu's says "Certification/License: No".

**Micro-USB cable:** [RobotEdu](https://shopee.com.my/product/33091591/524211312), 5.00, free shipping, 5.0★ from 428 ratings. About 30 cm, "Power & Data Transfer".

## Power cable

**No USB-A cable with two female jumper ends was found** on Shopee or Lazada.

| Option | Price | Notes |
|---|---|---|
| **[USB-A plug with 2 screw terminals, btsgo.my](https://shopee.com.my/product/126241109/50818945868)** | 4.63 | 5 V, "up to 3A". The page says it has polarity markings. 5.0★ from 7 ratings, 44 sold. From China, 5 to 10 January |
| USB-A plug with 5 screw terminals, Selangor, Shopee | 9.00 | Results only. 4.3★, 52 sold. Local, if the one above takes too long |
| USB cable with two bare wires, Shopee | from 2.89 | Results only. Needs joining to the jumper wires |

It's used with two cut jumper wires from the set below. Those wires are thin, so keep them short (judgement).

## Jumper wires

**[RobotEdu, female to female, 40 pieces](https://shopee.com.my/product/33091591/460617425)**, 3.70 for 20 cm, free shipping. 5.0★ from 3.7k ratings, 687 in stock.

## Battery alarm

**Chosen: the RC Hopez one with a case**, 8.79. See [body_parts.md](body_parts.md#7-battery-alarm-with-a-case). The bare one below is no longer on the list.

| Option | Price | Notes |
|---|---|---|
| **[RC Hopez, Perak](https://shopee.com.my/product/92575144/5611729806)**, "1-8S Tester NO Case" | 7.49, free shipping | 5.0★ from 1.2k ratings. 1 to 8 cells, alarm adjustable from 2.7 to 3.8 V per cell, set to 3.3 V at the factory. "Loud sound". 38.5 × 25.5 × 11.8 mm, 9 g. Arrives 3 to 4 January |
| [MakerHub, KL, BX100](https://shopee.com.my/product/1165814930/28771841974) | 7.95 | 4.8★ from 22 ratings. In a case, with a 9-pin socket. Same-day delivery |

- The plug's 2.54 mm pitch isn't stated on either page. Both are described for the balance plug of LiPo packs.
- With a 3-pin plug, the plug has to go at the correct end of the alarm's pins. Follow the "−" mark on the alarm.

## Plug adapter

**Not needed:** the owner has a travel adapter with a UK plug (2027-01-02). The search is kept in case it's wanted later.

| Option | Price | SIRIM | Notes |
|---|---|---|---|
| **[SUM 740, Jeno Smart Life, Johor](https://shopee.com.my/product/857884608/19956446495)** | 9.90 | "Sirim Approved", and a buyer's review mentions the SIRIM sticker. **The label in the photo shows a sample number, PPA1234567** | 4.9★ from 294 ratings. Four 2-pin sockets on a UK plug. One buyer says it's fused, but the page doesn't. The text says 10 A at most, and the photo says 13 A. 12-month warranty. Arrives 3 to 5 January |
| [SUM 8106N, R3household, Johor](https://shopee.com.my/product/77595007/5832035686) | 5.17 to 5.99 each, **2 at least** | "SIRIM Certified: Yes", but "No" for the certificate and the label | 5.0★ from 14 ratings. Free shipping. No fuse mentioned |
| [Tolus Hardware, Selangor](https://shopee.com.my/product/1544097918/50407997031) | 3.85 | **"SIRIM Certified: No"** | 4.9★, 60k+ sold, built-in fuse. Cheapest, but not certified |

Check that the charger's round pins fit before relying on it.

## 1 kΩ resistors, not buying

Needed: 3 of 1 kΩ, 1/4 W, with wire legs. They protect the ESP32-CAM from the distance sensor's 5 V signal. **Not buying: the owner has five** (2027-01-02). Seen on 2027-01-02, with delivery to the door in Kuala Lumpur.

| Option | Price | Delivery | Total | Arrives |
|---|---|---|---|---|
| **[BCDelectronic.my, China, Shopee](https://shopee.com.my/product/133036903/3936291018)**, 100 pieces, 1% | 2.63 | Free by sea | **2.63** | 15 to 27 January |
| The same | 2.63 | 5.19 | 7.82 | 8 to 9 January |
| [TechMakers, Penang, Lazada](https://www.lazada.com.my/products/-i2623074045.html), "1K", 10 pieces, 1% | 1.00 | 4.90 | 5.90 | 11 to 13 January |
| [kedai elektronik, Selangor, Shopee](https://shopee.com.my/product/161803224/6446269028), 10 pieces, 5%, 2 packs at least | 2.00 | 5.19 | 7.19 | By 6 January |

- All three show resistors with wire legs in the photo. 4.9★ from 37 ratings, 5★ from 66 and 5.0★ from 21.
- The Lazada price was shown for the "10" option. The "1K" option wasn't clicked.
- For the free delivery, choose "Doorstep Delivery (International Sea Shipping)" at checkout.
- Macam Macam DIY has them too, from 0.10 each, but 40 at least, and delivery would be paid again.
