# Zero Tolerance (Sega Genesis) — RE #6 R135

**Manual original-M68000-to-native-C reconstruction. Not yet playable.**
The exact retail 2 MiB Sega Genesis cartridge ROM is not included.

## What R135 actually reconstructs

`src/native_raster_r59_scan.[ch]` now integrates the source-backed original
`$D61E..$D73E` raster column loop across **all clipped horizontal columns**,
using the previously recovered R129/R130/R131/R132/R134 native components.
It is a native-C address/memory operation, **not** a Genesis 68000 emulator,
static recompiler, ROM interpreter, new synthetic renderer, or game viewport.

The recovery maps the original work-RAM raster layout (A6=$FF8000):

| Original bus address | Length | Original use |
| --- | ---: | --- |
| `$FF3926..$FF6125` | 10,240 bytes | Interleaved byte-raster destination: 128 columns × 80 rows. Byte offset for (x,y): `80*(x&~3)+(x&3)+4*y`. |
| `$FF6126..$FF6225` | 256 bytes | 128 big-endian depth words indexed by the clipped x-coordinate. |
| `$FF6226..$FF62C5` | 160 bytes | Two 80-byte RAM source banks, chosen using the original x parity and the D68A/D68E bank-wrap rule. |
| `$0000D074..$0000D0C3` | 80 bytes | Original ROM-backed fill/texture source when `$FF119A` equals zero. ROM bytes are read exclusively from the caller's verified ROM, never bundled. |

The routine reads the clipped endpoints (`$FF0E64/$FF0E68`), source top
coordinates (`$FF0E66/$FF0E6A`), vertical factor (`$FF0E1A`) and source mode
(`$FF119A`) from original-addressed RAM; prepares original fixed-point slope;
reads the depth table as big-endian 16-bit words; draws upper and lower spans
in original callback order; restores A0/A5 per callback; applies original
D0/D5 column counters, D1/D2 stepping, A0 stride and A5 bank cycling; and
returns at the recovered `$D73E` RTS point without executing that RTS.

All 64 KiB work RAM is staged for all-or-nothing writes on invalid host inputs;
on success only the original raster destination bytes change. This is a host
buffer safety mechanism, not a claim of original M68000 instruction timing.
For clipped empty horizontal intervals, the original `$D670` early exit is
preserved, including the original incoming D2 and without reading ROM data.

## Verification performed (R135)

- Clean GCC and Clang Linux builds: PASS with `-Werror -pedantic`.
- **8,192 independent synthetic (ROM-free) full-scan reference cases per compiler, 16,384 total**: framebuffer bytes, initial/final D0–D6/A0/A3/A4/A5, source selection, depth rejection, upper/lower spans, clipping and source RAM bank alternation. Synthetic bytes are NOT the original cartridge.
- GCC and Clang ASan/UBSan on the R135 tests: PASS.
- 12 exact source-backed opcode mnemonics crosschecked against the separately recovered R91 ASM; 128×80 raster address bijection: PASS.
- Previous ROM-free R130–R134 tests: PASS (822,390 reported); R130–R135 combined **838,774** ROM-free cases/claims, not original-ROM differential validation.
- R133 SHA-256 ROM discovery tests: PASS (87 fixture assertions each compiler, eight CLI scenarios), with no regression to `--rom` override or binary-relative discovery.
- Recovered original R91 `.c`/`.h` files: 34/34 byte-identical.
- Native executables link no emulator library, Unicorn, BlastEm or MAME.

## ROM differential: syntax-checked only

`tests/test_r59_scan_original_68k.c` is a development-only, original-ROM
Motorola **M68000** differential harness. It compares the complete native
`$D61E..$D73E` scan with actual 68000 execution using user-supplied
SHA-256-verified original cartridge bytes, framebuffer contents and final
registers. Strict GCC and Clang syntax checks pass. **Execution was not
possible here without the retail cartridge ROM.** Its 256 planned comparisons
are NOT reported as passed.

Run on your own verified original ROM and built Unicorn library:

```
make test-original-r135-scan ROM=/private/ZeroTolerance.bin \
    UNICORN_INCLUDE=/tools/unicorn/include \
    UNICORN_LIBDIR=/tools/unicorn/build
```

Expected original retail SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## What is still missing

Original VDP presentation and palette conversion, full wall/first-person scene
composition, HUD, actor population/AI, weapon fire/damage, complete original
frame scheduler, and faithful Z80/YM2612/PSG/DAC sound. The 22 unobserved
indirect sites do not have new execution witnesses. This module is built into
both executables but **not invoked as an actual game viewport** because those
higher-level prerequisites remain unreconstructed. The current X11 window is
still a diagnostic inspector. Further steps require original-ROM traces to
validate fidelity before treating this as finished renderer behavior.
