#!/usr/bin/env bash
set -euo pipefail
: "${ZT_ROM:?path to original retail ROM}" "${BZT_3M:?path to July prototype ROM}"
mkdir -p build verification/r514
make -j2 build/zt_pc build/zt_pc_clang
for CC in gcc clang; do
 for TEST in options character; do
  REV=r513; if [[ $TEST == character ]]; then REV=r514; fi
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_${REV}_beyond_${TEST}.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_r514_${TEST}_$CC
  build/test_r514_${TEST}_$CC "$BZT_3M" | tee verification/r514/${TEST}-${CC}.log
 done
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r506_beyond.c src/bzt/bzt_{native,map,startup,sound_init}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/{boot_stage2,controller_r3}.c -lcrypto -o build/test_r514_maps_$CC
 build/test_r514_maps_$CC "$BZT_3M" | tee verification/r514/maps-$CC.log
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r509_beyond_menu.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/{boot_stage2,controller_r3}.c -lcrypto -o build/test_r514_menu_$CC
 build/test_r514_menu_$CC "$BZT_3M" | tee verification/r514/menu-$CC.log
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r510_beyond_runtime.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/{native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3}.c build/${CC}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm -o build/test_r514_runtime_$CC
 build/test_r514_runtime_$CC "$BZT_3M" | tee verification/r514/runtime-regression-$CC.log
done

for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r514_beyond_window.c src/bzt/bzt_{map,native}.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r514_window_$CC
 build/test_r514_window_$CC "$BZT_3M" | tee verification/r514/window-$CC.log
done
