#!/usr/bin/env bash
# Run from source root with private retail ROM and compatible recovered save.
set -euo pipefail
rom=$(realpath "$1"); save=$(realpath "$2"); export ZT_AUDIO_DEVICE=null
ulimit -c 0
make -j2 all build/test_r359_soak_{gcc,clang} build/test_r359_lifecycle_{gcc,clang} build/test_r361_stack_reserve_{gcc,clang} build/test_r361_idle_{gcc,clang}
python3 tools/r361_indirect_audit.py build/native_game_r359_hooks.c "$rom"
for cc in gcc clang; do
  tmp=$(mktemp)
  ./build/test_r359_soak_$cc "$rom" > "$tmp"; diff -u verification/r359/soak-$cc.log "$tmp"
  ./build/test_r359_lifecycle_$cc "$rom" > "$tmp"; diff -u verification/r359/lifecycle-$cc.log "$tmp"
  rm "$tmp"
  for stack in 512 8192; do
    (ulimit -s "$stack"; ./build/test_r361_stack_reserve_$cc "$rom" "$save")
  done
  (ulimit -s 512; ./build/test_r361_idle_$cc "$rom" "$save" 20000)
done
