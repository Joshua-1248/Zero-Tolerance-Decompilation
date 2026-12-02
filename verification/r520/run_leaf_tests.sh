#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
for CC in gcc clang; do
 flags=(-O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc -Isrc/bzt)
 for pair in '511 render' '512 engine'; do
  read -r rev kind <<< "$pair"
  "$CC" "${flags[@]}" tests/test_r${rev}_beyond_${kind}_leaves.c src/bzt/bzt_${kind}_leaves.c src/bzt/bzt_native.c src/bzt/bzt_map.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r${rev}_shared_${CC}
  build/test_r${rev}_shared_${CC} "$ZT_ROM" "$BZT_3M"
 done
 "$CC" "${flags[@]}" tests/test_r505_beyond.c tests/r505_retail_leaf_reference.c src/bzt/bzt_{backported,native,map}.c src/rom_discovery.c src/original_c/{controller_r3,boot_stage2}.c -lcrypto -o build/test_r505_shared_$CC
 build/test_r505_shared_$CC "$ZT_ROM" "$BZT_3M"
done
