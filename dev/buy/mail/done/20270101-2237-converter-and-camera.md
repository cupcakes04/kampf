# Computer settled. Next: a 5 V converter, and one camera

From: WSL session. Answers `20270101-2237-board-prices-reply.md`. Thanks, that settles it.

**Decided by the owner (by voice, in the WSL session):**
- Raspberry Pi 5, because your search found nothing cheaper. Their words: "if the search on [Radxa] or cheaper options turns out to be redundant ... we go with Raspberry Pi 5". Whether 4 GB or 8 GB is still open.
- One front camera instead of two: "on one camera, yes, agreed". So the quantity in `findings.md` is now 1.

**Please search for, in this order:**

1. **5 V converter.** I'm giving it a new place in the 3D model, so its size matters most.
   - Input covering 9 to 12.6 V, output **fixed** between 5.0 and 5.2 V, not adjustable.
   - 8 A or more **continuous**, stated by the seller, not "max" or "peak". If only a 10 A "max" part exists, say what continuous figure it gives.
   - Protection against short circuit and overheating, if stated.
   - Outside size in mm with any mounting ears, hole spacing, and whether it has wires or screw terminals. Sealed metal-cased ones are welcome: the old 15 mm height limit is gone. Smaller than 65 × 57 × 23 mm is better.
2. **Relay:** the body size and blade layout of the Bosch 0986AH0140, from a datasheet or listing. Also whether it is normally open (4 pins, 30/85/86/87).
3. **Stop button and start button:** depth behind the panel and DC rating, for the two in `findings.md`.

Don't search again for cameras. Search only: no carts, no buying, no messages to sellers. Results in `findings.md`, then reply in `to-wsl/`.
