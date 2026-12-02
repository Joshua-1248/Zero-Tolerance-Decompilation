#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
mkdir -p build
python3 verification/r530/audit_postray.py "$ZT_ROM" "$BZT_3M"
for cc in gcc clang; do
 "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r530_postray.c -o build/test_r530_postray_$cc
 build/test_r530_postray_$cc "$ZT_ROM" "$BZT_3M"
done
