#!/bin/bash
set -u
cc=$1
rom=$2
for test in r466_offfloor_reaction r467_offfloor_combat r442_objective r447_transition_journal r502_boss_scheduler r494_offfloor_rocket r494_corpse_receipts r494_ground_retry r499_fire_contact; do
  log=verification/r503/$test-$cc
  if python verification/r503/build.py "$cc" --test "$test" > "$log-build.log" 2>&1; then
    timeout 120 build/${test}_${cc} "$rom" > "$log.log" 2>&1
    echo $? > "$log.exit"
  else echo 125 > "$log.exit"; fi
done
