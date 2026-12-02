#!/bin/bash
set -u
for pair in 'test test_r445_floor_order' 'floor-regression test_r444_floor_objective' 'lift-regression test_r443_lift_objective'; do
 read -r kind target <<< "$pair"
 for cc in gcc clang; do
  (grep "^$cc " "verification/r445/$kind.commands" | bash >"verification/r445/$cc-$kind-build.log" 2>&1; rc=$?; echo "$rc" >"verification/r445/$cc-$kind-build.exit"; if [ "$rc" = 0 ]; then "build/${target}_$cc" >"verification/r445/$cc-$kind.log" 2>&1; echo $? >"verification/r445/$cc-$kind.exit"; fi) &
 done
 wait
done
