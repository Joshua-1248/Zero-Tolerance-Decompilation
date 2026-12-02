#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?}" "${BZT_3M:?}" "${BZT_JUNE:?}"
mkdir -p verification/r510 build
make -j2 build/zt_pc build/zt_pc_clang
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r510_beyond_runtime.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_r510_runtime_$CC
 build/test_r510_runtime_$CC "$BZT_3M" "$BZT_JUNE" | tee verification/r510/runtime-$CC.log
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r508_beyond_frontend.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r508_frontend_$CC
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r507_beyond_sound.c src/bzt/bzt_{native,map,startup,sound_init,audio}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c build/${CC}_native_z80_r164_gen.o -lcrypto -o build/test_r507_sound_$CC
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r506_beyond.c src/bzt/bzt_{native,map,startup,sound_init}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r506_beyond_$CC
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r509_beyond_menu.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r509_menu_$CC
 build/test_r509_menu_$CC "$BZT_3M" "$BZT_JUNE" >verification/r510/menu-regression-$CC.log
 build/test_r508_frontend_$CC "$BZT_3M" "$BZT_JUNE" >verification/r510/frontend-regression-$CC.log
 build/test_r507_sound_$CC "$BZT_3M" "$BZT_JUNE" >verification/r510/startup-regression-$CC.log
 build/test_r506_beyond_$CC "$BZT_3M" "$BZT_JUNE" >verification/r510/map-regression-$CC.log
done
for exe in zt_pc zt_pc_clang; do
 xvfb-run -a -s '-screen 0 1024x768x24' python3 tests/test_r510_beyond_x11.py build/$exe "$ZT_ROM" "$BZT_3M" "$BZT_JUNE" >verification/r510/x11-$exe.log 2>&1
done
