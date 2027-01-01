#!/usr/bin/env bash
# Runs the simulated-motor firmware in an ESP32 emulator, connected to a real
# micro-ROS agent, and drives it with ROS 2 messages. Run "./build.sh simulated" first.
set -e
cd "$(dirname "$0")"
work=$(mktemp -d)
net=luchs-test-$$
cleanup() { docker rm -f "$net-esp32" >/dev/null 2>&1 || true; docker network rm "$net" >/dev/null 2>&1 || true; rm -rf "$work"; }
trap cleanup EXIT
cp ../build-simulated/luchs-firmware.bin "$work/flash.bin"
truncate -s 4M "$work/flash.bin"
docker network create "$net" >/dev/null
docker run -d --name "$net-esp32" --network "$net" --network-alias esp32 -v "$work:/flash" \
    espressif/idf:release-v5.5 qemu-system-xtensa -nographic -machine esp32 -monitor none \
    -drive file=/flash/flash.bin,if=mtd,format=raw -serial tcp::5555,server,nowait >/dev/null
docker run --rm --network "$net" -v "$PWD:/test:ro" --entrypoint bash microros/micro-ros-agent:jazzy -c \
    'source /opt/ros/jazzy/setup.bash; source /uros_ws/install/local_setup.bash; python3 -u /test/emulator_check.py' \
    || { echo "--- emulator log"; docker logs "$net-esp32" 2>&1 | tail -20; exit 1; }
