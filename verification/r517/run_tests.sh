#!/usr/bin/env bash
set -euo pipefail
: "${BZT_3M:?path to July prototype}"
for CC in gcc clang; do
 for TEST in r517_beyond_cold r516_beyond_character r513_beyond_options r510_beyond_runtime; do
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_${TEST}.c src/bzt/bzt_{renderer_setup,native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/original_c/screen_scale_entry_r62.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm build/${CC}_native_view_r158_gen.o -o build/test_${TEST}_${CC}
  build/test_${TEST}_${CC} "$BZT_3M" | tee verification/r517/${TEST}-${CC}.log
 done
done
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r517_beyond_renderer.c src/bzt/bzt_{renderer_setup,map,native}.c src/original_c/screen_scale_entry_r62.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto build/${CC}_native_view_r158_gen.o -o build/test_r517_renderer_$CC
 build/test_r517_renderer_$CC "$BZT_3M" | tee verification/r517/renderer-$CC.log
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r514_beyond_window.c src/bzt/bzt_{map,native}.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r517_window_$CC
 build/test_r517_window_$CC "$BZT_3M" | tee verification/r517/window-$CC.log
done
if [[ -n ${ZT_ROM:-} ]]; then
 make test-r515-host test-r515-audio ROM="$ZT_ROM"
fi
