# luchs firmware

The program for luchs's ESP32. It drives the two wheel motors, reads their encoders and the battery, and enforces the [safety rules](../README.md#safety-rules). It talks to ROS 2 Jazzy on the Raspberry Pi over the USB cable, with micro-ROS.

**Status (2027-01-02):** written, and tested on a PC and in an ESP32 emulator. **It has never run on a real ESP32 or moved a real motor.** The speed control is tuned on a simulated motor, and the values marked `MEASURE` in [config.h](main/config.h) are estimates.

## Wiring

The ESP32 stands on an expansion board, with a screw terminal for each pin.

For an original ESP32 on a 30-pin board. An S3 needs other pins.

| ESP32 pin | Goes to |
|---|---|
| 25, 26 | Motor driver M1A, M1B (left motor) |
| 32, 33 | Motor driver M2A, M2B (right motor) |
| 18, 19 | Left encoder, signals A and B |
| 21, 22 | Right encoder, signals A and B |
| 34 | Battery voltage, through 47 kΩ and 10 kΩ |
| 35 | Motor supply after the stop relay, through 47 kΩ and 10 kΩ |
| 3.3 V, GND | Encoder supply |
| 16, 17 | Keep free for greif's servo board |

The 4.7 kΩ resistors from 25, 26, 32 and 33 to ground are required. They hold the motors off while the chip starts. They sit on the plug-in board: see the "Plug in the signal wires and resistors" step in the 3D model.

## ROS 2 messages

| Topic | Type | |
|---|---|---|
| `/cmd_vel` | `geometry_msgs/Twist` | In. Forward speed in m/s and turning speed in rad/s. Repeat it at least every 0.5 s, or the robot stops |
| `/joint_states` | `sensor_msgs/JointState` | Out, 50 Hz. Angle and speed of `left_wheel_joint` and `right_wheel_joint` |
| `/battery_state` | `sensor_msgs/BatteryState` | Out, 1 Hz. Voltage only |
| `/base_status` | `std_msgs/String` | Out, 5 Hz. One of the states below, plus ` BATTERY_LOW` under 10.8 V |

| State | Meaning | How it ends |
|---|---|---|
| `READY` | Follows commands | |
| `NO_SUPPLY` | The stop button was pressed, or START wasn't yet | Press START |
| `WAIT_FOR_ZERO` | START was pressed, but the computer never stopped asking for its old speed | Send zero once, or nothing for 0.5 s |
| `JAMMED` | A driven wheel didn't turn for 1 s, or its encoder failed | Find the cause, then press the stop button, and START |
| `RUNAWAY` | A wheel ran for 0.5 s although it should stand still. A wire may be off the motor driver. Both wheels are braked | Find the cause, then press the stop button, and START |
| `BATTERY_UNREADABLE` | The battery reading makes no sense, so its wire is probably broken | Repair it |
| `BATTERY_EMPTY` | Under 10.5 V for 3 s. The computer should shut down | Switch off and charge |

The motors are on only in `READY`. In `RUNAWAY`, both inputs of each motor are switched on, which brakes it (MDD3A datasheet, table 3). Before that, a wheel can run about 25 cm by itself. This is calculated, not measured. If the ESP32's program freezes, a watchdog restarts the chip after 0.3 s, and the motor pins are switched off before the restart.

## Build and test

Only Docker is needed. The first build takes several minutes.

```bash
test/run.sh             # safety rules, on this PC
./build.sh simulated    # fake motors, for a bare ESP32
test/emulator.sh        # that build, in an emulator, driven by real ROS 2 messages
./build.sh              # the real firmware
```

If you change `app-colcon.meta`, delete `managed_components/` before building.

## Put it on the ESP32

WSL can't see USB devices by default, so the Raspberry Pi is the easiest place to do this. Use the `luchs-firmware.bin` from the build folder you want:

```bash
python3 -m venv ~/esptool && ~/esptool/bin/pip install esptool    # Ubuntu 24.04 refuses a plain pip install
ls -l /dev/serial/by-id                                           # shows which ttyUSB is the ESP32
~/esptool/bin/esptool --chip esp32 --port /dev/ttyUSB0 write_flash 0x0 luchs-firmware.bin
```

Then connect it to ROS 2:

```bash
docker run --rm --net=host -e FASTDDS_BUILTIN_TRANSPORTS=UDPv4 --device=/dev/ttyUSB0 microros/micro-ros-agent:jazzy serial --dev /dev/ttyUSB0 -b 460800
```

- **Keep the `FASTDDS` setting.** Without it, ROS 2 lists the robot's topics but gets no data from them, because the two sides wrongly think they share memory.
- **The number in `ttyUSB0` can change** when the lidar is plugged in too. Use the ESP32's full name from `/dev/serial/by-id` in both places instead.

## First tests, in this order

1. **Bare ESP32, no motors:** use the `simulated` build. `ros2 topic echo /base_status` should show `READY`.
2. **On the robot, wheels off the floor, real firmware, before START:** compare `/battery_state` with a multimeter at the battery. Correct `BATTERY_SCALE` in `config.h`: old value × meter reading ÷ reported voltage. Do the same for `SUPPLY_SCALE`, which has to be read with START pressed. This matters, because the ESP32 can be wrong by a few tenths of a volt and the limits are only 0.3 V apart.
3. **Directions:** press the stop button first, because turning a motor makes power that could switch the relay on. Roll each wheel forward by hand. Its angle in `/joint_states` should go up. If it doesn't, set `LEFT_ENC_REVERSED` or `RIGHT_ENC_REVERSED` to 1.
4. **START, then a slow 0.05 m/s:** both wheels should turn forward. If one turns backward, the robot stops as `JAMMED` within about 1 s. Swap that motor's two wires.
5. **Ten full turns of a wheel by hand,** with the stop button pressed, should add 62.8 rad. If not, correct `COUNTS_PER_WHEEL_TURN`.
6. **Watchdog:** use the `crashtest` build and drive. After 3 s the program freezes on purpose, and the wheels must stop within half a second. If they don't, don't use the robot. Put the real firmware back afterwards.
7. **Slowest speed:** try 0.03 m/s, then 0.01 m/s. If a wheel doesn't move and the robot says `JAMMED`, raise `FRICTION_OUTPUT` in `config.h` a little.
8. The other tests in the "Test it with the wheels off the floor" step of the 3D model.

## Not written yet

These run on the Raspberry Pi, not here:

- **Shutdown:** a small program that switches the Pi off when `/base_status` says `BATTERY_EMPTY`. Until it exists, the Pi won't shut itself down.
- **Odometry:** a program that turns `/joint_states` into the robot's position, for navigation.

With greif, this firmware also has to refuse to drive unless the arm is folded.

## Files

| | |
|---|---|
| `main/config.h` | Every number: pins, sizes, limits |
| `main/drive.c` | Speed control and all safety rules. No hardware code |
| `main/board.c` | Motor outputs, encoders, voltages |
| `main/board_simulated.c` | Stands in for `board.c` when there are no motors |
| `main/ros.c` | ROS 2 messages |
| `main/main.c` | Starts everything, and holds the 100 Hz control loop |
