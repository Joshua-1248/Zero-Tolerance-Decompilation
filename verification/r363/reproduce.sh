#!/usr/bin/env bash
# Run from source root. ROM is supplied by user; no save file required.
set -euo pipefail
rom=$(realpath "$1")
logs=${2:-"$(mktemp -d)"}
mkdir -p "$logs"
logs=$(realpath "$logs")
export ZT_AUDIO_DEVICE=null
ulimit -c 0
make -j2 build/test_r363_floor_edges_{gcc,clang} build/test_r363_full_intro_{gcc,clang}
run_case() {
    local cc=$1 name=$2 label=$3 prefix=$4
    local rc=0
    (ulimit -s 512; timeout 120 "./build/test_r363_${name}_$cc" "$rom" "$label") >"$prefix.log" 2>"$prefix.edges" || rc=$?
    echo "$rc" >"$prefix.exit"
    return "$rc"
}
for cc in gcc clang; do
    for ((i=0;i<48;i++)); do
        printf -v slot '%02x' "$i"
        run_case "$cc" floor_edges "$slot" "$logs/$cc-$slot"
    done
    for ch in 0 1 2 3 4; do
        run_case "$cc" full_intro "$ch" "$logs/intro-$cc-$ch"
    done
done
python3 tools/r363_edge_sweep.py "$logs" build/native_game_r362_hooks.c >"$logs/observed_edges.json"
printf 'Verified results: %s\n' "$logs/observed_edges.json"
