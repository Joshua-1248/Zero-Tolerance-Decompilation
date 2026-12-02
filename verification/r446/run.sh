#!/bin/bash
for cc in gcc clang; do
 (grep "^$cc " verification/r446/test.commands | bash >verification/r446/$cc-test-build.log 2>&1; rc=$?; echo "$rc" >verification/r446/$cc-test-build.exit; if [ "$rc" = 0 ]; then build/test_r446_transition_$cc >verification/r446/$cc-test.log 2>&1; echo $? >verification/r446/$cc-test.exit; fi) &
 (grep "^$cc " verification/r446/build.commands | bash >verification/r446/$cc-build.log 2>&1; echo $? >verification/r446/$cc-build.exit) &
done
wait
