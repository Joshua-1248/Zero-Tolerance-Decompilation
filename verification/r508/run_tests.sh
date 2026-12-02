#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?set retail ROM path}" "${BZT_3M:?set 3 MiB ROM path}" "${BZT_JUNE:?set June ROM path}"
mkdir -p build verification/r508
for CC in gcc clang; do
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r508_beyond_frontend.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r508_frontend_$CC
  build/test_r508_frontend_$CC "$BZT_3M" "$BZT_JUNE" | tee verification/r508/frontend-$CC.log
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r507_beyond_sound.c src/bzt/bzt_{native,map,startup,sound_init,audio}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c build/${CC}_native_z80_r164_gen.o -lcrypto -o build/test_r507_sound_$CC
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r506_beyond.c src/bzt/bzt_{native,map,startup,sound_init}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r506_beyond_$CC
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r505_beyond.c tests/r505_retail_leaf_reference.c src/bzt/bzt_{native,map,backported}.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r505_beyond_$CC
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r505_beyond_audio.c src/bzt/bzt_{native,map,audio}.c src/rom_discovery.c build/${CC}_native_z80_r164_gen.o -lcrypto -o build/test_r505_beyond_audio_$CC
  build/test_r507_sound_$CC "$BZT_3M" "$BZT_JUNE" >verification/r508/startup-$CC.log
  build/test_r506_beyond_$CC "$BZT_3M" "$BZT_JUNE" >verification/r508/map-$CC.log
  build/test_r505_beyond_$CC "$ZT_ROM" "$BZT_3M" "$BZT_JUNE" >verification/r508/leaf-$CC.log
  build/test_r505_beyond_audio_$CC "$ZT_ROM" "$BZT_3M" "$BZT_JUNE" >verification/r508/z80-$CC.log
done
for exe in zt_pc zt_pc_clang; do
  build/$exe --version
  xvfb-run -a python3 tests/test_r505_campaign_x11.py build/$exe "$ZT_ROM" "$BZT_3M" >verification/r508/x11-$exe.log
done
