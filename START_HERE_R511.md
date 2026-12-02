# RE #18 R511 — Start here

Rebuilt GCC and Clang PC executables at project root (see verification logs). R510 live Beyond menu remains unchanged; the new rendering helpers are compiled in but not yet called in gameplay. Supply your own ROMs. See `R511_STATUS.md` for scope and limitations and `START_HERE_R510.md` for usage.

Build: `make -j2 build/zt_pc build/zt_pc_clang`.
Test: `ZT_ROM='/path/to/Zero Tolerance.bin' bash verification/r511/run_tests.sh`. Set `BZT_3M` and `BZT_JUNE` to additionally verify both genuine prototype images.
