# luchs

A small two-wheeled AMR (autonomous mobile robot), built DIY.

**Rule:** print what can be 3D printed, buy the rest online.

What to buy and print: [parts.md](parts.md)

## Starting point

The simulated robot in my FYP (`y4_ee` repo, `modules/EEEE4077_mechatronics_proj`) copies the size of the Maker's Pet Mini, a 120 mm robot kit with free print files. Building that body keeps the real robot close to the simulated one.

| | Simulated robot |
|---|---|
| Body | round, 124 mm across |
| Drive | 2 driven wheels + 1 caster at the back |
| Wheels | 43 mm diameter, 105 mm apart |
| Top speed | 0.41 m/s (180 rpm) |
| Lidar | LDROBOT LD14P, scanning 85 mm above the floor |
| Camera | 250 mm above the floor, on a mast |
| Mass | 0.86 kg |

## How the kit works

The ESP32 on the robot runs the motors and reads the lidar. It sends the data over 2.4 GHz Wi-Fi to a PC, which runs ROS 2 and does the mapping and navigation. There is no Raspberry Pi and no camera on the kit.

## To decide

1. **Buy the kit without printed parts, or buy each part separately?** See [parts.md](parts.md).
2. **Camera and computer.** The FYP hardware page wants a Pi-class board and a USB camera. The kit has neither, so they need space, power and a mast that needs designing. Option: get it driving with lidar only, then add the camera.
3. **Battery.** The kit is designed for 6 AA alkaline cells. Two 18650 lithium cells also fit, but the seller says that is at your own risk, and they need protected cells and a proper charger.
4. **Budget.** Not set. The FYP notes mention about RM 700 as the usual project cap.

## To check

- **Motor voltage.** The motors are 12 V, 200 rpm with no load. 6 AA cells give about 9 V. If the driver board doesn't raise that to 12 V, top speed is nearer 0.34 m/s than 0.41 (my estimate). Ask the seller or measure it.
- **Weight.** The seller lists the kit at about 0.34 to 0.37 kg, and batteries aren't included. The simulated robot is 0.86 kg. The lidar is listed at about 100 g, but is 200 g in the simulation. Weigh the real one, then correct the simulation.
- **Tipping when braking.** By calculation, the simulated robot starts to lift its caster above about 1.7 m/s² of braking, and the FYP allows 2.0. Put the battery low and towards the back. Not tested yet.
