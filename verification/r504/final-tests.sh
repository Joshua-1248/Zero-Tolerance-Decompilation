#!/bin/bash
cc=$1
rom="$2"
for test in r504_random_bots r504_dm_choice r504_private_roster r498_roster_exhaustion; do
 python verification/r504/build.py "$cc" --test "$test" >"verification/r504/final-$test-$cc-build.log" 2>&1 || { echo build-failed >"verification/r504/final-$test-$cc.exit"; continue; }
 args=("$rom"); if [[ "$test" == r504_random_bots || "$test" == r504_dm_choice ]]; then args+=("/tmp/r504-$test-$cc.cfg"); fi
 timeout 240 "build/${test}_${cc}" "${args[@]}" >"verification/r504/final-$test-$cc.log" 2>&1
 echo $? >"verification/r504/final-$test-$cc.exit"
done
