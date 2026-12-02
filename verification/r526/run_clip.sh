#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${ZT_ROM:?}" "${BZT_3M:?}"
mkdir -p build
python3 verification/r526/audit_clip.py "$ZT_ROM" "$BZT_3M"
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r526_shared_clip.c -o build/test_r526_clip_$CC
 build/test_r526_clip_$CC
done
