#!/bin/bash
# Run from the project root with your own retail ROM and compatible R354-era save.
set -euo pipefail
rom=$(realpath "$1"); save=$(realpath "$2"); export ZT_AUDIO_DEVICE=null
make -j3 all build/test_r359_soak_{gcc,clang} build/test_r359_lifecycle_{gcc,clang} build/test_r359_long_{old,new}_{gcc,clang} build/test_r359_entry_{old,new}_{gcc,clang} build/test_r359_stack_{gcc,clang}
python3 tests/test_r359_tail_transform.py build/native_game_r358_hooks.c build/native_game_r359_hooks.c
python3 tools/r359_contracted_audit.py build/native_game_r358_hooks.c
python3 tools/r359_contracted_audit.py build/native_game_r359_hooks.c
bash verification/r359/run_long.sh
out=$(mktemp -d); trap 'rm -rf "$out"' EXIT
for cc in gcc clang; do
  ./build/test_r359_soak_$cc "$rom" > "$out/soak-$cc"
  diff -u verification/r358/soak-$cc.log "$out/soak-$cc"
  ./build/test_r359_lifecycle_$cc "$rom"
  ./build/test_r359_entry_old_$cc "$rom" > "$out/old-$cc"
  ./build/test_r359_entry_new_$cc "$rom" > "$out/new-$cc"
  diff -u "$out/old-$cc" "$out/new-$cc"
  test "$(wc -l < "$out/new-$cc")" = 2048
  (ulimit -s 512; ./build/test_r359_stack_$cc "$rom" "$save" 8192)
done
