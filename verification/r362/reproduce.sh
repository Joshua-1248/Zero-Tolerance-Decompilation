#!/usr/bin/env bash
set -euo pipefail
rom=$(realpath "$1"); save=$(realpath "$2"); export ZT_AUDIO_DEVICE=null
ulimit -c 0
make -j4 all build/test_r362_soak_{gcc,clang} build/test_r362_lifecycle_{gcc,clang} build/test_r362_guard_{gcc,clang} build/test_r362_idle_{gcc,clang}
logs=$(mktemp -d); trap 'rm -rf "$logs"' EXIT
for cc in gcc clang; do
 for test in soak lifecycle; do
  ./build/test_r362_${test}_${cc} "$rom" >"$logs/$test-$cc.log" 2>"$logs/$test-$cc.edges"
  diff -u "verification/r361/$test-$cc.log" "$logs/$test-$cc.log"
 done
 for stack in 512 8192; do
  (ulimit -s "$stack"; ./build/test_r362_guard_$cc "$rom" "$save")
 done
 (ulimit -s 512; ./build/test_r362_idle_$cc "$rom" "$save" 20000)
done
python3 tools/r362_edge_audit.py verification/r361/indirect_sites.json build/native_game_r362_hooks.c "$logs"
