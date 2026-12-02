#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
for cc in gcc clang; do
  for flags in '-O2' '-O1 -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie'; do
    echo "$cc $flags"
    $cc -std=c11 -Wall -Wextra -Werror -pedantic $flags -Isrc/inventory src/inventory/zt_inventory_adapter.c src/inventory/zt_inventory_scroll.c src/inventory/zt_passive_route.c tests/inventory/test_adapter.c -o "$d/test"
    "$d/test"
  done
done
