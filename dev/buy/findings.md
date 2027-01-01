# Buying findings, 2027-01-01

Results of searching Shopee, Lazada and Cytron for the "To buy" tables in the [luchs spec](../../luchs/README.md#to-buy). Written for the owner and for the next Claude session.

**Status:** search only. Nothing has been bought or added to a cart, and no seller has been contacted. The owner decides what to buy.

**How to read this**

- Prices are in RM, seen on 2027-01-01. Some are after vouchers or a sale that ends within days. Shipping and SST are not included unless stated.
- "Opened" = the product page was read. "Results only" = seen only in search results, so check the page before trusting it.
- Specs are sellers' claims. Nothing has been measured.
- The search was done before the [audit](../audits/audit.md) was read. Where the two disagree, the conflict is marked with the audit's ID (A1, A4 and so on). The audit's fixes are still waiting for the owner's decision.

## Summary

| | RM |
|---|---|
| Parts below, with the 8 GB Raspberry Pi 5 | about 1,791 |

Not included: shipping, SST, memory card, converter, hub, small wiring parts, the "Buy last" table, filament, and the missing parts listed in A8.

These totals count one front camera, the Mascot charger with its UK plug (340.42), and the replacement stop button (9.50). They are over the RM 1,000 guide. The computer and lidar make up about RM 1,090 of the 8 GB total.

**Settle first**

1. Battery: no listing found meets the safety requirements. See [Battery](#battery).
2. Charger: the Mascot 3546 meets the spec on paper, for 340.42 with a UK plug. Its certificate still has to be opened and read. See [Charger](#charger).
3. Lidar: the X3 fits. Still ask the seller whether it is the X3 or the X3 Pro. See [Lidar](#lidar).
4. 5 V converter: settled in the design as the AOKIN 15 A, with the robot shutting down at 10.5 V. Still ask the seller about continuous current.

## Buy first

| Part | Candidate | Price | Page |
|---|---|---|---|
| Computer, **chosen** | [Raspberry Pi 5, 8 GB, Cytron](https://my.cytron.io/p-raspberry-pi-5-with-8gb-ram) | 776.00 | Opened, 48 in stock |
| Cooler | [Raspberry Pi 5 active cooler, Cytron](https://my.cytron.io/p-raspberry-pi-5-heatsink-and-active-cooler) | 22.50 | Opened |
| 2 wheel motors | [JGB37-520 with encoder, option "12V 110 RPM Single Motor"](https://shopee.com.my/product/1079294791/29784895202) | 90.42 (45.21 each) | Opened, 5.0★, 107 sold |
| Lidar | [YDLIDAR X3](https://shopee.com.my/product/957629053/25964631043) | 289.93, free shipping | Opened, 4.9★, 501 sold. 40.5 mm tall (limit 41), beam at 31.2 mm (25 needed). **Fits** |
| Battery | [Vinustore, Penang, option "3S2P 5200mAh"](https://www.lazada.com.my/products/i15024185128.html) | 92.90 | Opened, no reviews, seller 98%. **Don't buy as listed** |
| 1 front camera | [720p USB camera, OV9732, 100°](https://shopee.com.my/product/504384336/24891433972) | 66.81 | Opened, 5.0★, 28 sold |

### Computer

| Board | Price | Notes |
|---|---|---|
| **Raspberry Pi 5, 8 GB** | 776.00 | **Chosen by the owner** (reported by the WSL session). 12-month warranty, four USB-A ports |
| [Raspberry Pi 5, 4 GB](https://my.cytron.io/p-raspberry-pi-5) | 488.20 | The audit's suggested default (A7) |
| [Raspberry Pi 4, 8 GB](https://my.cytron.io/p-raspberry-pi-4-model-b-8gb) | 732.00 | Only RM 44 less than the Pi 5, and slower |
| [Orange Pi 3B, 4 GB](https://shopee.com.my/product/1546156592/56421091437) | 727.64 | 0 sold. The listing goes up to 1,108.61 |
| [Orange Pi 5 Pro, 8 GB](https://shopee.com.my/product/1546156592/40036338454) | 1,774.59 | 0 sold. Much dearer than the Newegg price in A7 |

- **Orange Pi 3B (RK3566):** the spec says no detector speed was found. Two sources now give about 16 to 22 images per second for YOLOv8 nano on its NPU ([DEV post](https://dev.to/zediot/deploying-yolov8-on-rk3566-using-rknn-toolkit-notes-pitfalls-and-benchmarks-12fj), [Qengineering](https://github.com/Qengineering/rknn_model_zoo)), read through search summaries. That is a different model from YOLO26 nano. Its CPU is weaker. [Armbian](https://www.armbian.com/orangepi3b/) lists Ubuntu 24.04 images for it.
- **Radxa and used boards:** nothing found that beats Cytron's Raspberry Pi 5. See the next table.
- **Memory card:** the owner mentioned on a call that they have a 32 GB card and will use it. The spec asks for 64 GB.

**Radxa and used Raspberry Pi 5**, searched later on 2027-01-01. First page of results for each search, on Shopee and Lazada only:

| Board | Result | Price | Page |
|---|---|---|---|
| Radxa ROCK 4D (RK3576) | Not found on either site. Shopee was also searched for "RK3576" | | |
| Radxa ROCK 5C and 5C Lite | Not found. Lazada has only heatsinks for the 5C | | |
| [Radxa ROCK 5B+, 8 GB, Lazada](https://www.lazada.com.my/products/pdp-i14882238905-s128106166097.html) | New, ships from China, 4.90 shipping to KL. Title says Wi-Fi 6, cooler sold separately. No reviews, no warranty, seller 96% | 1,546.61 | Opened |
| Used Raspberry Pi 5 | None. Shopee's "Used" filter gives only a Pi 4 (2 GB, 350.00), a Pi 3 and a Pi Zero 2 W. Lazada was searched by words only, without its "Used" filter | | |
| [New Raspberry Pi 5, Shopee](https://shopee.com.my/product/957629053/24176278355) | Board only, ships from China, free shipping, 4.6★, 128 sold | 1,199.28 (4 GB), 1,547.31 (8 GB) | Opened |

- **Headline prices mislead.** The ROCK 5B+ listing shows 654.95, which is for an 8-inch screen. The Shopee Pi 5 listing shows "from 481.77", but its 4 GB board is 1,199.28. Choose the option before trusting a price.
- **Avoid:** the [Raspberry Pi 4 "8GB" bundle, Penang](https://www.lazada.com.my/products/pdp-i3988411636-s22779156334.html) at 200.00. Cytron sells that board alone for 732.00. The listing has no reviews, and its text says to choose the memory size but offers no choice.
- **Not searched:** Carousell and Facebook Marketplace, where used boards may be more common, and Radxa's overseas resellers.

### Wheel motor

Read from the seller's table and drawing, for the 1:90 gearbox:

| | Listing | Needed |
|---|---|---|
| Speed, no load | 110 rpm | 100 to 110 rpm |
| Rated torque | 3.0 kg·cm at 0.65 A | 1.2 kg·cm |
| Stall torque | 12 kg·cm | 6 kg·cm (A3) |
| Stall current | 2.4 A | 3 A or less |
| Shaft | 6 mm D shaft, off-centre, 21 mm from the gearbox face including the collar | 20 mm or more (A3) |
| Gearbox length | 24 mm | |

| Encoder | 3.3 or 5 V, 2 channels, 11 pulses per motor turn, built-in pull-up resistors | 3.3 V |
| Total length, without the shaft | About 56 to 58 mm, **estimated** | 70 mm or less |

The length adds 24 mm of gearbox, 22 to 23 mm of motor, and 9 to 12 mm of encoder measured from the seller's drawing and photo. The seller gives no total. The margin is over 10 mm, so this is good enough to design with, but measure the real motor.

### Lidar

All sizes in mm. "Beam" is the height of the laser above the lowest point of the lidar.

| Lidar | Price | Height | Beam | What you get | Notes |
|---|---|---|---|---|---|
| [YDLIDAR X3](https://shopee.com.my/product/957629053/25964631043) | 289.93 | **40.5** | **31.2**, from the 3D model | Lidar, USB adapter in a case, USB cable | 94.08 × 66 wide. 4.9★, 501 sold. The title says X3, but its tables say **X3 Pro** |
| [LD14P, established shop](https://shopee.com.my/product/1311794363/55611183926) | 512.82 | 38.8 | 31.2 | Lidar, USB adapter, cables | 96.3 × 59.8 wide. 1 sold |
| [LD14P, new shop, Selangor](https://shopee.com.my/product/1918853588/56021879485) | 165.85 after voucher | 38.8 | 31.2 | **Lidar only.** Needs a 3.3 V USB-serial adapter and a 4-pin 1.25 mm cable | **Risky:** shop 5 months old, 1 rating, none sold |
| STL-19P (D500), same new shop | 320.16 after voucher | 35 | 27.2 | Lidar only | 54 × 46.3 wide. LDROBOT's driver page doesn't name it |
| LD06, established shop | 699.59 | 33.3 | 25.7 | Lidar, adapter, cable | 38.6 × 38.6 wide. Named by the driver |
| LD19 (D300 kit), established shop | 842.29 | 34.8 | 27.0 | Lidar, adapter, cables | 54 × 46.3 wide. Named by the driver |

- **LD14P mounting:** its motor hangs below its feet. The beam is 31.2 above the bottom of the motor, but only 20.2 above the feet. So it must stand on posts about 11 mm high, or have a hole for the motor. These figures come from the [LD14 drawing](https://wiki.youyeetoo.com/en/Lidar/LD14). Waveshare gives the LD14P the same outside size.
- **LD14P speed:** 6 scans per second by default, 2 to 8 possible. Range 8 m, from 0.1 or 0.15 m (Waveshare gives both). Class 1 laser.
- **X3:** YDLIDAR's own datasheet gives no size and says to ask their sales staff. The 40.5 comes from the seller's table. Range 8 m from 0.12 m, 5 to 10 scans per second, 4.8 to 5.2 V, Class 1 laser.
- **ROS 2:** LDROBOT has one driver for the [LD14 and LD14P](https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2) and another for the [LD06, LD19 and STL-27L](https://github.com/ldrobotSensorTeam/ldlidar_stl_ros2). Both say "foxy version and above", without naming Jazzy. YDLIDAR's [SDK table](https://github.com/YDLIDAR/YDLidar-SDK/blob/master/doc/Dataset.md) names the X3, and its [ROS 2 driver](https://github.com/YDLIDAR/ydlidar_ros2_driver) has instructions for Jazzy.
- Datasheets: [LD06](https://enacrobotique.github.io/doc/datasheets/LDROBOT_LD06_Datasheet.pdf), [LD19](https://www.elecrow.com/download/product/SLD06360F/LD19_Datasheet_V1.0.pdf), [STL-19P](https://files.waveshare.com/wiki/D500-LiDAR-Kit/LDROBOT_STL-19P_Datasheet_EN_v1.0(1).pdf).

**Beam height of the X3: 31.2 mm** above the lowest point, and 25 is needed, so it fits. The WSL session measured this in the maker's 3D model, [files/X3_Lidar.stp](files/X3_Lidar.stp), which also gives a height of 40.5 mm. The motor hangs 13.5 mm below the feet. The file is for the X3. It came from Yahboom's [public Google Drive folder](https://drive.google.com/drive/folders/1xHk2roRsXIAzQSYQ34NDX3rL6mj2g8LP), linked from [its GitHub page](https://github.com/YahboomTechnology/EAI-X3-X3ProLidar).

**Question for the owner to send the X3 seller:**

> Hi, is this the YDLIDAR X3 or the X3 Pro?

**Skip the LD14P from the new shop** (WSL session's decision).

### Battery

The listing states: six DMEGC INR18650-26E cells, 56.94 Wh, 12.6 V full, protection board rated 10 A, 16 AWG bare wires. It also says the 10 A board rating "is not a tested continuous-current rating for the complete pack".

**Don't buy as listed.** The page says "no connector fitted", shows no test report, and doesn't list the cutoffs. Buy only if the seller confirms every point below.

**Ask the seller, all of these:**

- fits the plug before sending, with the enclosed (female) contacts on the battery's side
- outside size (limit 73 × 60 × 40 mm)
- common port: charges and discharges through the same two wires
- cell balancing, and cutoff for overcharge, over-discharge and short circuit (A2)
- 10 A continuous for the whole pack
- charging at up to 2.4 A, which the Mascot charger can give
- IEC 62133 or UN 38.3 test report

**Nothing better was found** on Shopee, Lazada or Cytron:

- [TSP 12 V pack, Klang](https://shopee.com.my/product/1263580297/26710007389): 5.0★, 555 sold, fits XH, PH or SM plugs for free. Its own page says "SIRIM Certified: No" and "Certification/License: No". Its six-cell size is 4400 mAh, below the 5000 needed. SM and similar plugs are too small for 10 A (judgement).
- Cytron's LiPo packs, such as 11.1 V 5200 mAh at 155.00: the listing title names no protection board, and LiPo packs like these usually have none (not opened).

**Second search, later on 2027-01-01: makers' own packs. None passes either.** "Not stated" means the page or datasheet doesn't say.

| Pack | Size, mm | Continuous current | What is missing |
|---|---|---|---|
| [DNK Power DNK-LTB3S2PC18M, 5.2 Ah](https://www.dnkpower.com/products/11-1v-5200mah-lithium-ion-battery/), China | Not stated | "≤10 A", 10 A board | Size, cutoffs, balancing, common port, plug, price, and a test report for this pack. Charging is limited to 2 A, and the Mascot gives up to 2.4 A. The page says current, board and wires can be customised |
| [Topwell TWE0439, 6.7 Ah](https://www.topwellpower.com/products/111v-6700mah-18650-3s2p-lithium-ion-battery-pack-for-detector--handheld-device), China | 60 × 42 × 70, **2 too thick** | 1C, so 6.7 A. **Too low** | Protection, balancing, plug, price. Lists IEC 62133 and UN 38.3 without numbers |
| [Blusenergy 18650-3S2P, 5.2 Ah](https://www.blusenergy.com/products/blusenergy-18650-3s2p-11.1v-5200mah-battery-power-tools), Hong Kong | Not stated | 10 A, not said to be continuous | Size, balancing, common port, price. Names the three protections, and offers XT60. Certificates are listed for the company, not this pack |
| [VTC18650-3S2P, 6.9 Ah](https://vtcbatt.com/vtc18650-3s2p-11-1v-6900mah-lithium-ion-rechargeable-battery-pack/), China | 39 × 64 × 68, **4 too wide** | 8 A. **Too low** | Balancing, plug, price, test report |
| [GEB 803450, 5.2 Ah](https://www.geblipo.com/product/geb-803450-11-1v-5200mah-lipo-battery-pack/), China | 105 × 50 × 24.5, **too long** | 10.4 A | The only one stating both 10 A continuous and balancing, but it's a soft LiPo pack and doesn't fit |
| [RS PRO 144-9414, 5.2 Ah](https://docs.rs-online.com/400d/A700000008880215.pdf), sold by RS Malaysia | 55 × 68 × 41, **1 too thick** | 3 to 4 A. **Far too low** | Balancing, test report, plug. Thin 22 AWG wires. Its datasheet has cutoffs and a common port, but mixes up two models. The shop page gave an error, so no RM price |
| [BatterySpace LR1865SK, 5.2 Ah](https://www.batteryspace.com/Li-ion-18650-Battery-10.95V-5.2Ah-56.94Wh-7A-rate-2x3S/S-LR1865SK.aspx), USA | 76 × 64 × 38, **too big** | 7 A. **Too low** | Balancing, plug. US$85.90. "UN38.3 Passed" in the title |

None of these pages mentions shipping to Malaysia.

**Most likely to work: a custom pack, ordered against a written spec.** The ready-made packs fail on current, size, or missing proof. Two makers to ask:

- **TSP New Energy Technology**, which has the Shopee shop below and above. Search results for its website say it builds custom 18650 packs in Malaysia and picks the protection board to suit the current. The site's security certificate had expired, so it wasn't opened.
- **DNK Power**, if it accepts an order for one pack and can ship lithium batteries here.

**Question for the owner to send:**

> Hi, can you make one 3S2P lithium-ion pack, 11.1 V, 5000 mAh or more, no larger than 73 × 60 × 40 mm including the wrap? I need: 10 A continuous for the whole pack, charging at up to 2.4 A through the same two wires, cell balancing, and cutoffs for overcharge, over-discharge and short circuit. Please fit an XT60 plug with the enclosed (female) contacts on the battery. Which cells and protection board would you use, can you send their datasheets and an IEC 62133 or UN 38.3 report for the pack, and what is the price?

**Earlier alternative:** [TSP, Selangor, 12V 7000mAh](https://shopee.com.my/product/1263580297/28650946102), 126.00, 4.9★, 34 sold, makes custom packs. The photo shows a long flat pack that probably doesn't fit, so ask for a 2 × 3 block.

**Avoid:** the "12800mAh" 3S2P packs at about RM 50. Six 18650 cells can't hold that much.

### Front cameras

The listing states 1280 × 720 at 30 fps, "100 degree distortion free", Linux, adjustable focus. The drawing shows a 38 × 38 mm board, 16 mm in front of it and 5.1 mm behind, so the bare board fits the limits.

**Ask the seller:** whether 100° is the *horizontal* view, whether the board comes out of its metal case, and whether it runs 640 × 480 at 30 fps.

| Alternative | Price each | Notes |
|---|---|---|
| [Mini USB camera, "2MP 60FPS" + "3.7mm Lens"](https://www.lazada.com.my/products/i15033379486.html) | 101.60 | 90° stated, 15 × 15 mm body, 2 m cable. Needs a different mount. No reviews |
| [1080p module, 130°](https://shopee.com.my/product/110869615/28182026955) | 41.58 | Wider than the spec. 35 × 15 × 13.1 mm, 640 × 480 at 30 fps stated |
| [OV9726 module, 42° or 70°](https://shopee.com.my/product/962270827/23280666000) | 26.89 | Too narrow |

## Electrical parts

| Part | Candidate | Price | Page | Still to check |
|---|---|---|---|---|
| ESP32 | [MakerHub, KL](https://shopee.com.my/product/1165814930/22789260417), option "ESP-32 (CH340)" or "(CP2102)" | from 8.46 | Opened, 5.0★, 10k+ sold | Price of the chosen option. These two are the 30-pin boards |
| Motor driver | [Cytron MDD3A](https://my.cytron.io/search?search=MDD3A) | 39.06 | Results only | |
| Charger, **leading candidate** | [Mascot 3546, 3-cell, element14 Malaysia](https://my.element14.com/mascot/3546135000/battery-charger-sm-3-cell-2-2a/dp/3267245), plus its [UK plug](https://my.element14.com/mascot/127200/uk-exchangeable-ac-plug-adapter/dp/3267251) | 330.62 + 9.80 | Opened, 9 and 295 in stock | Read its certificate. Delivery and tax. See [Charger](#charger) |
| Charger, earlier | [Johor seller, "Safety Mark Approved", 12.6 V](https://www.lazada.com.my/products/i14920308699.html) | 15.90 for 2 A | Opened | **Don't buy.** The 2 A option is out of stock. See [Charger](#charger) |
| Power switch | [LAFVIN round rocker, 20 mm hole](https://shopee.com.my/product/365942974/26957985280) | 2.48 | Opened, 4.9★, 6k+ sold | Rated 20 A at 12 V DC. Follows A4, so **the opening must change from 19 × 13 mm to 20 mm round** |
| Charging connector | [SP13 2-pin, option "Nut Type"](https://www.lazada.com.my/products/i4670549410.html) | 23.00 | Opened, no reviews, seller 81% | Photo of the panel half: it must have the female contacts (A20). Also cap, current rating and depth |
| Stop button | [FILN 16 mm, 1NO 1NC, twist to release](https://www.lazada.com.my/products/i15045564236.html) | 27.39 | Opened, no reviews | **Don't buy as listed:** no DC rating |
| Stop button, **replacement** | [TechMakers, Penang, option "LA16-11ZS-16mm"](https://www.lazada.com.my/products/pdp-i3048758180-s15153431058.html) | 9.50 + 4.90 shipping | Opened, 4.6★, 46 sold, seller 98% | Sizes and rating are [below](#relay-and-buttons) |
| Start button | [12 mm flat head, KL](https://www.lazada.com.my/products/i14980124888.html) | 5.80 | Opened, seller 92% | Choose "Flat head 12-24V". DC rating. Sizes are [below](#relay-and-buttons) |
| Relay | [Bosch 12V 30A, 0986AH0140](https://shopee.com.my/product/91836532/20513014003) | 7.35 | Opened, 4.9★, 859 sold | Normally open, no built-in diode. Sizes are [below](#relay-and-buttons) |
| Fuse holders | [DaierTek, 5 pieces, 18 AWG, with 10 A and 15 A fuses](https://www.lazada.com.my/products/i3898587554.html) | 10.98 | Results only, 144 sold | In-line, without the screw tab in the spec. **Never fit the 15 A fuses: throw them away.** The pack has enough holders for the 10 A, 3 A and 7.5 A fuses |
| Wire | [18 AWG silicone, 1 m red + 1 m black](https://shopee.com.my/product/53025383/24726587370) | from 1.72 | Results only | Price of the 18 AWG option |
| Plug pair | [XT60, Cytron](https://my.cytron.io/search?search=XT60) | 4.00 | Results only | |

**Relay:** several searches on both sites found none that states a built-in diode. The proposal is the Bosch relay with a separate 1N4007 diode across its coil, striped end to the positive side. The owner said on a call that they're fine with the Bosch one. The spec, the wiring steps and the 3D model still assume a relay with the diode inside. This is separate from the 1N4007 already listed under small wiring parts.

**Rejected switch:** [Luminense KCD1, 19 × 13 mm type](https://shopee.com.my/product/63040732/19680496679). The title says 20 A at 12 V DC, but the description gives only AC ratings, which matches the warning in A4.

### Relay and buttons

**Bosch 0 986 AH0 140**, from page 73 of [Bosch's relay catalogue](https://www.boschoffhighway.com/xc/media/ledi/news/general_news/download_pdf/2020_03_10_relay_catalogue_en.pdf) (sizes in mm):

| | |
|---|---|
| Contact | Normally open, 4 pins: 85 and 86 are the coil, 30 and 87 the contact |
| Rating | 12 V, 30 A, -40 to +85 °C |
| Diode or resistor across the coil | Neither, so the separate 1N4007 is needed |
| Body | 26.4 × 26.4 × 25 |
| Total height | 51.7, with blades and mounting tab |
| Blades | 11.2 long, 6.3 × 0.8 |
| Blade layout, seen from below | 85 left and 30 right, 17.6 apart. 86 top and 87 bottom, 21.45 from the outer end of 86 to the outer face of 87. 87 is turned 90° to the other three |
| Mounting tab | On top, with one hole. Hole size not given |

Coil current was not found.

**The mounting tab.** No affordable relay without a tab was found with proven sizes:

| Option | Price | Notes |
|---|---|---|
| **Bosch 0986AH0140, tab cut off** | 7.35 on Shopee, from 6.10 on Lazada | The body fits the 30 × 30 × 28 limit. The drawing and photos show the tab as part of the plastic cover. Bosch doesn't say that it can be cut. **Judgement:** cut it well away from the body, and throw the relay away if the cover cracks |
| [CMA31-A-R, 40 A](https://www.lazada.com.my/products/pdp-i4674593999-s26233857669.html) | 37.56 + 1.90 shipping | No tab in the photo, 4 blades. No reviews, and no sizes stated |
| Bosch 0 986 332 209 | Not found for sale here | No tab, 30 A, normally open, with a resistor across the coil. The right part if a local car shop has it |

The Bosch 0986AH0453 has a tab too. The "tall body" HWBK/Kaito relay has narrower blades, so it doesn't fit the spec.

| | Stop button (FILN) | Start button (12 mm flat head) |
|---|---|---|
| Panel hole | 16 mm | 12 mm |
| Head width | 25 mm | 13.8 mm |
| Depth | 46 mm in total, head and pins included. Behind the panel about 28 mm, **estimated** from the drawing | 19 mm from under the head to the pins, thread 11.2 mm |
| Contacts | 1NO + 1NC, 3 pins, latching, twist to release | Text says 1NO 1NC, momentary. The drawing shows 4 terminals, which doesn't match 1NO 1NC plus the light |
| Rating | **Not stated** | "Max current 4A", no voltage given |

**Replacement stop button, LA16-11ZS:** 16 mm hole, latching, twist to release, 1NO + 1NC. [VIOX](https://viox.com/product/la16-16mm-miniature-push-button-switches-buzzers/), a maker of this type, rates it 1 A at 24 V DC, with a head of about 23.6 mm and 22 mm of depth behind the panel. So it meets the spec. Two cautions:

- These figures are VIOX's, and the Lazada listing doesn't name its maker. Its title says "10A, 660V", which belongs to the larger 22 mm models.
- Check with a meter that the normally closed contact opens when pressed, before fitting it.

**Ask the sellers:** the maker and DC rating of the LA16 button, the DC rating of the start button at 12 V, and the start button's terminal layout.

### Charger

**Leading candidate: [Mascot 3546 LI, 3-cell, part 3546135000](https://my.element14.com/mascot/3546135000/battery-charger-sm-3-cell-2-2a/dp/3267245)**, from element14 Malaysia. It costs 330.62, plus 9.80 for the [UK plug, part 127200](https://my.element14.com/mascot/127200/uk-exchangeable-ac-plug-adapter/dp/3267251): **340.42**, before any delivery charge and tax. Both are in UK stock, 3 to 4 business days.

From Mascot's datasheets ([2017](https://asset.conrad.com/media10/add/160267/c1/-/en/001681576DS01/fiche-technique-1681576-mascot-3546-126v22a-bloc-chargeur-2200-ma-li-ion.pdf), [2025](https://docs.rs-online.com/cfca/A700000014193238.pdf)):

| | Mascot 3546, 3-cell | Needed |
|---|---|---|
| End voltage | 12.6 V ± 0.1 V | 12.6 V |
| Current | 2.2 A ± 0.2 A | 2 A |
| Method | CC, then CV, then off below 100 mA or after 1 hour of CV | CC/CV |
| Safety standards | EN/IEC 60335-2-29 (battery chargers) and EN/IEC 60601-1 (medical). "UL Approved" | Certified, named |
| Protection | Reversed polarity, short circuit, wrong battery voltage, 72-hour timer | |
| Mains | Socket for a clip-on UK plug, sold separately | UK plug |

**Still to do or know:**

- **Read the certificate.** element14 links a "[Certificate of Conformity](https://www.farnell.com/datasheets/4002460.pdf)" on the product page. It wouldn't load for Claude, so its contents are unchecked. The owner should open it before buying, and check that it names the 3546 and the safety standard.
- **No SIRIM or ST mark** is mentioned. The approvals are European and American.
- **It can give 2.4 A,** so the battery must accept that. It is under the 3 A charging fuse.
- **Charge with the robot switched off.** The charger stops when the current falls below 100 mA, and a running robot would upset that (judgement).
- **Output plug:** 2.1 and 2.5 mm barrel plugs. The spec already replaces the plug with the SP13 one. Check the polarity with a meter first.

**Second choice: [RS PRO 173-5590](https://my.rs-online.com/web/p/battery-chargers/1735590)**, 282.82 from RS Malaysia, UK plug included, 27 in stock. Free delivery over RM 150.

- [Its datasheet](https://docs.rs-online.com/219f/A700000008975979.pdf) says 3 cells, 2 A, IEC/EN 60335-2-29 and UL 1310.
- **It never states the 12.6 V end voltage or CC/CV**, and the shop page says 11.1 V. No certificate is linked. Ask RS to confirm these before buying.
- Its output plugs can be fitted either way round, which reverses the polarity. That is easy to get wrong.

**Rejected:** don't buy these.

| Charger | Price | Why not |
|---|---|---|
| [Johor, "Safety Mark Approved"](https://www.lazada.com.my/products/i14920308699.html) | 15.90 | 2 A is out of stock. The photo shows the "Safety Mark" logo, which is Singapore's scheme, not SIRIM. No certificate number |
| [Beeee.store, KL](https://shopee.com.my/product/133059804/41204799906) | 14.50 | 4.9★, 61 sold, UK plug. No certificate, and doesn't say CC/CV |
| [Vinustore, Penang](https://www.lazada.com.my/products/pdp-i15026362876-s128788238362.html) | 33.51 | Two flat pins, not a UK plug. No certificate |
| [TalentCell 12.6 V 2 A](https://talentcell.com/charger/ac-dc/12-6v-lithium-battery-charger/12-6v-2a-charger.html) | | Says it is UL, FCC, CE and RoHS approved, but wasn't found for sale here |

**Not found:** a web search for local battery, e-bike and power tool shops with a SIRIM-labelled 12.6 V charger gave no Malaysian shop. Such shops may still have one over the counter.

## Small parts

From Lazada search results only, so check each page. Search the name to find it. Prices are before shipping.

| Part | Candidate | Price | Notes |
|---|---|---|---|
| Computer power lead | "Essager PD100W C-C Elbow" cable, Selangor, 51 sold | 10.52 | The title states 5 A and 100 W, with a right-angle plug. Cut it and use the red and black wires |
| | [USB-C to bare wire, 0.26 m](https://www.lazada.com.my/products/pdp-i14952442787-s128442180841.html) (opened) | 3.17 | **Don't use:** no current rating stated |
| USB cables, 20 to 25 cm | "25cm Short USB Type C Cable 3A Data Micro USB", 117 sold | 7.08 | Comes as USB-C or micro USB. Choose once the ESP32, camera and lidar plugs are known. The X3 comes with a cable, and so may the camera |
| 1N4007 diodes | "5pcs 1N4007 Diode", Penang, 833 sold | 1.00 | |
| Resistors | "10 pcs of Resistor 1% 0.25W", Penang, 182 sold | 1.00 per value | Title lists 4.7K and 47K. Buy 10K from "10pcs 1/4w Resistor", Penang, 2.50 |
| 3-pin JST-SM plugs | "3 Pin JST SM Male Female Plug", 184 sold | 6.18 | |
| 5-way lever connectors | "WAGO 221 Lever Nuts", option 221-415, Selangor, 708 sold | from 2.15 | Check the price of the 221-415 option |
| Motor fuses (PTC), 0.75 A hold, 1.5 A trip | "PTC RXEF/XF005...XF075 60V 72V", Shopee, Perak, 5.0★, 99 sold | from 1.50 | Choose 075. **Wait for the real motor's stall current** |
| Second blade fuse holder, 7.5 A fuse | Use one from the DaierTek pack above | | A 7.5 A fuse is not in that pack: buy one separately |
| Fork terminals for the converter | "1PC SV1.25-3 / SV1.25-4 Fork Terminal (RED)", Perak, 1.1K sold | 0.19 each | Red, for 22 to 16 AWG. Measure the converter's screw first: -3 fits M3, -4 fits M4 |
| Spade terminals, 6.3 mm | "AOKIN 100pcs 50pairs 6.3mm 16 14AWG", 250 sold | 10.50 | Blue, for 16 to 14 AWG. 18 AWG wire needs the **red** size |

**Power lead warning:** fed from a plain 5 V supply, a Raspberry Pi 5 limits its USB ports to 600 mA in total. Setting `usb_max_current_enable=1`, or `PSU_MAX_CURRENT=5000`, raises that to 1.6 A ([Raspberry Pi white paper](https://pip-assets.raspberrypi.com/categories/685-app-notes-guides-whitepapers/documents/RP-009856-WP-1-USB%20Power%20delivery%20on%20Raspberry%20Pi%205.pdf), read through a search summary). The X3 alone can draw 500 mA and asks for a supply good for 1 A, so the setting is needed.

## 5 V converter

Asked for after A1: input 9 to 12.6 V, fixed 5 V, 8 A continuous. Best size up to about 50 × 36 × 22 mm, or up to 65 × 60 mm if it is 20 mm high or less.

**No listing states a continuous current.** They say "max" or give only the number, so the 15 A and 20 A options are there for margin.

| Candidate | Price | Input | Output | Size, mm | Connections | Notes |
|---|---|---|---|---|---|---|
| [AOKIN, option "12V 24V to 5V 15A"](https://www.lazada.com.my/products/i15044660756.html) | 29.83 + 4.90 shipping | **10 to 30 V** | 15 A "max", ±1.5% | **52 × 48 × 19**, tabs included as drawn | 4 screw terminals | **Fits.** Plastic case, sealed. Overload, overheating and short-circuit protection stated. 5★ from 38 reviews, some from other sites, 45 sold, seller 96% |
| [RCNUN, option "12V(8-36V)_5V 20A"](https://www.lazada.com.my/products/pdp-i4792183044-s27044624611.html) | 38.81 + 1.90 shipping | **8 to 36 V** | 20 A | 64 × 57 × **22** | 4 wires | **2 mm too tall.** Metal case with fins. Overload, short-circuit and low-voltage protection stated, overheating not. No reviews. 15 A costs the same, 10 A is 31.30 |
| [Fulree, option "5V 10A"](https://www.lazada.com.my/products/pdp-i4780864648-s26957972728.html) | Not checked | 10 to 35 V, but its table says 20 to 35 V | 10 A "max" | 64 × 58 × 22 | 4 wires | Too tall. Contradicts itself on input. The 20 A model is 74 × 74 × 32 |
| [Daygreen B15-1224-05](https://www.lazada.com.my/products/pdp-i15044218614-s128874448334.html) | 71.90 + 1.90 shipping | 10 to 30 V | 15 A "max", but also "Output Current: 10A" | 66 × 58 × 23 | 4 screw terminals | Too big. Says "100% full stable output current" and "100% burn-in test" |

- **Hole spacing** is not stated for any of them. From the RCNUN photo it is about 54 mm between two holes, **estimated**. The AOKIN has one round hole and one slot on opposite sides.
- **The choice:** the AOKIN fits, but may cut out when the battery drops below 10 V. That is about 3.3 V per cell, nearly empty. It works if the robot shuts down before then, for example at 10.5 V, allowing for voltage drop when the motors pull hard.
- **Ask the seller before buying:** continuous current at 12 V in and 5 V out without a fan, and the lowest input voltage at that current.
- Nothing of 50 × 36 × 22 mm or smaller was found with a stated continuous 8 A. Cytron has no matching converter.

## On hold

**Don't buy these until the audit points are settled.**

| Part | Candidate | Price | Why it's on hold |
|---|---|---|---|
| 5 V converter, earlier candidate | [Diymore 9–16 V to 5 V, 10 A](https://shopee.com.my/product/145270449/27586650856) | 11.24 | A1. Fixed output, 20 × 20 × 12 mm. 4.0★ from 4 ratings. The page says both "10A, Max" and "10A high current continuous". A board this small will run hot, so ask for the continuous current without extra cooling |
| USB hub | [4-port board, 57 × 30 mm](https://www.lazada.com.my/products/i15025307103.html) | 24.70 | A5. Not needed for luchs with a Raspberry Pi 5, which has four USB-A ports. The listing says its ports are USB-C |

Other converters seen:

- [Fixed 5V 8A board](https://www.lazada.com.my/products/i14952818419.html), 20.36. The seller recommends staying below 5 A for continuous use, so it's too weak under A1.
- [Meterk sealed 5 V 10 A](https://www.lazada.com.my/products/i4291963328.html), 28.26, Selangor. 65 × 57 × 23 mm, so it only fits if the converter gets a new place.
- [XL4016 8 A](https://shopee.com.my/product/1165814930/27423190880), 13.55. Adjustable, so the spec rules it out.

## Not searched

- Most of "Buy last". The motor above has a 2.4 A stall, which matters for the resettable fuses (A10).
- Some small parts: 3 A fuse, 22 AWG wire, jumper wires, foam, heat-shrink, cable ties, threadlocker, M2.5 screws.
- The missing parts listed in A8.

## greif, for later

Found before the arm was put on hold. Prices will change.

| Part | Candidate | Price | Notes |
|---|---|---|---|
| 4 servos | [Feetech STS3215 12 V, LazMall](https://www.lazada.com.my/products/i15007642055.html) | 587.76 (146.94 each) | 30 kg·cm at 12 V, 2.7 A stall, metal gears, 45.2 × 24.7 × 35 mm. The photo shows horns and screws, but the text doesn't list them. No reviews |
| Servo bus board | [Diymore, 9–12.6 V, UART](https://shopee.com.my/product/145270449/41727353095) | 29.02 | 42 × 33 mm, for ST/SC series servos. 5.0★, 52 sold |

Cheaper servos: [Shopee, 111.11](https://shopee.com.my/product/163288183/54159718417) is the motor only, without a horn. [Lazada, 94.65](https://www.lazada.com.my/products/i15020698816.html) shows horns in the photo, but the text lists only the servo.

## For the next session

1. Read this with the [audit](../audits/audit.md), and get the owner's decisions on A1 to A8.
2. The owner can send the seller questions above. Don't message sellers without asking the owner first.
3. Fill in "Chosen parts" in the luchs spec only once the owner has chosen.
4. Shopee shows a puzzle when searched quickly. Claude can't solve it, so ask the owner directly, then search one page at a time.
