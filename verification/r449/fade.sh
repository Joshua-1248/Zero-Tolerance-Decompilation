#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r449/fade.commands | bash >verification/r449/$cc-fade-build.log 2>&1; rc=$?; echo $rc >verification/r449/$cc-fade-build.exit; if [ $rc = 0 ]; then build/test_r449_regression_fade_$cc >verification/r449/$cc-fade.log 2>&1; echo $? >verification/r449/$cc-fade.exit; fi) & done
wait
