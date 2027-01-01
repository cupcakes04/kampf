#!/usr/bin/env bash
# Builds the firmware inside Docker. Nothing else needs installing.
#   ./build.sh              the real firmware          -> build/luchs-firmware.bin
#   ./build.sh simulated    fake motors, bare ESP32    -> build-simulated/luchs-firmware.bin
#   ./build.sh crashtest    freezes after 3 s driving  -> build-crashtest/luchs-firmware.bin
set -e
cd "$(dirname "$0")"
dir=build; defaults=sdkconfig.defaults
case "$1" in
  "") ;;
  simulated|crashtest) dir=build-$1; defaults="sdkconfig.defaults;sdkconfig.$1" ;;
  *) echo "usage: build.sh [simulated|crashtest]" >&2; exit 1 ;;
esac
# Settings are read again on every build, so an edited sdkconfig file always counts.
rm -f "$dir/sdkconfig"
docker run --rm -v "$PWD:/project" -w /project -e HOST_IDS="$(id -u):$(id -g)" -e DIR="$dir" -e DEFAULTS="$defaults" \
  espressif/idf:release-v5.5 bash -c '
    set -e
    trap "chown -R $HOST_IDS /project" EXIT
    git config --global --add safe.directory "*"
    pip install -q --root-user-action=ignore catkin_pkg colcon-common-extensions lark
    idf.py -B "$DIR" -D SDKCONFIG="$DIR/sdkconfig" -D SDKCONFIG_DEFAULTS="$DEFAULTS" build
    cd "$DIR" && esptool.py --chip esp32 merge_bin -o luchs-firmware.bin @flash_args'
