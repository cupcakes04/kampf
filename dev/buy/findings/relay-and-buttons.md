# Relay, buttons, switch and charging connector

| Part | Leading candidate | Price | Page | Still to check |
|---|---|---|---|---|
| Relay | [Bosch 12V 30A, 0986AH0140](https://shopee.com.my/product/91836532/20513014003) | 7.35 | Opened, 4.9★, 859 sold | Nothing. Cut its tab off |
| Stop button | [TechMakers, Penang, option "LA16-11ZS-16mm"](https://www.lazada.com.my/products/pdp-i3048758180-s15153431058.html) | 9.50 + 4.90 shipping | Opened, 4.6★, 46 sold, seller 98% | Maker and DC rating |
| Start button | [12 mm flat head, KL](https://www.lazada.com.my/products/i14980124888.html), option "Flat head 12-24V" | 5.80 | Opened, seller 92% | DC rating at 12 V, and which terminal is which |
| Power switch | [LAFVIN round rocker, 20 mm hole](https://shopee.com.my/product/365942974/26957985280) | 2.48 | Opened, 4.9★, 6k+ sold | Nothing. Rated 20 A at 12 V DC. Its blades are the 4.8 mm size ("#187"), not 6.3 mm |
| Charging connector | [SP13 2-pin, option "Nut Type"](https://www.lazada.com.my/products/i4670549410.html) | 23.00 | Opened, no reviews, seller 81% | Photo of the panel half: it must have the female contacts. Also cap, current rating and depth |

Prices are in RM, seen on 2027-01-01, before shipping and tax unless stated. Specs are sellers' claims, and nothing has been measured. "Opened" means the product page was read. "Results only" means it was seen only in search results.

## Relay

No relay with a built-in diode was found, so a separate 1N4007 goes across the coil, striped end to the positive side. The owner agreed to the Bosch one.

**Bosch 0 986 AH0 140**, from page 72 of [Bosch's 2026 relay catalogue](https://www.bosch-ibusiness.com/media/downloads/kataloge/relay/2026_bosch_relay_catalog-2.pdf) (sizes in mm):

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

## Stop button

**LA16-11ZS:** 16 mm hole, latching, twist to release, 1NO + 1NC. [VIOX](https://viox.com/product/la16-16mm-miniature-push-button-switches-buzzers/), a maker of this type, rates it 1 A at 24 V DC, with a head of about 23.6 mm and 22 mm of depth behind the panel. If this one is the same, it meets the spec. Two cautions:

- These figures are VIOX's, and the Lazada listing doesn't name its maker. Its title says "10A, 660V", which belongs to the larger 22 mm models.
- Check with a meter that the normally closed contact opens when pressed, before fitting it.

**Contacts: solder tabs.** The photo shows three flat tabs with holes at the back, and no screws. Their width isn't stated. No 16 mm stop button with screws was found on Lazada. The 22 mm types on the same page (LAY37, LA38-11ZS) have screws, but need a 22 mm hole, have a 39 mm head and are 72 mm long.

## Start button

| | 12 mm flat head |
|---|---|
| Head width | 13.8 mm |
| Depth | 19 mm from under the head to the pins, thread 11.2 mm |
| Contacts | Text says 1NO 1NC, momentary. The drawing shows 4 terminals, which doesn't match 1NO 1NC plus the light |
| Rating | "Max current 4A", no voltage given |

**Asked on 2027-01-02:** "How many amps can this button switch at 12V DC?" The shop's bot answered: "The maximum current for this switch is 4A." That repeats the page and names no voltage.

**Not chosen, with wires fitted:** the flat head stays, because a raised button is easier to press by accident. [NNAVE, Penang, option "12MM-With-Line"](https://www.lazada.com.my/products/pdp-i14967417809.html), 5.59 + 4.90 shipping. Opened, no reviews, seller 97%.

- 12 mm hole, M12 × 0.75 thread, momentary, two wires, 26.4 mm long in total. Button 9.1 mm wide, no light.
- The button stands proud of its ring in the photos, so it isn't a flat head.
- **No current rating:** the page gives only "3-220V". Ask for its rating at 12 V DC, which must be 1 A or more, and whether "With-Line" is the momentary type: the title says both latching and momentary.

The flat-head one above has solder pins, as far as its drawing shows.

## Power switch

From the seller's page and drawing: 20 mm hole, head 22.83 mm wide, body 19.58 mm wide, 26.97 mm tall in total, blades 8.52 mm long. Rated 10 A at 125 V AC, 6 A at 250 V AC and 20 A at 12 V DC. Ships from China.

- **Blades:** the page says "#187", which is 4.75 mm wide. So it needs [its own terminals](small-parts.md#spade-terminals).
- **Don't use the two wires that come with it:** their size isn't stated.

## Charging connector

**The SP13 on the list needs soldering:** its picture says "Welding Type". It stays: its four joints are in the plan, and the search for a screw version has stopped.

**A screw version exists, but none was found that can be ordered here.** Weipu, the maker of the original SP13, says the series comes with "Solder and Horizontal mount screw" contacts, at 3 to 13 A ([its SP13 page](https://www.weipuconnector.com/products/sp13/)). DigiKey US lists a 2-pin panel socket with female contacts and screw terminals, SP1312/S2-9C, 13 A. Read through a page summary. Still open:

- DigiKey's UK site says it's no longer available. Its Malaysian site showed a robot check, so price and stock here are unknown.
- The part number of the matching plug with male pins and screws wasn't found.
- Another Weipu page doesn't list SP13 among its screw types.

**Asked on 2027-01-02.** The shop's bot says the set has a male plug and a female socket, and that the current rating and depth aren't specified. It didn't say which half goes on the panel, sent no photo, and didn't answer about the cap. It offers to check if it's told the current needed.

No SP13 or GX12 with wires already fitted was found for a panel, with holes on the panel side.

## Rejected

- **Stop button:** [FILN 16 mm](https://www.lazada.com.my/products/i15045564236.html), 27.39. No DC rating stated. Head 25 mm wide, 46 mm long in total.
- **Power switch:** [Luminense KCD1, 19 × 13 mm type](https://shopee.com.my/product/63040732/19680496679). The title says 20 A at 12 V DC, but the description gives only AC ratings.
