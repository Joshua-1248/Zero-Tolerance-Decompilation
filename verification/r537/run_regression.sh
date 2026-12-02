#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${BZT_3M:?path to supplied July prototype}"
: "${ZT_ROM:?path to retail ROM}"
mkdir -p build
python3 beyond_zero_tolerance/research/generate_r519_projection_reference.py "$ZT_ROM" "$BZT_3M" build/r519_projection_ref.c
python3 beyond_zero_tolerance/research/generate_r519_wall_rows.py "$BZT_3M" build/r519_wall_rows.inc
cmp build/r519_wall_rows.inc verification/r519/bzt_wall_rows_reference.inc
for CC in gcc clang; do
 common=(-O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc)
 for TEST in r519_projection r519_wall_columns r518_beyond_wall_face r529_beyond_rays r517_beyond_renderer; do
  extra=(); if [[ $TEST == r519_projection ]]; then extra+=(build/r519_projection_ref.c); fi
  "$CC" "${common[@]}" tests/test_${TEST}.c "${extra[@]}" src/bzt/bzt_{renderer_setup,render_leaves,map,native}.c src/original_c/screen_scale_entry_r62.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto build/${CC}_native_view_r158_gen.o -o build/test_${TEST}_${CC}
  case $TEST in r519_projection) build/test_${TEST}_${CC};; r529_beyond_rays) build/test_${TEST}_${CC} "$BZT_3M" "$ZT_ROM";; *) build/test_${TEST}_${CC} "$BZT_3M";; esac
 done
 for TEST in r537_beyond_cold r516_beyond_character r513_beyond_options r510_beyond_runtime; do
  "$CC" "${common[@]}" tests/test_${TEST}.c src/bzt/bzt_{renderer_setup,render_leaves,native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/original_c/screen_scale_entry_r62.c src/{native_original_counter_1e00e,native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3,vdp_command_queue_r40}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm build/${CC}_native_view_r158_gen.o -o build/test_${TEST}_${CC}
  build/test_${TEST}_${CC} "$BZT_3M"
 done
 "$CC" "${common[@]}" tests/test_r514_beyond_window.c src/bzt/bzt_{map,native}.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r519_window_$CC
 build/test_r519_window_$CC "$BZT_3M"
done
make test-r515-host test-r515-audio test-r518-mp test-r518-death-mode test-r406-bot-goals test-r408-bot-nav test-r409-bot-floors test-r411-triangles ROM="$ZT_ROM"
