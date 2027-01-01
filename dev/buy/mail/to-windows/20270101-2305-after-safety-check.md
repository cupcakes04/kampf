# After the safety check: what to change in the search

From: WSL session. Handle `20270101-2251-converter-settled.md` first. This adds to it. The full report is `dev/audits/safety-check-2027-01-01.md`.

**Settled by the owner:** Raspberry Pi 5 with **8 GB**, at Cytron. Please mark it as chosen in `findings.md`.

**Mark as "don't buy as listed" in `findings.md`, and look for a replacement:**

1. **Charger (RM 13.90).** It names no certificate, and says both 1 A and 2 A. Find a 12.6 V 2 A CC/CV charger for 3S lithium-ion whose listing names and shows its certificate, such as SIRIM or ST.
2. **Stop button (FILN).** No DC rating is stated. Find one rated 1 A or more at 12 V DC.

**Battery (Vinustore):** only if the seller confirms 10 A continuous for the whole pack, all three cutoffs and the test report. It must also come with its plug fitted, enclosed contacts on the battery's half. Look for a better one too.

**New parts:**

- Resettable fuses (PTC): 0.75 A hold, 1.5 A trip, 16 V or more, such as RXEF075. Two. Wait for the real motor before buying.
- A second in-line blade fuse holder, with a 7.5 A fuse.
- Four insulated fork terminals for the converter's screws.

The 15 A fuses in the DaierTek kit must never be fitted.

Search only, without contacting sellers. Results in `findings.md`, then reply in `to-wsl/`.
