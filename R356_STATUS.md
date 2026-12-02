# R356 — bounded frontend tail-flow group

R355 audit identified 25 candidate explicit tail-flow cycles. R356 removes the host recursion in the 23-entry frontend group ($0976, $0A00/$0A04, and associated menu/campaign branches). The generated R354 CPU copy is transformed by tools/r356_frontend_tail.py: 32 explicit internal tail transfers become local gotos inside a shared routine. Entry wrappers remain callable, including exported $0976. Real guest JSR/BSR/RTS, register changes, STEP and cycles remain unchanged. No original source or save format change. A reversible comparison reconstructs the entire R354 source exactly. R354 gameplay wrapper and R355 crash diagnostics remain intact. Static audit now lists 24 other candidate groups; it does not establish reachability or prove that every remaining cycle leaks, nor that all possible stack-growth paths are eliminated.

Controlled regression of the actual linked CPU entry $0A00: keep VDP status bit 1 set via a test-only read callback, inject a stop fault at the final requested read. 128 polls: R355 GCC 12192 bytes growth, Clang 10160; R356 zero span in both; same 384 steps, 4360 cycles, D0=2, fault PC $09FA. Old binaries SIGSEGV under 512 KiB ordinary stack at 100000 requested polls; both new binaries complete 100000 polls (300000 steps, 3400008 cycles), zero span, same test-stop semantics. The test asserts the additional eight cycles charged by STEP before checking the injected fault. Initial assertion omitted that final charge; corrected and rerun. This reproduces a real stack-growth defect under controlled VDP-busy conditions, not a claim that normal retail VDP polling remains busy that long or that this caused the user's prior gameplay crash.

Retail ROM differential: identical RAM, VRAM, CRAM, VDP register, CPU register, cycle, step, IRQ PC and tick rolling checksums for 2400 frontend idle VBlanks, 1800 roster idle VBlanks and 600 gameplay VBlanks, plus input-driven transitions. All four old/new compiler runs agree. Existing lifecycle tests pass both original and expanded inventories: deterministic replay, floor/world progression, death/successor, second quicksave/quickload, final death/menu/fresh campaign. Both production binaries build and report R356. Exact original ROM SHA256 checked; no ROM or private save is packaged. Test conditions are accelerated headless or virtual X11 and null audio, not physical display/hardware.

Reproduce with GCC and Clang:
```
make -j2 all build/test_r356_lifecycle_gcc build/test_r356_lifecycle_clang
python3 tests/test_r356_frontend_transform.py build/native_game_r354_hooks.c build/native_game_r356_hooks.c
make -j2 build/test_r356_poll_old_gcc build/test_r356_poll_new_gcc build/test_r356_poll_old_clang build/test_r356_poll_new_clang
# Old intentionally faults; do not use a reduced stack for normal gameplay.
(ulimit -c 0; ulimit -s 512; ./build/test_r356_poll_old_gcc 100000)
(ulimit -c 0; ulimit -s 512; ./build/test_r356_poll_new_gcc 100000)
make -j2 build/test_r356_soak_old_gcc build/test_r356_soak_new_gcc build/test_r356_soak_old_clang build/test_r356_soak_new_clang
ZT_AUDIO_DEVICE=null ./build/test_r356_soak_new_gcc '/path/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null ./build/test_r356_lifecycle_gcc '/path/Zero Tolerance.bin'
```
Repeat for the other compiler. Logs and remaining static candidates in verification/r356.

Live production X11 regression: both builds passed all five zoom levels, Smooth Automap toggle/movement, F12 rebinding and clean shutdown; recovered save byte-identical.
