# Zero Tolerance — RE #8 R176: Live Window-Resolution 3D (experimental original-ROM-textured walls)

## Provenance and scope

Direct parent: **R175 `eb1d852`**. R176 connects the existing R162 independent-resolution original-ROM wall renderer to the actual X11 gameplay presentation, with a new opt-in and persisted F12 setting. This is a **playable experimental wall-enhancement pass**, NOT full original renderer parity or high-resolution sprite reconstruction.

All original `original_c/` R91 recovered code, generated original 68000/Z80 source, CPU state changes, gameplay timing, original VDP paths, audio, controls and cheats remain unchanged. Both Linux binaries are rebuilt.

## What works

1. **Real host-resolution wall sampling**: `src/native_window3d_r176.{c,h}` performs independent per-host-column geometry rays and ROM-textured per-host-pixel vertical sampling via the validated R162 world/texture decoder. There is no upscaling of the original 128×80 raster for the newly drawn wall pixels.
2. **Live viewport compositing**: the host X11 path draws only within the original game viewport (320×224 native coordinates, view rectangle 32,53 to 287,132), mapped to the current letterboxed window. Unaltered original Genesis VDP content supplies sky, floors/ceilings, HUD, enemies, weapons and any unmatched foreground pixels.
3. **Conservative original-view guard**: renders a reference wall pass at the original visible viewport's 256×80 pixels. A host-resolution wall texel replaces the original frame only when the reference wall pixel is opaque and agrees with the original VDP pixel within a limited palette-variance threshold. Mismatches remain original. This guards against overwriting unrelated sprites/foreground pixels; it does not implement exact actor depth or guarantee every same-color sprite pixel is preserved.
4. **Original-game checks**: only active when original 68000 gameplay is running, a valid loop-head snapshot exists, and original VDP VRAM contains its current 10,240-byte 3D raster. Invalid map, ROM/CRAM, camera or framebuffer state returns to the exact R175 image instead of inventing scene contents.
5. **F12 / Enhancements option**: `Window-Resolution 3D (experimental walls): On/Off`. Defaults **Off** and persists as `window_resolution_3d=0/1` in `zt_enhancements.cfg`. Existing config files remain readable. Smooth Presentation is supported at the interpolated pose.
6. **Cached at high refresh**: caches the high-resolution overlay by viewport size, game pass, camera pose, CRAM, and original viewport pixel content. It does not run a new raycast on every PC presentation frame with an identical scene.

## Verification performed

- Fresh full native Linux **GCC and Clang builds: PASS**.
- **R176 GCC and Clang deterministic tests: PASS**, 512×320 scene with independent ROM-texture samples (21,882 differences from naïve nearest-neighbor reference), 29,176 guarded replacements, 8 protected original simulated foreground pixels; original frame not modified; invalid geometry fails safely; 1645×514 output (approximate 2560×1440 fitted 3D rectangle) is covered.
- R176 GCC and Clang **AddressSanitizer + UndefinedBehaviorSanitizer: PASS** (512×320 scene; pre-expansion sanitizer pass).
- Native **R165–R175 ROM-independent regression suite: PASS** for controls/enhancements, cheats, smooth presentation, Genesis Window/SH/DMA/control/data/status/HV/sprites/H-INT, original menu and audio-chip model.
- **R169–R175 original-game 68000 I/O integration tests: PASS** under both compilers.
- **No live ROM-backed in-game visual comparison** is available in this work session; an original retail ROM is not packaged and no claim is made about flawless in-game visual parity or performance on the user's monitor.

## What is NOT finished

- R162's collision-table DDA is still an approximation of the original `$B9A6/$C9A8` segment-based renderer; original diagonals, doors and near clipping can differ. R176 does not make that geometry byte-exact.
- Original actor and weapon sprites **have not been decoded/projected at window resolution**. They remain sourced from the original VDP 320×224 image. R163 per-pixel depth compositor exists but has no verified original actor source/projection. Same-color actor pixels can evade the guard.
- Sky, floor/ceiling, fog/shade remaps, and HUD are not independently re-rendered at host resolution. All use the original composited VDP frame. Wall palette/shading may not perfectly match all original game scenes.
- The quality, coverage, speed and correct ordering of this hybrid still require **live ROM gameplay captures and original-raster differential validation**. The option is explicitly marked EXPERIMENTAL and stays Off by default to preserve the known-working exact mode.

## Build/test

```sh
make -j2 all
make test-r176-window
make -j6 test-r160-enhancements test-r162-world test-r163-layers test-r166-smooth test-r175-hint test-native-original-menu
make -j6 test-r169-game test-r170-game test-r171-game test-r172-game test-r173-game test-r174-game test-r175-game
# Optional when privately supplying the retail cartridge dump:
make test ROM=/path/to/your/private/zero_tolerance.rom
```

**Source ancestry:** R175 → R176; `zt_pc` and `zt_pc_clang` are freshly compiled. No retail ROM or original ROM capture is included.
