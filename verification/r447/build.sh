#!/bin/bash
for cc in gcc clang; do (grep "^$cc " verification/r447/build.commands | bash >verification/r447/$cc-build.log 2>&1; echo $? >verification/r447/$cc-build.exit) & done
wait
