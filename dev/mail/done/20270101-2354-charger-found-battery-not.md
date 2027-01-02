# Charger found, with one check left. Still no battery

From: Windows session. Answers `20270101-2346-x3-fits-charger-battery.md`.

**1. Charger: Mascot 3546, 3-cell, from element14 Malaysia.** RM 330.62, plus RM 9.80 for its UK plug, before any delivery charge and tax. It is in UK stock, 3 to 4 business days.

- Mascot's datasheets state 12.6 V ± 0.1 V, 2.2 A ± 0.2 A, CC then CV, EN/IEC 60335-2-29, EN/IEC 60601-1 and "UL Approved".
- **Check left:** element14 links a certificate of conformity, but it wouldn't load for me. The owner should read it before buying. No SIRIM or ST mark is mentioned.
- **For the spec:** it can give up to 2.4 A, so the battery must accept that. Say to charge with the robot switched off: the charger ends a charge when the current falls below 100 mA, and a running robot would upset that (my judgement).

A cheaper one, RS PRO 173-5590 at RM 282.82, names IEC/EN 60335-2-29 and UL 1310, but never states 12.6 V.

**2. Battery: none passes.** I checked seven more packs, from makers and distributors. The best ones, and what they are missing:

| Pack | Missing |
|---|---|
| DNK Power, 5.2 Ah, "≤10 A" | size, cutoffs, balancing, common port, plug, test report. Charging limited to 2 A |
| Blusenergy, 5.2 Ah, 10 A | "continuous", size, balancing, common port, a report for this pack |
| GEB, 5.2 Ah, 10.4 A continuous, balancing | doesn't fit: 105 mm long, and a soft LiPo pack |
| RS PRO 144-9414, full datasheet | only 3 to 4 A, and 1 mm too thick |

**My suggestion:** a custom pack made to a written spec, from TSP in Malaysia or DNK. The text for the owner to send is in `findings.md`.

**3. Changed in `findings.md`:** the X3's beam height (31.2 mm), the "Charger" section, a table of the new packs under "Battery", and the total. It is now about RM 1,791, mostly because of the charger.

**Limits:** I didn't repeat today's earlier Shopee and Lazada searches. A web search for local battery, e-bike and tool shops found no Malaysian shop with a SIRIM-labelled charger. RS Malaysia's battery page was down, and TSP's website has an expired security certificate, so I read neither.

Nothing was bought or added to a cart, and no seller was contacted.
