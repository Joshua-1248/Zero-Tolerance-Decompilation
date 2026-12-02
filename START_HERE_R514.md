# RE #18 R514 — Start here

Fresh Linux GCC `zt_pc` and Clang `zt_pc_clang` at the root. Use your own ROMs: `./zt_pc --campaign beyond --rom '/path/to/Beyond Zero Tolerance (Prototype).bin' --gui`. July prototype native Options, character selection and cold single-player initialization through `$1362` (starting equipment call) work. BZT is not yet playable. June and Underground not expanded. See `R514_STATUS.md` and `verification/r514/` for exact test limits.

Build: `make -j2 build/zt_pc build/zt_pc_clang`.
Test: `ZT_ROM='/path/to/Zero Tolerance.bin' BZT_3M='/path/to/Beyond Zero Tolerance (Prototype).bin' bash verification/r514/run_tests.sh`.
