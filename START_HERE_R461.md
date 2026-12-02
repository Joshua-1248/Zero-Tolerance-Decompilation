# R461
Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) with your externally supplied retail ROM. See R461_STATUS.md and verification/r461 for scope, results and limits. Both executables freshly compiled/linked using unchanged native objects. No ROM included.

To rebuild native objects, see verification/r458/preparation.commands, then run `bash verification/r461/build.commands`. Run `bash verification/r461/test.commands` and then `build/r461_hit_alert_owner_gcc` and `build/r461_hit_alert_owner_clang`. For the R460 regression, run `bash verification/r461/regression.commands` and both resulting `build/r461_reg460_*` executables. Test fixtures do not require the retail ROM.
