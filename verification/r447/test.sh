#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r447/test.commands | bash >verification/r447/$cc-test-build.log 2>&1; rc=$?; echo $rc >verification/r447/$cc-test-build.exit; if [ "$rc" = 0 ]; then build/test_r447_transition_journal_$cc >verification/r447/$cc-test.log 2>&1; echo $? >verification/r447/$cc-test.exit; fi) & done
wait
