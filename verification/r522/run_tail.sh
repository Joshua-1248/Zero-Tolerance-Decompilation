#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
for CC in gcc clang; do
 "$CC" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r522_shared_span.c -o build/test_r522_shared_span_$CC
 build/test_r522_shared_span_$CC
done
