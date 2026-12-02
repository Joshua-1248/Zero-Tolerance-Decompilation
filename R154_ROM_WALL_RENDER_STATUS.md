# Zero Tolerance (Sega Genesis) — RE #7 R154: ROM-derived textured first-person development viewport

**State: source-backed development renderer; NOT the finished original Genesis renderer or playable PC game.**

## Original wall data integrated
- Retail cartridge verified at SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` (2,097,152 bytes). **ROM never included or linked into release.**
- `$12EF26`: 255 column-packed 32x32 4-bit-per-pixel wall textures, 512 bytes each, pair byte `(u/2)*32+v` with high nibble on even u and low nibble on odd u.
- `$FF63C6`: 256 ROM-derived 16-byte metatextures (4 x 2 arrangement of the original 32x32 fragments; read as eight big-endian 16-bit texture indices).
- `$FF73C6`: 256 eight-byte cell-wall definitions (four big-endian 16-bit face/metatexture indices per tile code).
- Source file `src/native_wall_textures_r154.c` provides bounds-checked, non-mutating read helpers. Texture-pixel values are original-ROM-exact; decoded RGB approximations are not.
- `src/native_scene_dev.c`: replaced flat collision-wall colors with ROM-derived wall artwork, DDA camera rays and an explicit development projection. Existing tile movement/collision remains unchanged; transparent texture index zero leaves the provisional background showing.
- `src/gui_x11.c`: development-viewport label updated to warn that the original projector/VDP is still pending.
- Renderer handles original level collision geometry including a provisional diagonal intersection treatment; this is NOT a claim that the original Motorola 68000 polygon/span renderer is implemented.

## Tests completed
- `make -j4 all`: PASS GCC and Clang native Linux executables.
- `make -j4 test-r154-textures ROM=<original>`: PASS on GCC and Clang; **1,228,800 ROM texel index checks per compiler** across **all 48 original level layouts**, plus 48 rendered framebuffers each and independent original-ROM fixture checks.
- `make -j4 test-r149-scene ROM=<original>`: PASS GCC/Clang, all 48 maps and 576 movement updates each; original test prints its historical `provisional collision-grid world projection` banner, but now runs the textured development renderer.
- `make -j4 test-r154-sanitizers ROM=<original>` with ASAN+UBSAN options: PASS GCC/Clang; fixed top-of-wall sampling underflow found during the initial run.
- `make -j4 test-r152-f12-x11 ROM=<original>`: PASS GCC/Clang; ROM-backed normal launch, F12 overlay, Escape dismissal and exit.
- Original `original_c/` 59 source/header files: 59/59 byte-identical to R153.
- `make -j8 test ROM=<original>`: **INCOMPLETE**. The large inherited test suite exceeded its execution timeout and was terminated after numerous successful tests. Do not interpret as a full-suite PASS. The affected renderer-specific suites above were rerun to completion and passed independently.

## Remaining critical renderer work
- The exact original `$C9A8..$D73E` projection/visibility and raster scheduling is not wired into the native frame loop.
- Live Genesis VDP/CRAM 16-color gameplay palettes; currently a clearly labeled approximate development color map.
- Transparent background, horizon, floor/ceiling and per-scene video layers are approximations.
- Sprite drawing, HUD, weapons, actors, timing and compositor remain incomplete.
- This view is a verifiable art/texture integration milestone, not a definitive 1:1 rendering reproduction.

## Run
- Keep **your own exact retail cartridge** beside either `zt_pc` or `zt_pc_clang` or use the existing native ROM-discovery behavior. Both Linux executables are marked executable.
- Tests use `ROM=/path/to/user-owned/original.rom`; the original ROM is intentionally not in the ZIP.
- Source and entire R153-based Git history are retained. No emulator or Unicorn runtime is needed by shipped executables.
