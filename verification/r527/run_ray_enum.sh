#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
mkdir -p build
python3 verification/r526/audit_ray_loop.py "$ZT_ROM" "$BZT_3M"
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r527_ray_enum.c -o build/test_r527_ray_enum_$CC
 build/test_r527_ray_enum_$CC "$ZT_ROM" "$BZT_3M"
done
