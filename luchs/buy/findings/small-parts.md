# Boards, wiring and small parts

Prices are in RM, seen on 2027-01-01, before shipping and tax unless stated. Specs are sellers' claims, and nothing has been measured. "Opened" means the product page was read. "Results only" means it was seen only in search results.

## Boards, fuses and wire

| Part | Candidate | Price | Page | Still to check |
|---|---|---|---|---|
| ESP32 | [MakerHub, KL](https://shopee.com.my/product/1165814930/22789260417), option "ESP-32 (CH340)" | 25.16 | Opened, 5.0★, 10k+ sold, 210 in stock | 30 pins, as the page says. The 8.46 listed earlier is the price of the shop's own expansion board, not of the ESP32. **Not the CP2102 one:** the lidar maker's setup script could mistake it for the lidar |
| Motor driver | [Cytron MDD3A](https://my.cytron.io/search?search=MDD3A) | 39.06 | Results only | |
| Fuse holders | [DaierTek, 5 pieces, 18 AWG, with 10 A and 15 A fuses](https://www.lazada.com.my/products/i3898587554.html) | 10.98 | Opened, 5★ from 151 reviews | Choose "10A" (10.98). "15A" is 11.34, and "15A-15PCS" is 27.86. The page doesn't say which fuses come with each. In-line, without the screw tab in the spec. **Never fit the 15 A fuses: throw them away.** The pack has enough holders for the 10 A, 3 A and 7.5 A fuses |
| Wire, main power | [16 AWG silicone, red or black, Vinustore, Penang](https://www.lazada.com.my/products/pdp-i15024207150.html) | 2.69 per metre | Opened, no reviews, seller 98% | 2 m of each colour: order them separately. Tinned copper, 1.3 mm², 3.0 mm thick, -60 to 200 °C. Replaces the 18 AWG wire, which limits a spade terminal to 7 A |
| XT60 lead, male | [Vinustore, Penang, options "XT60" and "Male"](https://www.lazada.com.my/products/pdp-i4016556289.html) | 5.90 | Opened, 5★ from 1 review, seller 98%, almost sold out | 16 AWG, about 10 cm, red and black. The picture of "Male" shows the pins, which is the robot side. Same shop as the 16 AWG wire |

## Wiring parts

From Lazada search results only, unless stated, so check each page. Search the name to find it.

| Part | Candidate | Price | Notes |
|---|---|---|---|
| Computer power lead | "Essager PD100W C-C Elbow" cable, Selangor, 51 sold | 10.52 | The title states 5 A and 100 W, with a right-angle plug. Cut it and use the red and black wires |
| | [USB-C to bare wire, 0.26 m](https://www.lazada.com.my/products/pdp-i14952442787-s128442180841.html) (opened) | 3.17 | **Don't use:** no current rating stated |
| USB cables, 20 to 25 cm | "25cm Short USB Type C Cable 3A Data Micro USB", 117 sold | 7.08 | Comes as USB-C or micro USB. Choose once the ESP32, camera and lidar plugs are known. The X3 comes with a cable, and so may the camera |
| 1N4007 diodes | "5pcs 1N4007 Diode", Penang, 833 sold | 1.00 | |
| Resistors | "10 pcs of Resistor 1% 0.25W", Penang, 182 sold | 1.00 per value | Title lists 4.7K and 47K. Buy 10K from "10pcs 1/4w Resistor", Penang, 2.50 |
| 4-pin JST-SM plugs | [AOKIN, 10 pairs, option "4pin"](https://www.lazada.com.my/products/pdp-i4047769269.html) (opened, 5★ from 105 reviews) | 9.51 | **Not the 60 cm extension asked for:** each half has 15 cm of loose wire, 30 cm when joined. 20 AWG, up to 60 °C. No ready-made JST-SM extension of 30 cm or more was found at a sensible price. **Accepted:** the robot's half needs about 13 cm. The stop box's half needs about 16 cm, so its wires get lengthened with [splices](#butt-splices) |
| Lever connectors | [WAGO 221-413 (3-way) and 221-415 (5-way), Selangor](https://www.lazada.com.my/products/pdp-i4675426891.html) (opened, 5★ from 32 reviews, 1.3K sold) | 2.50 and 3.99 each | Page says original, made in Germany, 32 A, 105 °C. WAGO gives 24 to 12 AWG. element14 has the [221-413](https://my.element14.com/search?st=221-413) from 3.08 each in tens |
| Mini breadboard | [SYB-170, TechMakers, Penang](https://www.lazada.com.my/products/pdp-i2517054286.html) (opened, 5★, 677 sold) | 1.20 | 47 × 35 mm. Height not read; another seller gives 8.5 mm |
| Jumper wires | [Male to female, 30 cm, Fabgear, Penang](https://www.lazada.com.my/products/pdp-i3553369807.html) and [male to male, 10 cm, SGRobot](https://www.lazada.com.my/products/pdp-i157400231.html) (both opened) | 3.29 and 4.00 | 40 wires each. Fabgear's male-to-male ones are out of stock. SGRobot's price was shown for 30 cm |
| Foam tape | [10 mm × 1 mm × 6 m, Kedah](https://www.lazada.com.my/products/pdp-i3377220346.html) (opened, 667 sold) | 3.80 | Clear acrylic foam |
| Motor fuses (PTC), 0.75 A hold, 1.5 A trip | "PTC RXEF/XF005...XF075 60V 72V", Shopee, Perak, 5.0★, 99 sold | from 1.50 | Choose 075. **Wait for the real motor's stall current** |
| Second blade fuse holder, 7.5 A fuse | Use one from the DaierTek pack | | A 7.5 A fuse is not in that pack. See [below](#fuses-screws-and-consumables) |
| Fork terminals for the converter | "1PC SV1.25-3 / SV1.25-4 Fork Terminal (RED)", Perak, 1.1K sold | 0.19 each | Red, for 22 to 16 AWG. Measure the converter's screw first: -3 fits M3, -4 fits M4 |
| Spade terminals, 6.3 mm | "AOKIN 100pcs 50pairs 6.3mm 16 14AWG", 250 sold | 10.50 | **Not chosen:** page not opened. The three chosen types are [below](#spade-terminals) |

**Power lead warning:** fed from a plain 5 V supply, a Raspberry Pi 5 limits its USB ports to 600 mA in total. Setting `usb_max_current_enable=1`, or `PSU_MAX_CURRENT=5000`, raises that to 1.6 A ([Raspberry Pi white paper](https://pip-assets.raspberrypi.com/categories/685-app-notes-guides-whitepapers/documents/RP-009856-WP-1-USB%20Power%20delivery%20on%20Raspberry%20Pi%205.pdf), read through a search summary). The X3 alone can draw 500 mA and asks for a supply good for 1 A, so the setting is needed.

**Size of the WAGO 221-413:** 18.8 mm wide, 8.4 mm high and 18.6 mm deep, from WAGO's data sheet through a search summary. Older sheets say 18.7 × 8.3 × 18.6. The size of the 221-415 wasn't found.

## Fuses, screws and consumables

Searched on 2027-01-02, on Lazada and element14 Malaysia. Prices are from that day. Most of them are in part 5 of the [shopping list](../README.md).

| Part | Candidate | Price | Page | Notes |
|---|---|---|---|---|
| Blade fuses | Littelfuse ATOF, packs of 5: [3 A](https://my.element14.com/littelfuse/0287003-pxcn/fuse-atof-blade-3a/dp/2137125), [7.5 A](https://my.element14.com/littelfuse/028707-5pxcn/fuse-atof-blade-7-5a/dp/2137135), [10 A](https://my.element14.com/littelfuse/0287010-pxcn/fuse-atof-blade-10a/dp/2137128) | 8.65 + 8.65 + 8.60 | Opened, all in stock | 32 V, standard blade size, 19.1 × 5 × 19 mm. The pages give UL 248 for the 3 A and a UL file for the other two. Could go in one order with the Mascot charger |
| PETG filament | [ZCL, 1 kg, made in Malaysia, Johor](https://www.lazada.com.my/products/pdp-i14975217365.html) | 35.00 each, 70.00 for two | Opened, 5★ from 7 reviews, 27 sold | 1.25 kg is needed, so two spools. 1.75 mm. Black, white, clear, red, green or purple |
| 22 AWG wire | [Silicone, by the metre, Penang](https://www.lazada.com.my/products/pdp-i4314991395.html) | 2.00 per metre | Opened, no reviews, seller 98% | 2 m each of two colours, 8.00. Black, red, blue, yellow. Stock is low. Alternative: [10 m each of five colours](https://www.lazada.com.my/products/pdp-i440151067.html), option "AWG22", 34.90, 5★ from 23 reviews |
| Jumper wires, long | [Male to male, 40 wires, SGRobot](https://www.lazada.com.my/products/pdp-i157400231.html), option "30CM" | 4.00 | Opened, 5★ from 267 reviews | Ten are needed, 20 to 30 cm. They replace the [female to female ones](https://www.lazada.com.my/products/pdp-i157387783.html), because the ESP32 now has screw terminals |
| Spade terminals, fully insulated | Three types, see [below](#spade-terminals) | 38.00 for ten of each | Opened, all in stock | |
| Lidar screws | [Flat head, 304 steel, option "100pcs M2.5x10mm"](https://www.lazada.com.my/products/pdp-i4376126205.html) | 9.25 | Opened, 5★ from 25 reviews | GB 819, cross recess. Four are needed, but 100 is the pack |
| M2.5 and M2 screws, 12 mm | [Viral DIY, KL](https://www.lazada.com.my/products/pdp-i3442369679.html), pan head, 304 steel | 0.18 each for M2.5, 0.34 for M2 | Opened, 4.9★ from 71 reviews | Four of each are needed, so buy 10. No nuts included. M2 is for the camera: check its holes first |
| Nuts for them | [Viral DIY, KL](https://www.lazada.com.my/products/pdp-i3384901400.html), 304 steel | 0.14 each for M2.5, 0.13 for M2 | Opened, 5★ from 495 reviews | Same shop, seller 100% |
| Self-tapping screws | [100 pieces, black steel, option "M2.5x6mm"](https://www.lazada.com.my/products/pdp-i4604709605.html) | 7.61 | Opened, 5★ from 3 reviews | Eight are needed. Pan head, ships from China |
| Cable ties | [Multicomp Pro MP016727, 100 pieces](https://my.element14.com/multicomp-pro/mp016727/cbl-tie-non-releasable-nyl-66/dp/4861201) | 4.16 | Opened, 228 in stock, in 3 to 4 business days | 200 × 2.5 mm, black nylon 6.6, for bundles up to 53 mm thick (about 166 mm around). **States -40 to 85 °C.** Holds 18 lb, about 8 kg |
| Foam sheet | ["masterborong EVA Foam", 3 mm, Selangor](https://www.lazada.com.my/products/pdp-i2757253245.html) | from 3.80 | Results only, 151 sold | Check the size and the 3 mm option |
| Heat-shrink tube | ["530PCS Heat Shrink", Selangor](https://www.lazada.com.my/products/pdp-i2443182741.html) | from 4.90 | Results only, 3.8K sold | Check which option has 530 pieces |
| Threadlocker, medium | ["Locttlf" 243, 10 ml, Johor](https://www.lazada.com.my/products/pdp-i4738461608.html) | from 6.90 | Results only, 27 sold | Choose 243, which is the medium one. **Not the Loctite brand.** [Loctite 243 from Perak](https://www.lazada.com.my/products/pdp-i3388131062.html) is 60.00 |

**Fuses to avoid**, because a fuse is a safety part:

- ["Littel Fuse", Selangor](https://www.lazada.com.my/products/pdp-i4214284184.html), 1.70 each. One buyer says the fuse came with no labelling, so its rating was uncertain. It isn't clear that it's the Littelfuse brand.
- [Assorted set of 50, Selangor](https://www.lazada.com.my/products/pdp-i4009722334.html), 8.99. No brand or safety standard is stated, and the material is given as aluminium.

## Spade terminals

Checked on 2027-01-02. All are female, fully insulated in nylon, and sold loose, for a hand crimp tool.

| Goes on | Needed | Terminal | Blade | Wire | Price for ten | Stock |
|---|---|---|---|---|---|---|
| Relay blades 30 and 87 | 2 | [Molex 19003-0040, blue](https://my.element14.com/molex/19003-0040/female-disconnect-6-35x0-81mm/dp/3222352) | 6.35 × 0.81 mm | 14 to 16 AWG | 13.00 | 7,142, in 3 to 4 business days |
| Power switch | 2 | [TE 3-520125-2, blue](https://my.element14.com/te-connectivity-amp/3-520125-2/crimp-terminal-female-4-8x0-8mm/dp/488290) | **4.75 × 0.81 mm** | 14 to 16 AWG | 15.00 | 37,737, of which 389 in 1 to 2 business days |
| Relay blades 85 and 86 | 2 | [Molex 19005-0001, red](https://my.element14.com/molex/19005-0001/female-disconnect-6-35mm-22-18awg/dp/1417281) | 6.35 × 0.81 mm | 18 to 22 AWG | 10.00 | 4,659, in 4 to 5 business days |

- **The two blue types look alike. Don't mix them up:** a 6.3 mm terminal would sit loose on the switch's 4.8 mm blades, and a loose contact gets hot.
- **Sizes:** the Molex blue one takes wire up to 3.68 mm thick, and the TE one up to 4.06 mm (Heilind), so the 3.0 mm wire fits both. The TE one is 21.75 mm long.
- **Switch blade thickness** isn't stated. Blades like these are usually 0.8 mm. Measure it: if it's 0.5 mm, use [Molex 19003-0050](https://my.element14.com/molex/19003-0050/female-disconnect-4-75mm-16-14awg/dp/1689763), 15.70 for ten.

**10 A with 16 AWG wire is within TE's figures.** TE's [specification for this exact family](https://www.te.com/commerce/DocumentDelivery/DDEController?Action=srchrtrv&DocNm=108-2043&DocType=Specification+Or+Standard&DocLang=English) (108-2043 Rev F3, June 2024, page 3) covers the 4.8 and 6.3 mm sizes together:

| Wire | Test current, at most 20 °C warmer | 500 on-off cycles, at most 65 °C warmer |
|---|---|---|
| 18 AWG | 7 A | 14 A |
| **16 AWG** | **10 A** | **20 A** |
| 14 AWG | 15 A | 30 A |

- These are test currents, not a rating printed for the part: TE's page for 3-520125-2 gives only 600 V. The family is rated up to 105 °C.
- There is no margin at 10 A continuous by the first test. 14 AWG wire fits the same terminals and gives 15 A, if more is ever needed.
- TE's figures assume a good crimp. Molex's own figures weren't found.

**Not chosen:**

- [Molex 19003-0041](https://my.element14.com/molex/19003-0041/female-disconnect-6-35x0-81mm/dp/1511888), 19.20 for ten: the same as the -0040, but joined in a strip for a crimping machine.
- [Panduit DNF14-250FIB-3K](https://my.element14.com/panduit/dnf14-250fib-3k/female-disconnect-nylon-fully/dp/3222916), 24.40 for ten: only 10 in stock. Sleeve 8.9 × 5.6 × 21.3 mm.
- [Jiyan "50pcs FDD1.25-250"](https://www.lazada.com.my/products/pdp-i4843899755.html), 6.37: the blade end stays bare.
- [Pack of 100, KL](https://www.lazada.com.my/products/pdp-i127510546.html), 30.00: fully insulated, but no maker named.

## Butt splices

Checked on 2027-01-02, on element14. They lengthen the stop box's 20 AWG wires. Three are needed, and the rest of the ten are for practice. Both pages were opened.

| Splice | Wire | Price for ten | Stock | Notes |
|---|---|---|---|---|
| **[Molex 19202-0013, red](https://my.element14.com/molex/192020013/crimp-terminal-nylon-22awg-18awg/dp/1511989)** | 22 to 18 AWG | 8.35 | 11,600, in 3 to 4 business days | Nylon. Sold in tens. Up to 600 V and 105 °C, for wire up to 3.56 mm thick, from a search summary |
| [TE 34067, red](https://my.element14.com/amp-te-connectivity/34067/terminal-butt-splice-22-16awg/dp/2762869) | 22 to 16 AWG | 18.40 | 7,052, in 4 to 5 business days | **Not chosen:** no 16 AWG wire gets joined this way |

- Crimp them in the red jaws of the [crimp tool](#crimp-tool), then pull on each wire. The tool isn't Molex's own.
- **Length:** not confirmed. One shop gives 26.3 mm, which fits inside the stop box.

## Crimp tool

Checked on 2027-01-02. It needs a ratchet and the red, blue and yellow oval jaws made for insulated terminals. Tools for bare or Dupont terminals (SN-58B, SN-28B) don't fit.

| Tool | Price | Page | States | Notes |
|---|---|---|---|---|
| **[YEFYM HX-30J](https://www.lazada.com.my/products/pdp-i4746257350.html)** | 40.03 + 4.90 shipping | Opened, 5★ from 2 reviews, seller 97% | 0.5 to 6 mm², 20 to 10 AWG | Jaws marked red, blue and yellow. The title lists FDD, the female spade type. Made in China, no warranty |
| [Multicomp Pro HT-236H](https://my.element14.com/multicomp-pro/ht-236h/crimp-tool-insulated-terminals/dp/3126353) | 153.33 | Opened, 199 in stock | **22 to 10 AWG** | Better on paper: the only one that states 22 AWG. 3-year warranty, made in Taiwan. Same shop as the terminals |
| [R'Deer RTN-03C, KL](https://www.lazada.com.my/products/pdp-i3216297523.html) | 59.99 + 4.90 shipping | Opened, 4★ from 1 review, seller 99%, almost sold out | 0.5 to 6 mm² | Arrives soonest, 4 to 8 January |

- **22 AWG wire:** the relay's thin wires are below the HX-30J's stated 20 AWG. The red terminals themselves accept 22 AWG, and this joint carries little current, so test it.
- **None is TE's or Molex's own tool**, so crimp one or two spares first and pull hard on them. For TE's similar terminals the wire must hold 133 N (about 13.5 kg) at 16 AWG, and 36 N (about 3.7 kg) at 22 AWG (108-106496, page 3).

## ESP32 board with screw terminals

The owner chose it on 2027-01-02, through the WSL session. Checked on the same day.

**[Grant Electronic, Penang, option "Terminal Adapter"](https://shopee.com.my/product/35009139/24271431525)**, 10.00 on Shopee. Opened, 4.9★ from 181 ratings, 33 in stock. It's for 30-pin boards and has 30 screw terminals.

| | |
|---|---|
| Outside size | 66 × 63 mm |
| Space between the two inner socket rows | 26 mm, printed on the board. Each side has two rows of sockets |
| Height of the screw terminals | 10.5 mm |
| Height with the ESP32 fitted | **Not stated.** About 19 mm from under the board's solder points to the top of the ESP32, **estimated** from a side view in [Metatronik's video](https://shopee.com.my/product/285516087/24542482017), scaled by the 10.5 mm terminals. That may be the 38-pin version. Allow 22 mm |

- The 66 × 63 and 10.5 mm come from [another shop's drawing](https://www.lazada.com.my/products/pdp-i3881668941.html) of a board that looks the same. That shop is out of stock, and so is [Metatronik](https://shopee.com.my/product/285516087/24542482017) in KL.
- **Does the chosen ESP32 fit?** Very likely, but not confirmed. MakerHub's page says its CH340 version has 30 pins and fits "the 30-pin expansion board", but gives no row spacing. Scaled from Grant's front-on photo of a 30-pin ESP32, the rows are about 25.4 mm apart, **estimated**. The sockets are 26 mm apart. Push it in gently, and don't force it.
- **Grant's own 30-pin ESP32 isn't chosen:** its photo shows the CP2102 chip.

## Not needed

- **Old choices:** the [120-piece screw set](https://www.lazada.com.my/products/pdp-i4705446212.html) has M2.5 screws of only 8 mm, and the [100 mm cable ties](https://my.element14.com/multicomp-pro/spc35225/cable-tie-100mm-pa66-pk100-black/dp/1416050) hold only 22 mm. The audit found both too short.
- **USB hub:** the Raspberry Pi 5 has four USB-A ports. Seen earlier: [4-port board, 57 × 30 mm](https://www.lazada.com.my/products/i15025307103.html), 24.70.
- **Memory card:** the owner has a 32 GB one. Recording sensor data needs 64 GB or more.
