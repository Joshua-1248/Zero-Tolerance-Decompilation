#!/bin/bash
set -euo pipefail
ulimit -c 0
for cc in gcc clang; do
  for routine in lookup raster; do
    old=$(./build/test_r359_long_old_$cc "$routine" 128)
    new=$(./build/test_r359_long_new_$cc "$routine" 128)
    echo "$cc old $old"; echo "$cc new $new"
    [[ ${old% stack_span=*} == "${new% stack_span=*}" && $new == *'stack_span=0' ]]
    set +e
    (ulimit -s 512; ./build/test_r359_long_old_$cc "$routine" 65536) >/dev/null 2>&1
    status=$?
    set -e
    echo "$cc old $routine restricted stack exit=$status"
    [[ $status == 139 ]]
    long=$(ulimit -s 512; ./build/test_r359_long_new_$cc "$routine" 65536)
    echo "$cc new $long"
    [[ $long == *'stack_span=0' ]]
  done
done
