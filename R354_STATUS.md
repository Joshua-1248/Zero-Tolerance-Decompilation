# R354 — bounded native gameplay loop (stack exhaustion)

User's new process report confirms SIGSEGV after 536 seconds, no runtime fault, no handler entry and no clean main return. The earlier report is a normal Escape exit. R346 in the later log is a stale revision label (15/25/30-cell zoom requires R347 or later); exact crashing revision is unknown. Last parked frame: VBlank 0xF7C6, selector 0x20, ticks 0x3B55, cheats 0x17 (no clipping off), last host phase 1. From the recovered save's tick 0x1D79, delta 7644. Peak RSS 93616 KiB (wait4 report); last periodic RSS sample 95100 kB. Native fault PC/thread unavailable, so exact user crash is not conclusively symbolized.

Confirmed independent defect: production R319-derived CPU object uses -O0 and -fno-inline. The five generated branch-to-$1442 labels call f_001442 recursively, leaving completed host call frames on the stack on every loop. Measured with the recovered retail save and identical native loop-head callback: GCC 265200 bytes and Clang 289680 bytes across 255 intervals (1040/1136 bytes per interval), state hash 8825795dfb7dd6ec in both. With the test process started under a 512 KiB default thread stack, both old binaries terminate with SIGSEGV (shell status 139) before 1024 heads. 7644 GCC iterations at the measured slope are about 7.58 MiB, consistent with exhaustion of an 8 MiB thread stack. This is compelling but not proof that the exact unsymbolized user fault had the same cause.

R354 derives a new disposable C translation from the existing R319 generated copy using tools/r354_bounded_loop.py. Five original tail branches request another iteration of a native bounded wrapper instead of making another host call. The wrapper resets a thread-local continuation flag at each iteration; a branch arriving from outside the wrapper enters it normally. Guest instructions, STEP calls, simulated cycle charges, CPU/guest stack, original source, inventory code and save serialization are unchanged. The source ROM translation itself is protected and unchanged. The production link target now selects the new derived CPU object, retaining the old object for differential testing. Main CLI, session and process revision strings are synchronized to R354 (GUI too). No stack-size increase or changed game pacing.

Validation: both production compilers built; 8192 real gameplay loop heads per compiler on the user's recovered save under a deliberately restricted 512 KiB default thread stack, zero measured stack span at all sampled heads, matching old first-256-head RAM/register/cycle/step checksum. No-clipping disabled. Both pass existing R331 lifecycle (original + expanded inventory; deterministic replay, floor/world transition, character death/successor, second save/load, return to original menu/fresh campaign), plus existing R353 live Xvfb save/zoom/smooth automap/controls regression. The exact reported physical-machine session has not been replayed; accelerated headless soak is not a guarantee against unrelated crash paths. The crash reporter still cannot guarantee a worker fault-time backtrace if a worker has no usable stack. Original ROM and user save/logs not included.

Reproduction (use your own retail ROM and previous save):

```
make -j2 all build/test_r354_stack_old_gcc build/test_r354_stack_old_clang build/test_r354_stack_new_gcc build/test_r354_stack_new_clang
# Expect old test to fail with SIGSEGV; deliberately reduce stack for regression only.
(ulimit -c 0; ulimit -s 512; ZT_AUDIO_DEVICE=null ./build/test_r354_stack_old_gcc '/path/Zero Tolerance.bin' /path/zt_quicksave.dat 1024)
(ulimit -c 0; ulimit -s 512; ZT_AUDIO_DEVICE=null ./build/test_r354_stack_new_gcc '/path/Zero Tolerance.bin' /path/zt_quicksave.dat 8192)
```

Repeat with `_clang`. Results in verification/r354; no need to alter stack limits for normal game use.
