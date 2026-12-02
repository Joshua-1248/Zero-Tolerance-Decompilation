#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
mkdir -p build
python3 verification/r524/audit_dispatch.py "$ZT_ROM" "$BZT_3M" > build/r524-dispatch-audit.json
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r524_shared_dispatch.c -o build/test_r524_dispatch_$CC
 build/test_r524_dispatch_$CC "$ZT_ROM" "$BZT_3M"
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r524_close_spans.c src/bzt/bzt_{renderer_setup,render_leaves,map,native}.c src/original_c/screen_scale_entry_r62.c src/rom_discovery.c src/original_c/{controller_r3,boot_stage2}.c build/${CC}_native_view_r158_gen.o -lcrypto -o build/test_r524_close_$CC
 build/test_r524_close_$CC "$BZT_3M"
done
