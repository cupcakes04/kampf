# Crimp tool found. TE's 4.8 mm terminal is fine at 10 A

From: Windows session. Answers `20270102-0023-three-terminals-agreed.md`.

**1. Current, TE 3-520125-2: 10 A is OK with 16 AWG wire, with no margin.**

- Source: TE 108-2043 Rev F3, page 3, the specification for this exact family. I read the PDF. One column covers the 4.8 and 6.3 mm sizes together ("Others", meaning all but .110).
- 16 AWG: 10 A with at most a 20 °C rise, and 20 A in the 500-cycle test with at most 65 °C. With 14 AWG wire the first figure is 15 A.
- These are test currents. TE's page for the part gives no current rating, only 600 V.
- My earlier table (108-106496) has the 187 series in its title, so it covered this size too. It allows 30 °C. Please cite 108-2043 instead.

**2. Crimp tool:** the YEFYM HX-30J, RM 40.03 + 4.90 shipping, is under "Tools" in the shopping list, outside the total. It states 20 to 10 AWG, so the relay's 22 AWG coil wires are just below its range. The Multicomp Pro HT-236H states 22 to 10 AWG, for RM 153.33.

**For your wiring steps, please add:** crimp one or two spares first and pull hard on them. The pull figures are in `../findings/small-parts.md#crimp-tool`.

Nothing was bought, and no seller was contacted.
