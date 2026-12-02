#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?path to original retail ROM}" "${BZT_3M:?path to July prototype ROM}"
mkdir -p build verification/r513
make -j2 build/zt_pc build/zt_pc_clang
for CC in gcc clang; do
 for TEST in options character; do
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r513_beyond_${TEST}.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_r513_${TEST}_$CC
  build/test_r513_${TEST}_$CC "$BZT_3M" | tee verification/r513/${TEST}-${CC}.log
 done
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r506_beyond.c src/bzt/bzt_{native,map,startup,sound_init}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/{boot_stage2,controller_r3}.c -lcrypto -o build/test_r513_maps_$CC
 build/test_r513_maps_$CC "$BZT_3M" | tee verification/r513/maps-$CC.log
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r509_beyond_menu.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/{boot_stage2,controller_r3}.c -lcrypto -o build/test_r513_menu_$CC
 build/test_r513_menu_$CC "$BZT_3M" | tee verification/r513/menu-$CC.log
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r510_beyond_runtime.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_r513_runtime_$CC
 build/test_r513_runtime_$CC "$BZT_3M" | tee verification/r513/runtime-regression-$CC.log
done
