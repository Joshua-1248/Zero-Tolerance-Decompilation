# R506 — Beyond native startup and map loading

Base: R505. Two identified user-supplied prototypes, exact SHA-256 matching retained. Original Zero Tolerance production gameplay and reconstructed/generated files are unchanged. Beyond implementations are isolated in `beyond_zero_tolerance/source/`.

## Native reconstruction
- `bzt_startup.c/.h`: post-reset entry `$690` through the call boundary `$A1C`, stack-relative RAM clear `$BF2`, relocated seed/probe and VDP setup, link initialization `$1FF82` (3 MiB) / `$1A2F8` (June), bounded hardware waits, initial VBlank counters and gate. Does not execute reset prefix or 68000 audio initialization, nor the full interrupt body.
- `bzt_map.c/.h`: region pointer tables `$97198` / `$B9498`, load prefixes `$971A8` / `$B94A4`, full descriptor and packed-floor copying, auxiliary length records, reverse property lookup, layout-specific RAM destinations, floor selection and spawn search, camera/window offsets, 32x32 map copy suffix. Actor construction and translation remain separate.
- Region headers: 3 MiB four (8,6,9,10 floors; 47,456 cells); June three (8,6,10 floors; 37,354 cells). These are directly referenced map headers, not a claim that all floors are playable. Other ZMAP tags are not counted as referenced regions.
- Selector validates exact ROM identity and map headers; diagnostic displays region/floor totals on two lines. It intentionally does not start retail gameplay with a Beyond image. CLI returns 9 for recognized, validated but not yet playable Beyond.

## Verification (each compiler)
- Seven full 64 KiB region RAM comparisons; 57 floor selection RAM comparisons and 57 window RAM comparisons. 84,810 cells; 51 spawn markers, six original fallback selections. Seven malformed-header rollback checks.
- Four boot cases, four timeout cases, 32 VBlank prefix cases. Deterministic bus fixture with production VDP adapter, not an independent 68000 execution trace or cycle-exact whole-system boot.
- Map oracle derives offsets and immediate values directly from original ROM instruction operands, not implementation profile layout constants; native execution comparison remains outstanding.
- R505 backports: 65,536 controller comparisons, 100,000 RNG comparisons, 60,000 leaf comparisons, 76 VDP table words, 800 Z80 execution slices. Seven CLI cases and actual X11 selector/retail frontend test per compiler.
- Generated objects and both native Linux executables built from source this turn. Build and test logs: `verification/r506/`.

## Remaining
Full reset prefix, 68000 sound initialization and commands, native title/menu, actor setup, gameplay/rendering, multiplayer, full retail gameplay regressions, physical controller/audio tests. Beyond is not playable. Continue with audio initialization at `$7AC28` / `$6466A`, then the frontend entry `$DAE`; map-window actor setup is another priority. No ROM included.
