# R358 — bounded VDP word-copy and longword fill loops

Two of R357's 22 explicit-tail-flow SCCs are replaced with bounded host control flow: $000C0C/$000C0E (VDP word copy), $00BA00/$00BA0A (16 longwords per DBF iteration). Four original instruction bodies and four internal tail transfers. Original 68000 DBF counters, instruction order, flags, bus reads/writes and cycle charges retained. Reversible source check reconstructs the R357 generated source exactly. Static audit finds 20 remaining candidate groups; this does not cover all dynamic control flow or establish retail reachability of stack overflow. No original game source, save format, or enhancement behavior changed. Host revision labels updated.

Fixtures link actual generated CPU objects (both compilers), with synthetic IO callbacks. Test stops at the first post-loop instruction using the existing instruction budget, so its deliberate 0xDEAD stop is expected, not a runtime fault. At 128 iterations compare output values, addresses, checksum, guest registers, flags, steps and cycles. Then test the maximum unsigned DBF count (65,536 iterations) with 512 KiB host stack. Old versions intentionally fault; corrected versions are expected to complete with no measured stack growth. Synthetic bus sizes are stress inputs, not retail ROM data lengths.

Reproduce:
```
make -j3 all build/test_r358_old_gcc build/test_r358_new_gcc build/test_r358_old_clang build/test_r358_new_clang build/test_r358_soak_gcc build/test_r358_soak_clang
python3 tests/test_r358_tail_transform.py build/native_game_r357_hooks.c build/native_game_r358_hooks.c
python3 tools/r355_tail_cycle_audit.py build/native_game_r358_hooks.c
bash verification/r358/run_fixtures.sh
ZT_AUDIO_DEVICE=null ./build/test_r358_soak_gcc '/path/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null ./build/test_r358_soak_clang '/path/Zero Tolerance.bin'
```

## Verified results

Both compiler builds completed and report R358. Four restricted-stack R357 runs reproduced SIGSEGV (exit 139). R358 completed all four maximum-count tests with zero measured stack growth. At 128 iterations the GCC old copy/fill stack spans were 12192/51120 bytes; Clang 10160/49088 bytes. The four new spans were zero; all other printed fixture fields matched exactly. Retail ROM SHA-256 is correct; 2400 title, 1800 roster and 600 gameplay VBlanks matched R357 digests on both compilers. Both lifecycle suites passed in original and expanded inventory modes, including floor/world transition, succession, final death/menu/fresh campaign and Quicksave/Quickload. No fresh live X11 or physical hardware test in this pass. Original gameplay crash on the user's machine has not been independently confirmed resolved.

Source comparison against the 3787 inherited R357 archive files: 3780 byte-identical, seven changed (Makefile, README, three host revision-label files and two executables). New transform and tests added; generated source recreated by Makefile. ROM and private save files excluded.
