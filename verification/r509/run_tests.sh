#!/usr/bin/env bash
set -euo pipefail
: "${BZT_3M:?}" "${BZT_JUNE:?}"
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r509_beyond_menu.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c -lcrypto -o build/test_r509_menu_$CC
 build/test_r509_menu_$CC "$BZT_3M" "$BZT_JUNE" | tee verification/r509/menu-$CC.log
done
