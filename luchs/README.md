# luchs: spec sheet

AMR (autonomous mobile robot): two driven wheels, one caster, lidar, camera.

**Build rule:** 3D print what can be printed, buy the rest online.

The numbers are the simulated robot's, from the FYP: repo `y4_ee`, commit `bbbef8d`, folder `modules/EEEE4077_mechatronics_proj/ws/src`, files `fyp_description/urdf/params.xacro` and `fyp_bringup/config/nav2_params.yaml`. Nothing has been measured on a real robot.

**Source column:** *kit* = Maker's Pet Mini files, *listing* = reseller listing, not confirmed, *choice* = our own pick or estimate, *calculated* = worked out from the other numbers.

## Body

| | Value | Source |
|---|---|---|
| Shape | round, one cylinder | kit, simplified |
| Diameter | 124 mm | kit |
| Body height | 70.8 mm | kit |
| Floor clearance | 14.9 mm | kit |
| Radius used for navigation | 75 mm (the wheels reach past the body) | calculated |
| Total mass | 0.86 kg | calculated |
| Body mass | 0.45 kg | kit |
| Body centre of mass | 15 mm behind the axle | choice |

## Drive

| | Value | Source |
|---|---|---|
| Type | differential: 2 driven wheels, 1 caster at the back | kit |
| Wheel diameter | 43 mm | kit |
| Wheel width | 5.5 mm | kit |
| Distance between wheels, centre to centre | 105.043 mm | kit |
| Wheel mass | 0.05 kg each | kit |
| Caster diameter | 17 mm | kit |
| Caster centre | 11 mm in from the back edge | kit |
| Caster mass | 0.05 kg | kit |
| Top wheel speed | 180 rpm | kit |
| Top speed | 0.41 m/s | calculated |
| Acceleration | 2.0 m/s² | kit |
| Braking | 2.0 m/s² | choice |
| Turn rate limit in navigation | 1.9 rad/s | navigation settings |
| Wheel odometry rate | 20 Hz | kit |

## Lidar

| | Value | Source |
|---|---|---|
| Model | LDROBOT LD14P | kit |
| Scan height above the floor | 85.3 mm | kit |
| Position | centred on the turning axis | simulation |
| Range | 0.10 to 8.0 m | listing |
| Scan rate | 6 Hz | listing |
| Points per scan | 667 (one every 0.54°) | listing |
| Noise | 10 mm | choice |
| Mass | 0.20 kg with its motor | kit |

The kit mounts the lidar upside down. The simulation has it upright.

## Camera

| | Value | Source |
|---|---|---|
| Height above the floor | 250 mm, on a mast | choice |
| Mast | 164 mm long, 10 mm diameter, 0.03 kg | choice |
| Direction | forward, level | choice |
| Field of view | 90° horizontal | choice |
| Image | 640 × 480 at 10 Hz | choice |
| Mass | 0.03 kg | choice |
