# Zero Tolerance (Sega Genesis) — RE #7 R163

**Scope:** depth-aware world/actor compositing foundation for the not-yet-enabled `Window-Resolution 3D` enhancement.
**Parent:** R162 `cfab58e`; original R158 native gameplay remains in control of all simulation and regular display.

## Implemented

- The R162 variable-resolution wall-caster can optionally return a complete `ZTR162WallColumn` per output column: original tile type, face field, triangle shape, hit flag, perpendicular wall depth, texture `u`, and projected/clipped vertical span. The original R162 color-buffer API remains available and produces identical pixels.
- New `src/native_highres_layers_r163.{h,c}` initializes a **per-pixel depth buffer**, with wall depth only where an opaque wall texel was actually drawn. Transparent texture pixels and background retain infinite depth.
- A separate sprite-layer operation composites RGBA pixels using depth tests: closer actors/weapon layers win over more distant objects, independently of call order; transparent source pixels never block the world. Signed screen coordinates are clipped safely.
- Added deterministic GCC/Clang tests for transparent wall holes, front/behind sprites, far-to-near and near-to-far draw order, clipping, bad buffers, nonfinite depths, and preservation of original wall output.
- Added ROM/RAM-capture-dependent tests that exercise actual original-game map and camera state in both 512×320 and 2560×1440 **offscreen world-view** outputs. These use clearly synthetic test sprites, not original game actor artwork.

## Verification in this workspace

- `make -j6 test ROM=...` (complete inherited ROM-backed suite, now including R163 deterministic tests): **PASS**, exit 0.
- `make -j2 all`: **PASS**; original R161/R162 GCC and Clang executable hashes unchanged. No new game-facing implementation is linked into them.
- R162: 48 ROM-derived level selectors / 24,576 independent rays per compiler: **PASS**.
- R163 private original-game Docking Bay 512×320, both compilers: 512 wall hits, 52,736 opaque pixels and 111,104 transparent pixels, near/far synthetic layer tests: **PASS**.
- R163 private original-game Docking Bay 2560×1440, both compilers: 2,560 wall hits, 1,180,160 opaque pixels and 2,506,240 transparent pixels, near/far synthetic layer tests: **PASS**.
- GCC and Clang `-fsanitize=address,undefined -fno-sanitize-recover=all` for both R163 deterministic layer and ROM-backed live-scene tests: **PASS**.
- The original 59 `original_c/` modules and the large generated R158 68000 gameplay/rendering code remain untouched.

## Important scope limits

1. This is **not** a completed in-game `Window-Resolution 3D` enhancement. The F12 entry must remain Pending. The two Linux executables exhibit exactly the R161/R162 game behavior.
2. **Original enemy/weapon sprite pixel decoding and projection are not integrated.** This release supplies the compositor's depth mechanism and tests with synthetic sprite pixels only. No gameplay enemies are silently replaced with colored rectangles.
3. The R162 raycaster remains a provisional DDA approximation. Wall-face/diagonal/door decisions and shade tables still require byte-exact original renderer comparisons at the same camera pose.
4. The original VDP sky, floor gradients, HUD and weapon composition remain on the known-working native original renderer. Higher-resolution VDP composition is not yet available.
5. The first-level projectile/damage crash is not confirmed or repaired by these rendering-only changes. Sound and the original title/menu return path are separate outstanding work.

## Build/tests

```sh
make -j2 all
make test-r162-world
make test-r163-layers
make test-r162-world-rom ROM=/path/to/user_owned_original.bin
make test-r163-live-depth ROM=/path/to/user_owned_original.bin R163_LIVE_RAM=/path/to/capture.ram
make test-r163-live-1440p ROM=/path/to/user_owned_original.bin R163_LIVE_RAM=/path/to/capture.ram
make -j6 test ROM=/path/to/user_owned_original.bin
```

## Next engineering work

Recover original `$1329A` actor painter inputs, `$F104..$F6E6` actor sprite pixel format and the original projection/bounding rules. Feed those real sprite layers through the new independent-resolution depth tests. Match wall face/depth decisions to the original `$B9A6` view renderer across walking, door, diagonal and actor-occlusion snapshots before enabling the F12 option. Composite the original sky, floor, weapon and HUD accurately around the new world viewport.

The retail ROM, gameplay state captures and debug artworks are private test inputs and are **not** included in this distribution.
