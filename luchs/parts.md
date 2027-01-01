# Parts for luchs

Prices are in USD from the Maker's Pet site, looked up on 2027-01-01. Shipping and tax to Malaysia are not included or checked. Nothing has been bought yet.

## Buy

| Part | Qty | Price each | Notes | Bought |
|---|---|---|---|---|
| [LDROBOT LD14P lidar](https://makerspet.com/product/ldrobot-ld14p-lidar/) | 1 | $59 | 0.1 to 8 m range, 5 V. AliExpress listings were about $38 to $59 | [ ] |
| [N20 motor with encoder, 12 V, 200 rpm](https://makerspet.com/product/n20-encoder-motor-12v-200rpm/) | 2 | $10 | Must be the version **with encoder**. [Waveshare's](https://www.waveshare.com/dcgm-n20-12v-en-200rpm.htm) is $6.99, but its encoder count may differ (1050 against 1035 in the kit's firmware) | [ ] |
| [BDC-30P motor driver board](https://makerspet.com/product/driver-board-for-esp32-doit-devkit-v1-brushed-dc-motors-and-lidar/) | 1 | $35 | The printed body is made for this board | [ ] |
| [ESP32 board, 30-pin](https://makerspet.com/product/esp32e-30-pin-development-board/) | 1 | not found | DOIT DevKit v1 layout, **30 pins** | [ ] |
| [Battery holder, 6 × AA](https://makerspet.com/product/3x2-aa-battery-holder/) | 1 | $3.50 | | [ ] |
| AA alkaline batteries | 6 | local shop | | [ ] |
| [Motor cable](https://makerspet.com/product/board-cable-for-n20-encoder-motors/) | 2 | $1.49 | Board to motor | [ ] |
| [Lidar cable](https://makerspet.com/product/board-cable-for-ldrobot-ld14p-lidar/) | 1 | $1.49 | Board to lidar | [ ] |
| Rubber O-ring, 40 mm outside diameter, 3.1 mm thick | 2 | local shop | Tyres for the printed wheels | [ ] |
| M3 × 6 mm countersunk screws | 14 | local shop | | [ ] |
| M3 × 6 mm button-head hex screws | 13 | local shop | | [ ] |
| Metal shaft for the caster roller | 1 | local shop | Size not listed; measure it in the 3D model | [ ] |

The parts with a price add up to about **$122**.

### Or buy the kit

The [120 mm Build Pack](https://makerspet.com/product/arduino-ros2-self-driving-robot-120mm-build-pack/) is **$77 to $150**, depending on the options: with or without lidar, with or without printed parts, and which battery holder. The price per option only shows once the options are selected on the page, so it is not noted here.

With lidar and **no** printed parts, it covers the electronics above and still leaves the printing to do. Select those options on the page, then compare with the $122.

## Print

Material: PETG is recommended, PLA is fine indoors. The base is about 124 mm across.

| Part | Qty | File | Printed |
|---|---|---|---|
| Base | 1 | [body v1.0.1](https://github.com/makerspet/store/tree/main/MINI-BDC30P-BODY/v1.0.1) | [ ] |
| Lidar skirt | 1 | [body v1.0.0](https://github.com/makerspet/store/tree/main/MINI-BDC30P-BODY/v1.0.0) | [ ] |
| Lidar posts | 4 | body v1.0.0 | [ ] |
| Board posts | 4 | body v1.0.0 | [ ] |
| Caster roller | 1 | body v1.0.0 | [ ] |
| Caster mounts | 1 pair | body v1.0.0 | [ ] |
| Wheels, 43 mm | 2 | [wheels v1.0.0](https://github.com/makerspet/store/tree/main/WHEEL-43MM/v1.0.0) | [ ] |
| Motor clamps | 1 pair | [clamps v1.0.0](https://github.com/makerspet/store/tree/main/N20-CLAMPS/v1.0.0) | [ ] |
| Camera mast | 1 | none, needs designing | [ ] |

- For the caster roller and wheels, set **Seam Position** to **Random** in the slicer, or they may knock as they roll.
- The print files have not been opened or test-printed yet. The links come from the seller's pages.

## Order

1. Print the base, a wheel and the motor clamps first. It's cheap, and it shows whether the printer is accurate enough.
2. Decide kit or separate parts, then order the electronics.
3. Leave the camera and any Raspberry Pi until it drives.

## Sources

- [Build guide](https://makerspet.com/blog/bld-120mm-pack/)
- [Kit page](https://makerspet.com/product/arduino-ros2-self-driving-robot-120mm-build-pack/)
- [Body page](https://makerspet.com/product/120mm-robot-body/)
- FYP hardware notes: `y4_ee/modules/EEEE4077_mechatronics_proj/chapters/notes/milestones/H_hardware.md`
