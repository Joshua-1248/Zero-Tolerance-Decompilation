#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r448/test.commands | bash >verification/r448/$cc-test-build.log 2>&1; rc=$?; echo $rc >verification/r448/$cc-test-build.exit; if [ "$rc" = 0 ]; then build/test_r448_transition_fade_$cc >verification/r448/$cc-test.log 2>&1; echo $? >verification/r448/$cc-test.exit; fi) & done
wait
