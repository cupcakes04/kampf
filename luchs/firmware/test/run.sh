#!/usr/bin/env bash
# Tests the safety logic on this PC. Needs only gcc.
set -e
cd "$(dirname "$0")"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
gcc -std=gnu17 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined -I../main \
    test_drive.c ../main/drive.c -lm -o "$out/test_drive"
"$out/test_drive"
