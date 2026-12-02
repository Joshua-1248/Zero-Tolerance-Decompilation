# Zero Tolerance (Sega Genesis) — RE #6 R131 native-C continuation

**Source-backed development code; NOT a playable game.** No ROM or proprietary cartridge data is included.

This revision continues the R130 manual Motorola 68000-to-native-C reconstruction. The native executable does NOT run a 68000 interpreter, an emulator, or generated static recompiled code. The original retail Genesis ROM/decoded assembly is solely the behavior reference, and runtime game parity is NOT established.

## Original renderer fragments recovered this revision

1. **`$D69A..$D6C7`: upper-span projection/early branch planning.**
   `src/native_raster_r59_span.[ch]` computes the original 68000 signed `ASR.L`, unsigned depth compare against `(A4)+`, signed `MULS.W`, arithmetic `ASR.L #6`, wrapping 16-bit midpoint arithmetic, top-height clipping at 80, and exact next-control-point (`$D71C`, `$D6E4`, or `$D6C8`). The table offset is derived from the **known** subsequent `$D6CC..$D6D2` instructions, not from any fabricated callback. The function does NOT update the original 68000 stack or call a drawing routine.
2. **`$D71C..$D73D`: original column advance/loop termination.**
   `src/native_raster_r59_advance.[ch]` reproduces 16-bit signed `ADDA.W D6,A5`, `ADDA.W #320,A0`, 32-bit wrapping `ADD.L D1,D2`, 16-bit counter/sub-branch behavior, the 4-pixel stepping rollover and `D5.W` next-column/RTS decision. It assumes the original `$D722` MOVEM stack-restore has provided the saved original D0/D5; it does NOT model the stack or execute RTS.
3. Both source files are **compiled and linked into the existing GCC/Clang development binaries**. They are not yet integrated into a full first-person frame renderer, because the intervening original drawing callbacks, memory writes, VDP behavior and call-stack integration remain incomplete. Existing source/structure and runtime path are preserved.

## Tests actually performed in this work session

- Clean GCC and Clang `make all`: **PASS**.
- `make test-native-raster`: **PASS** — per compiler, 68,280 R131 top-span cases, 68,280 R131 loop-advance cases, plus 65,671 retained R130 slope cases. Across both compilers: **404,462** ROM-independent structural/property test cases; none are original-ROM comparisons.
- GCC and Clang **ASan + UBSan** for new R131 functions: **PASS** on the same 68,280+68,280 cases per compiler.
- Original-ROM Unicorn 2.x reference harness `tests/test_r59_continuation_original_68k.c`: **strict syntax compile PASS** for both GCC and Clang with the Unicorn 2.x headers; actual original-ROM differential cases **NOT RUN**, because the original retail ROM is not present. The harness stops before original callback execution and compares top/loop exit registers, PCs and stack effects.
- **34/34** imported original R91 C/header files byte-for-byte identical to R91 reference files.

## To build/test on Linux

```
make clean all test-native-raster
```

To compare with the user-provided exact **2 MiB** original retail ROM, configure Unicorn 2.x reference headers and library:

```
make test-original-unicorn \
 ROM=/private/path/to/your/original/ZeroTolerance.rom \
 UNICORN_INCLUDE=/path/to/unicorn/include \
 UNICORN_LIBDIR=/path/to/unicorn/build
```

The accepted original ROM SHA-256 is `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Original-ROM tests also include existing recovered modules and may take longer; emulation is for differential **tests only**, never the final native engine.

## Remaining original-game parity work

The full upper/lower span callback logic `$D6C8..$D71B`, original `$4622` dispatch table and raster callbacks, drawing/VDP integration, actor population/AI, game scheduler, firing/damage, and native Z80/YM2612/PSG audio remain incomplete. The 22 original indirect-control sites still lack verified real-execution witnesses. No arbitrary callback, invented renderer, or fake playable engine was substituted.
