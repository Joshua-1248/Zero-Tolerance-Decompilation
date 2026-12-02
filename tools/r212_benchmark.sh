#!/bin/sh
# Run from project root. ROM-independent before/after regression and benchmark.
set -eu
cc=${CC:-gcc}
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT HUP INT TERM
for kind in vdp window; do
    "$cc" -O2 -Isrc -ffunction-sections -fdata-sections -c tests/reference/r212_preperf_$kind.c -o "$d/$kind.o"
    nm -g --defined-only "$d/$kind.o" | awk '{print $3,"old_"$3}' > "$d/$kind.syms"
    objcopy --redefine-syms="$d/$kind.syms" "$d/$kind.o"
done
"$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -ffunction-sections -fdata-sections tests/test_r212_performance.c src/native_menu_vdp.c src/native_window3d_r176.c "$d/vdp.o" "$d/window.o" -Wl,--gc-sections -lm -o "$d/bench"
"$d/bench"
