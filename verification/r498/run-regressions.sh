#!/bin/sh
set -eu
cc=$1; rom=$2
for test in r498_native_successor r498_mp_successor r498_successor_producer r498_roster_exhaustion r495_mp_region r496_mp_end r494_live_weapons r494_corpse_receipts r494_ground_retry r487_mp_inventory; do
 python3 verification/r498/build.py "$cc" --test "$test" >"verification/r498/final-$test-$cc-build.log" 2>&1
 "build/${test}_${cc}" "$rom" >"verification/r498/final-$test-$cc.log" 2>&1
 echo "$test PASS"
done
