#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?path to retail Zero Tolerance ROM}"
mkdir -p build verification/r511
python3 beyond_zero_tolerance/research/generate_r511_backports.py "$ZT_ROM"
args=("$ZT_ROM")
if [[ -n ${BZT_3M:-} || -n ${BZT_JUNE:-} ]]; then
 : "${BZT_3M:?}" "${BZT_JUNE:?}"
 args+=("$BZT_3M" "$BZT_JUNE")
fi
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc -Isrc/bzt tests/test_r511_beyond_render_leaves.c src/bzt/{bzt_render_leaves,bzt_native,bzt_map,bzt_startup,bzt_sound_init}.c src/original_c/{controller_r3,boot_stage2}.c src/{rom_discovery,native_menu_vdp}.c -lcrypto -o build/test_r511_render_$CC
 build/test_r511_render_$CC "${args[@]}" | tee verification/r511/render-$CC.log
done
make -j2 build/zt_pc build/zt_pc_clang
