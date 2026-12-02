#!/bin/bash
for cc in gcc clang; do for t in r446_transition r445_floor_order; do (
 grep "^$cc .*tests/test_$t.c " verification/r447/regression.commands | bash >verification/r447/$cc-$t-build.log 2>&1; rc=$?; echo $rc >verification/r447/$cc-$t-build.exit; if [ "$rc" = 0 ]; then build/test_${t}_$cc >verification/r447/$cc-$t.log 2>&1; echo $? >verification/r447/$cc-$t.exit; fi
) & done; done
wait
