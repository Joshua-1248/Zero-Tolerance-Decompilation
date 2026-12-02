#!/usr/bin/env bash
# Run from source root; original ROM required, not included.
set -euo pipefail
rom=$(realpath "$1"); logs=$(realpath -m "$2"); mkdir -p "$logs"
make -j2 build/test_r366_password_{gcc,clang} build/test_r366_actors_{gcc,clang} build/test_r366_table_{gcc,clang} > "$logs/build.log" 2>&1
for cc in gcc clang; do
  for mode in match mismatch; do
    args=(); [[ $mode != mismatch ]] || args+=(mismatch)
    (ulimit -s 512; ZT_AUDIO_DEVICE=null timeout 100 "build/test_r366_password_$cc" "$rom" "${args[@]}" > "$logs/$cc-password-$mode.log" 2> "$logs/$cc-password-$mode.edges"); echo 0 > "$logs/$cc-password-$mode.exit"
  done
  for slot in 00 02 15 20 22; do
    (ulimit -s 512; ZT_AUDIO_DEVICE=null timeout 60 "build/test_r366_actors_$cc" "$rom" "$slot" > "$logs/$cc-actors-$slot.log" 2> "$logs/$cc-actors-$slot.edges"); echo 0 > "$logs/$cc-actors-$slot.exit"
  done
  (ulimit -s 512; "build/test_r366_table_$cc" "$rom" > "$logs/$cc-table.log" 2>&1); echo 0 > "$logs/$cc-table.exit"
done
python3 tools/r366_targeted_edges.py "$logs" build/native_game_r362_hooks.c "$rom" > "$logs/observed_edges.json"
python3 tools/r364_observed_tail_audit.py build/native_game_r362_hooks.c "$logs/observed_edges.json" verification/r361/indirect_sites.json > "$logs/call_graph.json"
python3 tools/r366_candidate_graph.py "$logs" build/native_game_r362_hooks.c
