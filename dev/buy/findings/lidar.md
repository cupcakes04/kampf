# Lidar

**Leading candidate: [YDLIDAR X3](https://shopee.com.my/product/957629053/25964631043)**, 289.93 with free shipping. Opened, 4.9★, 501 sold. It fits: 40.5 mm tall (limit 41), with its beam at 31.2 mm (25 needed).

**Asked on 2027-01-02:** "Is this the YDLIDAR X3 or the X3 Pro?" The shop's AI assistant answered that it's the X3, not the X3 Pro. No person has confirmed it.

The title says X3, but the listing's tables say X3 Pro. The printed plate is drawn for the X3.

Prices are in RM, seen on 2027-01-01, before shipping and tax unless stated. Specs are sellers' claims, and nothing has been measured. "Opened" means the product page was read. "Results only" means it was seen only in search results.

## Comparison

All sizes in mm. "Beam" is the height of the laser above the lowest point of the lidar.

| Lidar | Price | Height | Beam | What you get | Notes |
|---|---|---|---|---|---|
| [YDLIDAR X3](https://shopee.com.my/product/957629053/25964631043) | 289.93 | **40.5** | **31.2**, from the 3D model | Lidar, USB adapter in a case, USB cable | 94.08 × 66 wide. 4.9★, 501 sold. The title says X3, but its tables say **X3 Pro** |
| [LD14P, established shop](https://shopee.com.my/product/1311794363/55611183926) | 512.82 | 38.8 | 31.2 | Lidar, USB adapter, cables | 96.3 × 59.8 wide. 1 sold |
| [LD14P, new shop, Selangor](https://shopee.com.my/product/1918853588/56021879485) | 165.85 after voucher | 38.8 | 31.2 | **Lidar only.** Needs a 3.3 V USB-serial adapter and a 4-pin 1.25 mm cable | **Skip, too risky:** shop 5 months old, 1 rating, none sold |
| STL-19P (D500), same new shop | 320.16 after voucher | 35 | 27.2 | Lidar only | 54 × 46.3 wide. LDROBOT's driver page doesn't name it |
| LD06, established shop | 699.59 | 33.3 | 25.7 | Lidar, adapter, cable | 38.6 × 38.6 wide. Named by the driver |
| LD19 (D300 kit), established shop | 842.29 | 34.8 | 27.0 | Lidar, adapter, cables | 54 × 46.3 wide. Named by the driver |

- **LD14P mounting:** its motor hangs below its feet. The beam is 31.2 above the bottom of the motor, but only 20.2 above the feet. So it must stand on posts about 11 mm high, or have a hole for the motor. These figures come from the [LD14 drawing](https://wiki.youyeetoo.com/en/Lidar/LD14). Waveshare gives the LD14P the same outside size.
- **LD14P speed:** 6 scans per second by default, 2 to 8 possible. Range 8 m, from 0.1 or 0.15 m (Waveshare gives both). Class 1 laser.
- **X3:** YDLIDAR's own datasheet gives no size and says to ask their sales staff. The 40.5 comes from the seller's table. Range 8 m from 0.12 m, 5 to 10 scans per second, 4.8 to 5.2 V, Class 1 laser.
- **ROS 2:** LDROBOT has one driver for the [LD14 and LD14P](https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2) and another for the [LD06, LD19 and STL-27L](https://github.com/ldrobotSensorTeam/ldlidar_stl_ros2). Both say "foxy version and above", without naming Jazzy. YDLIDAR's [SDK table](https://github.com/YDLIDAR/YDLidar-SDK/blob/master/doc/Dataset.md) names the X3, and its [ROS 2 driver](https://github.com/YDLIDAR/ydlidar_ros2_driver) has instructions for Jazzy.
- Datasheets: [LD06](https://enacrobotique.github.io/doc/datasheets/LDROBOT_LD06_Datasheet.pdf), [LD19](https://www.elecrow.com/download/product/SLD06360F/LD19_Datasheet_V1.0.pdf), [STL-19P](https://files.waveshare.com/wiki/D500-LiDAR-Kit/LDROBOT_STL-19P_Datasheet_EN_v1.0(1).pdf).

## Size of the X3

The WSL session measured the maker's 3D model, [X3_Lidar.stp](../files/X3_Lidar.stp): 40.5 mm tall, with the beam 31.2 mm above the lowest point. The motor hangs 13.5 mm below the feet. The file is for the X3. It came from Yahboom's [public Google Drive folder](https://drive.google.com/drive/folders/1xHk2roRsXIAzQSYQ34NDX3rL6mj2g8LP), linked from [its GitHub page](https://github.com/YahboomTechnology/EAI-X3-X3ProLidar).
