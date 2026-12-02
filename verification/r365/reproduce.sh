#!/usr/bin/env bash
# Run from source root. Retail ROM not distributed.
set -euo pipefail
rom=$(realpath "$1"); logs=$(realpath -m "$2"); mkdir -p "$logs"
make -j2 build/test_r365_combat_{gcc,clang} build/test_r365_traversal_{gcc,clang} > "$logs/build.log" 2>&1
for cc in gcc clang; do
  (ulimit -s 512; ZT_AUDIO_DEVICE=null timeout 180 "build/test_r365_combat_$cc" "$rom" > "$logs/$cc-combat.log" 2> "$logs/$cc-combat.edges"); echo 0 > "$logs/$cc-combat.exit"
  for slot in 00 02 15 20 22; do
    (ulimit -s 512; ZT_AUDIO_DEVICE=null timeout 90 "build/test_r365_traversal_$cc" "$rom" "$slot" live > "$logs/$cc-traversal-$slot.log" 2> "$logs/$cc-traversal-$slot.edges"); echo 0 > "$logs/$cc-traversal-$slot.exit"
  done
done
python3 tools/r365_targeted_edges.py "$logs" build/native_game_r362_hooks.c > "$logs/observed_edges.json"
python3 tools/r364_observed_tail_audit.py build/native_game_r362_hooks.c "$logs/observed_edges.json" verification/r361/indirect_sites.json > "$logs/call_graph.json"
