# Zero Tolerance (Sega Genesis) — RE #6 R134

**State: source-backed native C development work, NOT a playable game.**
The 2 MiB 1994 retail ROM is not present and is not distributed here.

## New original-code reconstruction

- The recovered original 68000 `$D69E–$D71B` raster path is now connected end to end in **native C** by `src/native_raster_r59_column.[ch]`, bridging R131 top clipping (`$D69E–$D6C7`), R132 upper/lower dispatch (`$D6C8–$D71B`) and the recovered original `$4766–$48A6` byte-raster callback. This C implementation has no emulator, static recompiler or JIT.
- Callback provenance: the complete R91 ASM includes 80 `MOVE.B (A5)+,(A0)` / `ADDQ.W #4,A0` instruction pairs followed by `RTS`. They advance only A0/A5 (and condition flags), not D0/D3. The original `$D6E0`/`$D718` `MOVEM.L (SP)+,A0/A5` restores both addresses. This permits the exact upper-then-lower callback ordering without inventing unknown register effects.
- The caller supplies original-addressed source/destination memory windows (which may alias); the implementation checks both spans' bounds *before* either is copied. If a memory window is invalid, it returns an error with no partial mutation. This is a host safety guard absent from actual hardware.
- Output state is immediately before original `$D71C`. The saved D0/D5 at `$D69A`, their eventual restore at `$D722`, column advancement, frame scheduler, VDP integration, original actor logic and audio output are **not** executed or fabricated here.

## Verification actually performed

- Clean native GCC and Clang builds, stringent `-Wall -Wextra -Werror -pedantic`: **PASS**.
- R134 end-to-end native-only reference properties: **65,536 per compiler (131,072 total)**, including upper, lower, full-80-row clip, depth cull, shared/overlapping memory, and different address offsets.
- R134 invalid-input and full preflight rollback tests: **PASS** both compilers.
- Retained R130–R132 native-only tests: **691,318 cases** across GCC+Clang. Combined R130–R134: **822,390 ROM-free cases**. This is **not** original-ROM differential validation.
- GCC+Clang R134 tests using AddressSanitizer and UndefinedBehaviorSanitizer: **PASS**.
- Source-backed instruction audit of both R91 assembly fragments: **160/160 byte-copy instructions and RTS match**. Original `0x4622` table metadata: **81/81 entries match**.
- Original imported R91 C/header files: **34/34 unchanged, SHA-256 identical**.
- Existing R133 SHA-256 ROM-autodiscovery tests and CLI regressions: **PASS**; no filename requirement and `--rom` override unchanged.
- Both native executables continue to have **no linked Unicorn/MAME/BlastEm runtime**.

## Original-ROM differential: prepared, NOT executed

The new developer-only `tests/test_r59_integrated_original_68k.c` compares original-ROM 68000 execution from `$D69A` to `$D71C` against native C for register and destination-byte results, specifying **Unicorn M68000** explicitly. Both compilers pass strict syntax checking. Actual differential execution still requires the user's exact verified retail ROM and compatible Unicorn library. This harness is NOT linked into game binaries. All prior original-ROM test harnesses were preserved.

## Running

Build and ROM-free tests:

```
make clean
make -j8 all test-native-raster test-rom-discovery
```

Optional original-ROM comparison with private original ROM (do not package ROM):

```
make test-original-r134-column \
 ROM=/private/path/to/ZeroTolerance.rom \
 UNICORN_INCLUDE=/path/to/unicorn/include \
 UNICORN_LIBDIR=/path/to/unicorn/build
```

Original ROM expected SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Remaining blockers

A complete wall/first-person renderer, real original framebuffer/VDP integration, player firing/damage, actor population and AI, gameplay frame scheduler, and native music/SFX synthesis are all incomplete. The previously identified 22 indirect targets still lack verified original runtime witnesses. This narrow raster change does **not** turn the diagnostic X11 window into a playable game.
