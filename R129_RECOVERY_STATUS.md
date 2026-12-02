# Zero Tolerance RE #5 — R129 native renderer and exact-M68000 differential verification

**This is not a playable game.** The available Linux worktree is the source-backed R128 recovery branch. Do not mistake a development target for the original first-person gameplay or treat seeded isolated Unicorn tests as legitimate real-game execution traces. No binary ROM file belongs in this source.

## Native C implementation added

- `src/native_raster_r65.[ch]`: hand-translation of the 44 original `MOVE.B (A5)+,(A0)` / `ADDQ.W #4,A0` pairs at retail `0x004766..0x004815`. 44 source bytes copied in original order to destination offsets `0,4,...,172`; A0 advances by 176 and A5 by 44 in the original. The native function validates source/destination spans and preserves overlaps without memcpy. This does **not** draw a wall on its own.
- `src/native_raster_r59_math.[ch]`: hand-translation of the renderer column preparation at `0x00D61E..0x00D673`: reads original FF119A mode and FF0E64/FF0E68 clipping state; prepares A0, A4, A5 and D0/D1/D5/D6 using 68000 word/long semantics, preserving register upper halves and branch decision for zero/negative column widths. The original R59 hardware synchronization stage at D60A..D61D is *not* reconstructed.
- Imported original `raster_clip_r59.c/.h` **byte-for-byte** from R91 into `original_c/` and linked the original recovered C module into both compiler builds. `34/34` copied original recovered C/header files match the R91 originals (no original file modifications).

## Original 68000 vs manually reconstructed C tests (reference-only)

All differential tests load the user's **externally supplied exact retail** 2 MiB ROM and verify SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Tests use Unicorn 2.1.4 with CPU explicitly set to **M68000** (the default ColdFire model is incorrect for Genesis). The actual native game has **no Unicorn dependency**.

| Original ROM code | Cases per compiler | What is compared |
| --- | ---: | --- |
| R59 `D5CE..D609` signed raster clipping | 3,076 | Five result paths and complete 64 KiB work RAM, including partial writes on RTS. |
| R59 `D61E..D673` column math | 16,384 | Original data/address registers, branch/stack outcome, complete 64 KiB RAM. |
| R65 `4766..4815` raster scatter | 4,096 | 44 ordered writes, final A0/A5, entire 64 KiB RAM; overlapping buffers. |
| R24 `1125E..11284`, `11C02..11C1A` inventory selection | 2,120 | All 120 five-slot permutations, original sound ID, all changed/unchanged 64 KiB RAM, call-stack effects. |

GCC and Clang both pass each row: **51,352 differential cases combined**.

**Scope note:** The R24 comparison deliberately stubs only its separate original sound call at `0xD760` with a return; it tests the original caller and inventory logic, not the sound routine. These isolated tests do not establish that renderer paths execute in unmodified real gameplay. They do not constitute coverage of the 22 outstanding indirect-call sites.

## Existing regression and safety

- `make clean`, `make all`, `make test ROM=/private/ZeroTolerance.rom` pass with GCC and Clang. Includes all 48 ROM map tests, 47 transitions, movement/collision, tile interactions, weapon-selection and Z80 queue regressions.
- GCC/Clang AddressSanitizer + UndefinedBehaviorSanitizer runs pass on all four R59 clipping, R59 column math, R65 scatter and R24 item-selection differential harnesses (eight compiler/test combinations).
- All imported original R91 C/H files unchanged.
- Version control initialized in this native development worktree to preserve the R128 baseline separately from R129.

To run optional original-instruction reference tests (requires externally built Unicorn library):

```
make test-original-unicorn \
  ROM=/private/path/to/original/ZeroTolerance.rom \
  UNICORN_INCLUDE=/local/unicorn/include \
  UNICORN_LIBDIR=/local/unicorn/build
```

No original ROM is bundled. The partially recovered first-person drawing loop beyond these fragments, actor scheduling/AI, weapon firing/damage, full main loop, and actual Genesis FM/PSG/DAC sound output remain unfinished. **Do not ship current `zt_pc`/`zt_pc_clang` as playable.**
