#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
for CC in gcc clang; do
 for TEST in setup pointers; do
  "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r523_shared_${TEST}.c -o build/test_r523_shared_${TEST}_$CC
  build/test_r523_shared_${TEST}_$CC
 done
done
