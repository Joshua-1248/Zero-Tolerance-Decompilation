# Zero Tolerance RE #6 R136 — Interactive original-motion staging

Base: RE #6 R135, original Motorola M68000 manually reconstructed C.

## Native-only integration introduced

1. `src/native_play_input.[ch]`: host keyboard-state to original bit field
   (up=0x01, down=0x02, left=0x04, right=0x08, modifier=0x40, jump=0x41).
   Does not fake weapon/cycle/action callback handling.
2. `zt_port_play`: X11 60 Hz movement loop, calling the existing ROM-dependent
   original R10+R11+R12 `zt_port_step_player_slice` on the original work RAM.
   On any negative result, it freezes and displays the failure instead of
   pretending to have a complete game tick.
3. `src/native_raster_present.[ch]`: original `$FF3926..$FF6125` interleaved
   `128 x 80` byte layout to row-major debug sample buffer. Does **not**
   synthesize original Genesis VDP colors/patterns or draw any missing scene.
4. Live display combines original map/position and original raster buffer
   with diagnostic grayscales, explicitly labeled *not playable*.
5. R133 ROM SHA-256 executable-directory autodetection and `--rom` preserved.

## Validation scope

- GCC + Clang strict native compilation: PASS.
- Full existing ROM-free R130–R135 native raster and ROM-discovery tests: PASS.
- New unpack/input tests: PASS on GCC and Clang, including exhaustive
  10,240-byte address permutation, invalid-length rejection, output canaries,
  all 64 local keyboard-command combinations and unmapped fire/cycle bits.
- ASan + UBSan new tests GCC + Clang: PASS.
- Synthetic virtual-X11 GUI smoke GCC + Clang: PASS with keypress, at least
  20 ticks, W keypress reception and WM_DELETE event. Also PASS
  under UBSan with both compilers. **This is a fake-memory UI test only.**
- Imported original R91 C/header sources: unchanged.
- Original retail-ROM test of interactive loop: **NOT RUN — ROM unavailable**.
- First-person game rendering: **NOT IMPLEMENTED**.

## Blocking work

- Real game startup/state and per-frame scheduler beyond R10–R12
- Composing original wall/actor scene into R59 buffer and VDP presentation
- Sprite and HUD rendering/palettes, active actors/enemies and AI
- Firing, damage, pickups, game completion, original audio synthesis
- 22 unresolved indirect original-execution witnesses

No static recompilation or emulator used as a native engine. No ROM in release.
