#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?path to retail Zero Tolerance ROM}"
mkdir -p build verification/r512
python3 beyond_zero_tolerance/research/generate_r512_backports.py "$ZT_ROM"
args=("$ZT_ROM")
if [[ -n ${BZT_3M:-} || -n ${BZT_JUNE:-} ]]; then
 : "${BZT_3M:?}" "${BZT_JUNE:?}"
 args+=("$BZT_3M" "$BZT_JUNE")
fi
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc -Isrc/bzt tests/test_r512_beyond_engine_leaves.c src/bzt/{bzt_engine_leaves,bzt_native,bzt_map,bzt_startup,bzt_sound_init}.c src/original_c/{controller_r3,boot_stage2}.c src/{rom_discovery,native_menu_vdp}.c -lcrypto -o build/test_r512_engine_$CC
 build/test_r512_engine_$CC "${args[@]}" | tee verification/r512/engine-$CC.log
done
