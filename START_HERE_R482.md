# Zero Tolerance RE #17 R482

Launch `./zt_pc` (GCC) or `./zt_pc_clang` (Clang) with your own retail ROM. R482 reduces redundant texture/stripe sampling in the high-resolution wall pass without changing pixels. R481's shared multiplayer wall helper remains active; `ZT_MP_SERIAL=1` disables MP composition threading for comparison. See `R482_STATUS.md` and `verification/r482/` for measured results, tests and limitations. ROM excluded.
