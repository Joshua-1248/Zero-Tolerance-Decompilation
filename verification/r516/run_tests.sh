#!/usr/bin/env bash
set -euo pipefail
: "${BZT_3M:?path to July prototype}"
for CC in gcc clang; do
 for TEST in r516_beyond_cold r516_beyond_character r513_beyond_options r510_beyond_runtime; do
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_${TEST}.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_${TEST}_${CC}
  build/test_${TEST}_${CC} "$BZT_3M" | tee verification/r516/${TEST}-${CC}.log
 done
done
