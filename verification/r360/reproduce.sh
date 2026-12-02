#!/bin/bash
# From the project root: retail ROM and prior R359 full source archive.
set -euo pipefail
rom=$(realpath "$1"); archive=$(realpath "$2"); export ZT_AUDIO_DEVICE=null
out=$(mktemp -d); trap 'rm -rf "$out"' EXIT
unzip -p "$archive" 'ZeroTolerance_RE13_R359/src/native_present_r158.c' > "$out/r359_present.c"
make -j3 all build/test_r360_traversal_{gcc,clang} build/test_r360_baseline_gcc R360_BASELINE_SRC="$out/r359_present.c"
mkdir -p "$out/logs"
for v in baseline_gcc traversal_gcc traversal_clang; do
  for i in $(seq 0 47); do
    slot=$(printf '%02x' "$i")
    ./build/test_r360_$v "$rom" "$slot" > "$out/logs/$v-$slot.log"
  done
done
python3 tests/test_r360_compare.py "$out/logs"
for v in gcc clang; do
  for slot in 00 02 15 20 22; do
    ./build/test_r360_traversal_$v "$rom" "$slot" live | grep '^LIVE'
  done
done
