#!/bin/bash
set -eu
ulimit -c 0
for cc in gcc clang; do
 for mode in copy fill; do
  old=$(./build/test_r358_old_$cc "$mode" 128); new=$(./build/test_r358_new_$cc "$mode" 128)
  echo "$cc old $old"; echo "$cc new $new"
  test "${old% stack_span=*}" = "${new% stack_span=*}"
  test "${old##*stack_span=}" -gt 0; test "${new##*stack_span=}" = 0
  rc=0; (ulimit -s 512; ./build/test_r358_old_$cc "$mode" 65536) || rc=$?
  echo "$cc old $mode restricted stack exit=$rc"; test "$rc" = 139
  full=$(ulimit -s 512; ./build/test_r358_new_$cc "$mode" 65536)
  echo "$cc new $full"; test "${full##*stack_span=}" = 0
 done
done
