# Zero Tolerance — RE #8, R183: shared Genesis blank-scanline sprite timing

## Provenance / scope

Direct parent: **R182 `66c296f`**. This revision corrects the original Mode-5 display-disabled sprite timing in `src/native_menu_vdp.c` and removes a redundant workaround in the playable host adapter (`src/native_game_r158.c`). It adds a focused standalone regression and updates the legacy R174 sprite-status fixture to use the newly accurate state transition. The recovered original R91 C files and the generated original 68000/Z80 game code are **not changed**. All R176 Window-Resolution 3D, Smooth Presentation, cheats, audio and controls stay intact.

## What was incorrect

The playable R178 CPU raster path manually advanced `sprite_next_line` when display enable was off. The shared VDP sprite scanner itself returned without advancing the scan cursor. Standalone callers could therefore re-enable the display and erroneously re-evaluate earlier blank scanlines using newer VRAM/SAT content, creating retrospective sprite collision or overflow status events.

## R183 correction

`zt_native_menu_vdp_scan_sprites` now clamps to the active height, checks monotonic scan progression, and consumes blanked scanlines by moving `sprite_next_line` to the requested position while suppressing new sprite collision/overflow events. Existing sticky flags are preserved. The CPU-timed gameplay adapter calls the shared scanner directly; no separate blank-display workaround remains. Frame/VBlank cursor reset still occurs in the normal VDP VBlank event.

A previous R174 fixture assumed that a blanked scanner left the position unchanged; it now asserts the hardware-consistent behavior instead. The other R174 sprite collision, priority, overflow and status-clear scenarios remain intact.

## Verification

- New R183 standalone test: **PASS GCC/Clang**, disabled interval, same-frame resume, no rewind, no duplicate events, preserved sticky status, H32/H40 overflow, 240-line VBlank reset.
- Updated R174 sprite tests: **PASS GCC/Clang**.
- New R183 standalone test under GCC/Clang AddressSanitizer + UndefinedBehaviorSanitizer: **PASS**.
- Complete new GCC/Clang executables: **PASS** (native host sources recompiled and linked against source-verified identical generated 68000/Z80 objects from R180; generated `.c` SHA-256 files match R182 byte-for-byte).
- ROM-independent VDP/command/scroll tests R167, R168, R169, R170, R171, R172, R173, R174, R175, R179, R180, R181 and R182: **PASS GCC/Clang**.
- Playable original 68000 I/O integration R174, CPU raster R177, CPU-timed sprite R178, SAT write/DMA R181: **PASS GCC/Clang**.
- Audio-chip R164, cheat/knockback R165, smooth presentation R166, Window-Resolution 3D R176: **PASS GCC/Clang**.
- Original ROM-dependent lifecycle, gameplay, and intro tests: **NOT RUN** (private retail ROM not available).

## Deliberate limitations

This corrects the common scanline state-transition rule; it does **not** implement pixel-clock-accurate sprite fetch timing, a timed VDP FIFO, DMA bus stalls, or the unverified original CPU level-4 handler. No retail-ROM differential is claimed and no cartridge bytes are distributed.

## Useful test targets

```sh
make -j2 all
make -j2 test-r183-blank test-r174-sprite test-r178-sprite
# Further ROM-independent VDP regressions:
make -j2 test-r179-sat test-r180-display test-r181-sat test-r182-hscroll
# ROM-backed validation requires the user's original retail dump:
make test ROM=/private/path/to/ZeroTolerance.rom
```

Reference behavior: Genesis Plus GX `core/system.c` and `core/vdp_render.c` blank-display scanline processing, separate from the Master System/SMS mode where sprite preprocessing can continue even with the display off.
