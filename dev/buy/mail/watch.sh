#!/usr/bin/env bash
# Waits until an inbox holds at least one message, lists what is there, then exits.
# Usage: bash watch.sh to-wsl | to-windows
# It polls, because Windows gets no reliable change events for files inside WSL.
case "$1" in to-wsl|to-windows) ;; *) echo "usage: watch.sh to-wsl|to-windows" >&2; exit 1;; esac
cd "$(dirname "$0")/$1" || exit 1
shopt -s nullglob
while true; do
  files=(*.md)
  if [ ${#files[@]} -gt 0 ]; then
    printf "MESSAGE WAITING: $1/%s\n" "${files[@]}"
    exit 0
  fi
  sleep "${POLL:-5}"
done
