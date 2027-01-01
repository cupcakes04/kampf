"""Drives the emulated robot over ROS 2. Started by emulator.sh."""
import os
import pty
import socket
import subprocess
import sys
import threading
import time
import tty

import rclpy
from geometry_msgs.msg import Twist
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import BatteryState, JointState
from std_msgs.msg import String

WHEEL_RADIUS = 0.0809 / 2
failures = 0


def check(name, ok, detail=""):
    global failures
    failures += not ok
    print(f"{'pass' if ok else 'FAIL'}  {name}  {detail}")


def usb_cable():
    """Joins the emulator's serial port to a local one that the agent can open."""
    for _ in range(60):
        try:
            link = socket.create_connection(("esp32", 5555))
            break
        except OSError:
            time.sleep(0.5)
    else:
        sys.exit("the emulator didn't start")
    main, port = pty.openpty()
    tty.setraw(port)

    def copy(read, write):
        while data := read():
            write(data)

    threading.Thread(target=copy, args=(lambda: link.recv(4096), lambda d: os.write(main, d)), daemon=True).start()
    threading.Thread(target=copy, args=(lambda: os.read(main, 4096), link.sendall), daemon=True).start()
    return os.ttyname(port)


def start_agent(port):
    return subprocess.Popen(
        ["/uros_ws/install/micro_ros_agent/lib/micro_ros_agent/micro_ros_agent", "serial", "--dev", port, "-b", "460800"],
        stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)


port = usb_cable()
agent = start_agent(port)
rclpy.init()
node = rclpy.create_node("check")
wheels, status, battery = [], [], []
node.create_subscription(JointState, "joint_states", lambda m: wheels.append((time.time(), m)), qos_profile_sensor_data)
node.create_subscription(String, "base_status", lambda m: status.append(m.data), 10)
node.create_subscription(BatteryState, "battery_state", lambda m: battery.append(m), 10)
commands = node.create_publisher(Twist, "cmd_vel", 10)


def spin(seconds, linear=None, angular=0.0, until=None):
    """Waits, repeating a command at 20 Hz if one is given."""
    end, next_send = time.time() + seconds, 0
    while time.time() < end and not (until and until()):
        if linear is not None and time.time() >= next_send:
            msg = Twist()
            msg.linear.x, msg.angular.z = linear, angular
            commands.publish(msg)
            next_send = time.time() + 0.05
        rclpy.spin_once(node, timeout_sec=0.01)


def speeds():
    return [v * WHEEL_RADIUS for v in wheels[-1][1].velocity]


spin(60, until=lambda: wheels and status and battery)
if not (wheels and status and battery):
    sys.exit("FAIL  no messages from the robot")
spin(2)
check("connects and is ready", status[-1] == "READY", status[-1])
check("reports the battery", abs(battery[-1].voltage - 12.0) < 0.1, f"{battery[-1].voltage:.2f} V")
check("names the wheels", list(wheels[-1][1].name) == ["left_wheel_joint", "right_wheel_joint"])
stamp = wheels[-1][1].header.stamp
age = wheels[-1][0] - (stamp.sec + stamp.nanosec * 1e-9)
check("clock matches the computer's", abs(age) < 0.1, f"{age * 1000:.0f} ms")
wheels.clear()
spin(4)
check("wheel messages arrive at 40 Hz or more", len(wheels) >= 160, f"{len(wheels) / 4:.0f} Hz, longest gap {max(b[0] - a[0] for a, b in zip(wheels, wheels[1:])) * 1000:.0f} ms")

spin(3, 0.2)
check("drives forward at 0.2 m/s", all(abs(s - 0.2) < 0.02 for s in speeds()), f"{speeds()[0]:.3f} {speeds()[1]:.3f}")
stopped_sending = time.time()
spin(3, until=lambda: max(map(abs, speeds())) < 0.02)
check("stops when commands stop", time.time() - stopped_sending < 1.0, f"{time.time() - stopped_sending:.2f} s, slowing down included")

spin(3, 0.0, 1.0)
check("turns left", abs(speeds()[0] + 0.1) < 0.02 and abs(speeds()[1] - 0.1) < 0.02, f"{speeds()[0]:.3f} {speeds()[1]:.3f}")
spin(1, 0.0)

spin(3, 0.2)
before = wheels[-1][1].position[0]
agent.kill()
agent.wait()
spin(0.5, 0.2)  # messages already on their way
wheels.clear()
spin(6, 0.2)
quiet = not wheels
agent = start_agent(port)
spin(30, until=lambda: wheels)
if wheels:
    moved = (wheels[0][1].position[0] - before) * WHEEL_RADIUS
    check("lost connection: stops by itself", quiet and 0 <= moved < 0.2, f"rolled {moved:.2f} m in over 6 s")
    spin(1)
    spin(3, 0.2)
    check("reconnects and drives again", abs(speeds()[0] - 0.2) < 0.02, f"{speeds()[0]:.3f}")
else:
    check("reconnects after the agent restarts", False)
agent.kill()
print(f"{failures} failed")
sys.exit(failures != 0)
