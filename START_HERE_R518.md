# Zero Tolerance RE #18 R518

Fresh Linux GCC and Clang executables: `zt_pc` and `zt_pc_clang` at the archive root. Rebuild with `make -j2 all`. Original ROM required at runtime, no ROM included. Retail bot range/stockpile and multiplayer ground-level death camera revised. BZT cold path reaches `$D276`; BZT is not yet playable. See `R518_STATUS.md` and `verification/r518/`. For the focused tests set `ROM` to the verified retail ROM: `make test-r518-mp test-r518-death-mode ROM=/path/to/retail.bin`. Full BZT test script also requires `BZT_3M` and `ZT_ROM`.
