#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
python3 verification/r529/audit_cardinal.py "$ZT_ROM" "$BZT_3M"
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r529_cardinal.c -o build/test_r529_cardinal_$CC
 build/test_r529_cardinal_$CC "$ZT_ROM" "$BZT_3M"
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r529_bzt_cardinal.c src/bzt/bzt_{renderer_setup,render_leaves,map,native}.c src/original_c/screen_scale_entry_r62.c src/rom_discovery.c src/original_c/{controller_r3,boot_stage2}.c build/${CC}_native_view_r158_gen.o -lcrypto -o build/test_r529_bzt_cardinal_$CC
 build/test_r529_bzt_cardinal_$CC "$BZT_3M"
done
