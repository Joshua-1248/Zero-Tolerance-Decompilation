#!/usr/bin/env bash
# Run from source root. Explicit cases: slot:inventory-mode; default all 48 slots in both modes.
set -euo pipefail
rom=$(realpath "$1"); logs=$(realpath -m "$2"); shift 2; mkdir -p "$logs"
export ZT_AUDIO_DEVICE=null
export LOG_DIR="$logs" ROM_FILE="$rom"
ulimit -c 0
if (( $# == 0 )); then
  for ((i=0;i<48;i++)); do printf -v slot "%02x" "$i"; set -- "$@" "$slot:0" "$slot:1"; done
fi
for label in "$@"; do for cc in gcc clang; do printf '%s %s\n' "$cc" "$label"; done; done | xargs -n2 -P4 bash -c '
  cc=$0; label=$1; slot=${label%:*}; mode=${label#*:}; prefix="$LOG_DIR/$cc-$slot-$mode"; rc=0
  (ulimit -s 512; timeout 180 "./build/test_r364_mixed_edges_$cc" "$ROM_FILE" "$slot" "$mode") >"$prefix.log" 2>"$prefix.edges" || rc=$?
  echo "$rc" >"$prefix.exit"
' 
