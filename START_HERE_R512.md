# RE #18 R512 — Start here

See `R512_STATUS.md` for scope, testing and blockers. Fresh GCC and Clang Linux executables are at project root. Beyond native main menu remains the R510 implementation; R511 and R512 helpers are linked but not yet connected to gameplay. Use your own ROMs. Underground integration is deferred.

Build: `make -j2 build/zt_pc build/zt_pc_clang`.
Test: `ZT_ROM='/path/to/Zero Tolerance.bin' bash verification/r512/run_tests.sh`. Set both BZT_3M and BZT_JUNE for actual-ROM checks.
