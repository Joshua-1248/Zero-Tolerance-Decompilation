# Zero Tolerance (Sega Genesis) — RE #8 R166 Smooth Presentation refinement

## Source provenance

The only source parent is the final **R165** handoff, SHA-256
`9f8cd830daf96a4465ac0532b3c8bb69fb1bd623eaf6cbf2a7c13f842a27d444`,
Git commit `4632568`, based directly on Claude's R164 `10ec04c`.
Neither the original gameplay code nor the R165 cheats, intro skipping,
knockback toggle, frontend or audio driver were replaced.

## Work completed

- **Late VBlank/presentation timestamp bug:** After an original game update takes
  host CPU time, the actual display timestamp is sampled again; it is no
  longer the stale timestamp captured *before* the 68000 advances. This
  avoids a systematic visual phase lag under heavy reconstruction work.
- **Presentation pacing:** Host sleep is bounded by the next real VBlank or
  presentation deadline, rather than always oversleeping with a fixed 1 ms
  delay. Catch-up rules and original 60 Hz VBlank semantics are untouched.
- **Redundant renderer work:** The original $B9A6 view scratch rendering is
  reused when the original loop-head snapshot AND quantized visual pose match
  the last rendered view. The tile/palette/sprite/HUD VDP composite is still
  rebuilt from the actual original VDP snapshot at every presentation.
- **Host upload:** The original 320x224 image is 2x scaled via direct RGB32
  rows when the X11 visual uses the standard XRGB8888 masks and the host/server
  byte orders match. Other pixel layouts retain the original XPutPixel path.
  There are no image filters or changes to original pixel values.
- **Safe interpolation:** Stop interpolating after gameplay goes stale and
  snap rather than blend across a large sudden change in camera height. The
  old angle-wrap and teleport safeguards remain.
- **New unit tests:** Host deadlines, sub-VBlank phase, signed/angle wrap,
  vertical teleport, native pixel upload, both GCC/Clang.

## Testing and limits

GCC and Clang full Linux native builds passed. ROM-free test suites passed in
both compilers for R166 presentation, R156 timing, R165 native cheats and
knockback, R159 modern controls and window sizing, R160 direct controls and
presentation enhancements, and R161 frame stability. Both host GUI
compilation/syntax checks passed.

The original renderer still uses the cartridge's 512 discrete facing angles
and 8.8 position words, so smooth presentation cannot recreate sub-angle
information the 68000 engine did not produce. Original sky, sprites, and HUD
animation also remain at their original update cadence.

**No claim of visually perfect interpolation:** No end-to-end retail-ROM X11
movement/turn stress test has been performed during this handoff. The user
must supply their own 2 MiB retail ROM for full gameplay testing. No ROM or
ROM-derived frame dumps are included in the release.

## Test commands

```sh
make -j2 all
make test-r166-smooth test-r156-timing test-r165-cheats
make test ROM=/private/path/to/original/retail_ROM
make test-r165-x11 ROM=/private/path/to/original/retail_ROM
```
