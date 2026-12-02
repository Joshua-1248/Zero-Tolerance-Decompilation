# Zero Tolerance (Sega Genesis) — RE #6 R130 native-C continuation

**Development code. Not a playable PC game. No ROM included.**

R130 continues the RE #5 R129 manually reconstructed native C worktree.
The original retail Genesis 68000/Z80 program remains the behavior reference.
Emulation, static recompilation, and generated 68000 instruction dispatch do
not constitute the final game engine.

## Added: vertical raster texture-step preparation (original `$D674..$D699`)

- `src/native_raster_r59_slope.[ch]` is a direct, bounded C translation of
  the original recovered 68000 assembly block following R129's original column
  preparation at `$D61E..$D673`.
- It computes texture start `D2` and signed vertical increment `D1` using
  the original 16-bit sign extension, 8-bit fixed-point shift, signed word
  division and subsequent `EXT.L`. Division overflow preserves the original
  dividend (then the low word is sign-extended), rather than saturating or
  allowing undefined host-language overflow. A zero divisor is rejected
  because the original would raise a 68000 exception.
- It preserves the `SUBA.W #160` / `CMPA.L #$FF6226` / conditional `ADDA.W
  #160` texture-pointer behavior, including the exceptional `$FF62C6` A5.
- The module is linked into GCC and Clang native development builds but is
  **not yet connected to a playable first-person wall drawing loop**.
  No invented actor or VDP callback is substituted.

## Testing performed here

- Clean GCC and Clang `make all`: PASS.
- ROM-free `make test-native-raster`: 65,671 cases **per compiler**, 131,342
  runs combined, including mode-to-math handoff, signed endpoint boundaries,
  overflow cases, zero-divisor rejection, and A5 pointer special case.
  **These are C structural/property tests, not original-ROM differential
  cases.**
- AddressSanitizer + UndefinedBehaviorSanitizer for this new source with both
  compilers: PASS (same 65,671 property cases per compiler).
- The new optional `test_r59_slope_original_68k.c` **compiles in syntax-only
  mode with real Unicorn 2.x headers** on GCC and Clang. Its complete
  original-ROM differential run is **NOT yet performed**: the original user's
  private retail ROM was not available in this runtime.
- All 34 imported RE #4 R91 `original_c/*` C and header files remain exactly
  byte-identical to their corresponding R91 originals.

To rerun ROM-free checks:

```sh
make clean all test-native-raster
```

To run the original-instruction differential tests once your exact ROM and
Unicorn 2.x library are available:

```sh
make test-original-unicorn \
  ROM=/private/path/to/ZeroTolerance.rom \
  UNICORN_INCLUDE=/local/unicorn/include \
  UNICORN_LIBDIR=/local/unicorn/build
```

The original ROM must have SHA-256
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Still missing for a playable release

The remainder of the first-person renderer and VDP draw path, callbacks,
world scheduler, actors and AI, firing/damage, and native Z80/YM2612/PSG
sound synthesis. The 22 original indirect-control sites still lack verified
real-game execution witnesses. R129's prior 51,352 original-ROM differential
cases were not rerun here and are *not* part of the R130 test count.

No emulator runtime, original ROM bytes, or third-party tool bundles are
included in this native package.
