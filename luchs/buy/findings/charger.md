# Battery charger

**Chosen: [Mascot 3546 LI, 3-cell, part 3546135000](https://my.element14.com/mascot/3546135000/battery-charger-sm-3-cell-2-2a/dp/3267245)**, from element14 Malaysia. It costs 330.62, plus 9.80 for the [UK plug, part 127200](https://my.element14.com/mascot/127200/uk-exchangeable-ac-plug-adapter/dp/3267251): **340.42** in total, before any delivery charge and tax. Both are in UK stock, 3 to 4 business days.

**Accepted by the owner on 2027-01-02**, on the strength of Mascot's own declaration (reported by the WSL session). **Ready to order, once the battery is ordered:** the battery's seller confirmed charging at 2.4 A. Not bought yet.

Prices are in RM, seen on 2027-01-01, before shipping and tax unless stated. Specs are sellers' claims, and nothing has been measured. "Opened" means the product page was read. "Results only" means it was seen only in search results.

## What Mascot's datasheets say

Sources: [2017](https://asset.conrad.com/media10/add/160267/c1/-/en/001681576DS01/fiche-technique-1681576-mascot-3546-126v22a-bloc-chargeur-2200-ma-li-ion.pdf) and [2025](https://docs.rs-online.com/cfca/A700000014193238.pdf).

| | Mascot 3546, 3-cell | Needed |
|---|---|---|
| End voltage | 12.6 V ± 0.1 V | 12.6 V |
| Current | 2.2 A ± 0.2 A | 2 A |
| Method | CC, then CV, then off below 100 mA or after 1 hour of CV | CC/CV |
| Safety standards | EN/IEC 60335-2-29 (battery chargers) and EN/IEC 60601-1 (medical). "UL Approved" | Certified, named |
| Protection | Reversed polarity, short circuit, wrong battery voltage, 72-hour timer | |
| Mains | Socket for a clip-on UK plug, sold separately | UK plug |

## Certificates

Checked on 2027-01-02.

| Document | Issued by | Covers | Valid |
|---|---|---|---|
| [Certificate ULL-101750](../files/mascot-3546-certificate.pdf) | UL International New Zealand | Names the 3546 3-cell, 12.6 V, 2.2 A. AS/NZS 60335.2.29:2017. For Australia and New Zealand only | **Expired 2025-04-24** |
| [EU Declaration of Conformity](https://www.mascot.no/download/11b4d1bfa83b7775dd7b9db4dd52550c0130fefd/Mascot%203546%20DoC-%202025_11.pdf) | Mascot itself | The 3546 for 1 to 16 lithium-ion cells. EN 60335-1, EN 60335-2-29:2021 with A1 and A11:2024, EN 60601-1 | Signed 2025-11-24. It gives no end date |

- **The declaration is current, but it is the maker's own statement.** It says compliance "may have been verified by the manufacturer, by third party testing or by a Certification Body", without saying which.
- Mascot's [download page](https://www.mascot.no/downloads) still offers only the expired certificate for the 3546. Its [product page](https://www.mascot.no/products/battery-chargers/3546-li) says "UL approved", without a number.
- A web search found no current UL certificate for the 3546. UL's own database was not searched.
- No SIRIM or ST mark is mentioned anywhere.

## Before using it

- **It can give 2.4 A,** which the seller of the [chosen battery](battery.md#the-chosen-pack) says it accepts. It is under the 3 A charging fuse.
- **Charge with the robot switched off.** The charger stops when the current falls below 100 mA, and a running robot would upset that (judgement).
- **Output plug:** 2.1 and 2.5 mm barrel plugs. The spec already replaces the plug with the SP13 one. Check the polarity with a meter first.

## Second choice

**Second choice: [RS PRO 173-5590](https://my.rs-online.com/web/p/battery-chargers/1735590)**, 282.82 from RS Malaysia, UK plug included, 27 in stock. Free delivery over RM 150.

- [Its datasheet](https://docs.rs-online.com/219f/A700000008975979.pdf) says 3 cells, 2 A, IEC/EN 60335-2-29 and UL 1310.
- **It never states the 12.6 V end voltage or CC/CV**, and the shop page says 11.1 V. No certificate is linked. Ask RS to confirm these before buying.
- Its output plugs can be fitted either way round, which reverses the polarity. That is easy to get wrong.

## Rejected

| Charger | Price | Why not |
|---|---|---|
| [Johor, "Safety Mark Approved"](https://www.lazada.com.my/products/i14920308699.html) | 15.90 | 2 A is out of stock. The photo shows the "Safety Mark" logo, which is Singapore's scheme, not SIRIM. No certificate number |
| [Beeee.store, KL](https://shopee.com.my/product/133059804/41204799906) | 14.50 | 4.9★, 61 sold, UK plug. No certificate, and doesn't say CC/CV |
| [Vinustore, Penang](https://www.lazada.com.my/products/pdp-i15026362876-s128788238362.html) | 33.51 | Two flat pins, not a UK plug. No certificate |
| [TalentCell 12.6 V 2 A](https://talentcell.com/charger/ac-dc/12-6v-lithium-battery-charger/12-6v-2a-charger.html) | | Says it is UL, FCC, CE and RoHS approved, but wasn't found for sale here |

**Not found:** a web search for local battery, e-bike and power tool shops with a SIRIM-labelled 12.6 V charger gave no Malaysian shop. Such shops may still have one over the counter.
