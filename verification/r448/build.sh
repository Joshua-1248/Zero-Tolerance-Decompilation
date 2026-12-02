#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r448/build.commands | bash >verification/r448/$cc-build.log 2>&1; echo $? >verification/r448/$cc-build.exit) & done
wait
