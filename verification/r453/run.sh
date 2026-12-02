#!/bin/bash
p=verification/r453
for kind in build test regression; do
  while IFS= read -r cmd; do
    [ -n "$cmd" ] || continue
    cc=${cmd%% *}
    ( bash -c "$cmd" > "$p/$cc-$kind-build.log" 2>&1; status=$?; echo "$status" > "$p/$cc-$kind-build.exit"; if [ "$status" = 0 ] && [ "$kind" != build ]; then exe=$(printf '%s\n' "$cmd" | sed 's/.* -o //'); "$exe" > "$p/$cc-$kind.log" 2>&1; echo $? > "$p/$cc-$kind.exit"; fi ) &
  done < "$p/$kind.commands"
  wait
done
