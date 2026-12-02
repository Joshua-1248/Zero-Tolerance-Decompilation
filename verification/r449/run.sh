#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r449/test.commands | bash >verification/r449/$cc-test-build.log 2>&1; rc=$?; echo $rc >verification/r449/$cc-test-build.exit; if [ $rc = 0 ]; then build/test_r449_campaign_inventory_$cc >verification/r449/$cc-test.log 2>&1; echo $? >verification/r449/$cc-test.exit; fi) & (grep "^$cc " verification/r449/build.commands | bash >verification/r449/$cc-build.log 2>&1; echo $? >verification/r449/$cc-build.exit) & done
wait
