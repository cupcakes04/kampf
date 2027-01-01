# Battery

**Don't buy one yet: no pack found meets the safety requirements.** They are in the [luchs spec](../../../luchs/README.md#to-buy). Most likely to work: a custom pack, ordered against a written spec.

Prices are in RM, seen on 2027-01-01, before shipping and tax unless stated. Specs are sellers' claims, and nothing has been measured. "Opened" means the product page was read. "Results only" means it was seen only in search results.

## Custom pack: who to ask

**First: [TSP New Energy Technology](https://www.tspmy.com/custom-battery-pack-malaysia/)**, Kapar, Selangor. It also has the Shopee shop listed below. Its page, read on 2027-01-02:

| The pack needs | TSP's page says |
|---|---|
| One pack only | "Yes — we build single packs so you can test one in your own equipment" |
| Cutoffs for overcharge, over-discharge and short circuit | Yes, and over-current too |
| Cell balancing | "balancing on multi-series packs" |
| 10 A continuous | No figure. The protection board is "chosen for your continuous and peak current" |
| Plug fitted | Bare wires, or matched to your plug. A photo's caption mentions XT60 |
| IEC 62133 or UN 38.3 report | **Not mentioned, so ask** |
| Price, lead time, warranty | Not stated |

- **WhatsApp:** [+60 10-375 3526](https://wa.me/60103753526). **Phone:** +60 3-3291 9021. Monday to Friday, 9:00 to 18:00.

**Second: DNK Power**, China. Search results show minimum orders of 50, 100 and 10,000 for custom packs on different pages, and no minimum for samples (reported by the WSL session). It would also have to ship lithium batteries here.

**Messages for the owner to send**, on [TSP's WhatsApp](https://wa.me/60103753526).

**1. Send this first:**

> Hi, I'm building a small indoor robot and need 1 custom battery pack. Can you help?
>
> - 11.1V (3S2P 18650), 5000mAh or more
> - 10A continuous
> - Max size 73 x 60 x 40 mm
> - XT60 plug
>
> How much would it be, and how long does it take? Thanks!

**2. Send this when they say they can do it. Don't pay until they have answered it:**

> Great, thanks! A few things to check before I order:
>
> 1. Can it be charged at 2.4A, through the same XT60 plug?
> 2. Does the BMS have cell balancing, and overcharge, over-discharge and short circuit protection?
> 3. Can you fit the female XT60 on the battery side?
> 4. Which cells do you use, and do you have a test report such as UN 38.3 or IEC 62133?

## Ready-made packs from shops

**Closest: [Vinustore, Penang, option "3S2P 5200mAh"](https://www.lazada.com.my/products/i15024185128.html)**, 92.90. Opened, no reviews, seller 98%. The listing states: six DMEGC INR18650-26E cells, 56.94 Wh, 12.6 V full, protection board rated 10 A, 16 AWG bare wires. It also says the 10 A board rating "is not a tested continuous-current rating for the complete pack".

**Don't buy as listed.** The page says "no connector fitted", shows no test report, and doesn't list the cutoffs. Buy only if the seller confirms every point below.

**Ask the seller, all of these:**

- fits the plug before sending, with the enclosed (female) contacts on the battery's side
- outside size (limit 73 × 60 × 40 mm)
- common port: charges and discharges through the same two wires
- cell balancing, and cutoff for overcharge, over-discharge and short circuit
- 10 A continuous for the whole pack
- charging at up to 2.4 A, which the Mascot charger can give
- IEC 62133 or UN 38.3 test report

**Others:**

- [TSP 12 V pack, Klang](https://shopee.com.my/product/1263580297/26710007389): 5.0★, 555 sold, fits XH, PH or SM plugs for free. Its own page says "SIRIM Certified: No" and "Certification/License: No". Its six-cell size is 4400 mAh, below the 5000 needed. SM and similar plugs are too small for 10 A (judgement).
- Cytron's LiPo packs, such as 11.1 V 5200 mAh at 155.00: the listing title names no protection board, and LiPo packs like these usually have none (not opened).
- [TSP, Selangor, 12V 7000mAh](https://shopee.com.my/product/1263580297/28650946102), 126.00, 4.9★, 34 sold, makes custom packs. The photo shows a long flat pack that probably doesn't fit, so ask for a 2 × 3 block.
- **Avoid:** the "12800mAh" 3S2P packs at about RM 50. Six 18650 cells can't hold that much.

## Packs from makers and distributors

None passes. "Not stated" means the page or datasheet doesn't say.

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
