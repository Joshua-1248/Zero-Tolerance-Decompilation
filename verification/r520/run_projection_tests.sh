#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
mkdir -p build
python3 beyond_zero_tolerance/research/generate_r519_projection_reference.py "$ZT_ROM" "$BZT_3M" build/r519_projection_ref.c
for CC in gcc clang; do
 flags=(-O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc)
 "$CC" "${flags[@]}" tests/test_r520_shared_projection_entries.c tests/r520_retail_projection_entries_reference.c -o build/test_r520_shared_projection_entries_$CC
 build/test_r520_shared_projection_entries_$CC
 "$CC" "${flags[@]}" tests/test_r519_projection.c build/r519_projection_ref.c src/bzt/bzt_{renderer_setup,render_leaves,map,native}.c src/original_c/screen_scale_entry_r62.c src/rom_discovery.c src/original_c/{controller_r3,boot_stage2}.c -lcrypto build/${CC}_native_view_r158_gen.o -o build/test_r520_projection_$CC
 build/test_r520_projection_$CC
done
