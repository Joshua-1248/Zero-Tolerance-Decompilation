# Zero Tolerance — RE #7 R162 / Window-Resolution 3D engineering foundation

**Status: validated experimental renderer, NOT an enabled game enhancement.**
**Parent:** R161 `edc606a`. Original reconstructed 68000 gameplay and the known-working R161 Linux binaries are unchanged.

## Work completed

- Added `src/native_highres_world_r162.{h,c}`: independent per-output-column ray traversal through the current 32×32 game grid at the saved `$FF1024` grid pointer, using the current camera's `$FF0DEC/$FF0DEE` coordinates and `$FF0E00/$FF0E02` direction words. Unlike scaling the Genesis 128×80 raster, the world pass calculates an individual intersection and original ROM wall-texture texel for each host column and vertical output sample.
- Retained the game's original ZMAP metatexture definitions (`$FF63C6`), per-face IDs (`$FF73C6`), and 4-bit packed wall texture format (retail ROM `$12EF26`), via the existing verified R154 texture accessor.
- Added guarded variable-sized output (16..4096 pixels in either dimension), alpha-clear background to let later sky/floor composition show through, optional per-scene statistics, and diagonal-tile crossing handling adapted from the old R154 *development* collision geometry.
- Added `tests/test_r162_highres_world.c` for synthetic ray and pixel tests, invalid/bounds tests, and to **prove** 512 output rays are not a 128-ray nearest-neighbor upscale.
- Added `tests/test_r162_rom_levels.c` for the original 48 ZMAP level layouts with safe controlled cameras, using the developer's privately held retail ROM. Tests assert complete output bounds and ROM texture access across 24,576 rays.
- Added `tests/test_r162_rom_scene.c` as an optional private single-scene PPM diagnostic, NOT an executable included in normal gameplay. Its palette is explicitly diagnostic because a plain RAM capture does not contain the live VDP CRAM.
- Added `make test-r162-world` and `make test-r162-world-rom` and connected the ROM-free test to the inherited `make test` target.

## Tests performed

| Test | Result |
|---|---|
| R162 128 vs 512 ray rendering (GCC + Clang) | PASS — 24,320 output pixel differences versus nearest-neighbor enlargement, 29,184 wall pixels in synthetic 512×320 scene |
| R162 original retail ROM/ZMAP 48-level traversal (GCC + Clang) | PASS — 24,576 cast rays / compiler, 18,944 wall hits; 37 chosen camera views include nontransparent wall art |
| GCC + Clang R162 AddressSanitizer/UndefinedBehaviorSanitizer | PASS, no reports |
| Inherited `make -j4 test ROM=...` | PASS, exit 0 |
| `make -j2 all` | PASS, existing binaries up-to-date |
| Existing R161 GCC+Clang Linux executables | SHA-256 unchanged from the R161 handoff |

The original retail ROM was used **only for private verification**. The ZIP contains no retail ROM, original-ROM captures, or extracted copyrighted artwork. The R162 source tests can be rerun with the user's own matching cartridge image.

## Crucial limits (why Window-Resolution 3D remains Pending)

1. **Visual parity is not established.** The R162 geometry uses the collision-table DDA approximation from the old R154 development renderer, not the full original `$B9A6/$C9A8..$CF2E` segment builder. Diagonal face selection, wall occlusion, doors, and near clipping still need differential verification against the R158 original renderer.
2. **Actors/weapon sprites are not composed.** The original draw path interleaves wall geometry and software actor sprites by depth. Activating the R162-only wall pass in the live 3D window would conceal or incorrectly reorder enemies and the player's weapon.
3. **Original palette/shading and background are not finished.** The module accepts live CRAM, but does not yet apply all original shade remap tables, floor gradient columns, or plane-A scrolling sky. It outputs transparent pixels where no opaque wall texel is drawn so these can be added without altering the game.
4. **Presentation integration is deliberately absent.** The game's 320×224 VDP HUD and the R161 128×80 renderer remain on the live path. The F12 `Window-Resolution 3D` entry continues to say Pending. No fake interpolation or upscaling is substituted.
5. Real hardware/video timing remains the R161 baseline. This work adds no gameplay ticks and changes no actor or combat routines.

## Practical next engineering steps

- Build differential snapshots with R158's already-available `zt_r158_render_view_scratch` at the **same exact pose**; compare depth/face/coverage for selected original rays, then reproduce the original segment-based clipping and wall-face logic at arbitrary output widths.
- Separate the original software actor/weapon sprite composition into renderable layered objects or a correctly occluded high-resolution sprite pass; retain original bounding and ordering rules.
- Use actual VDP CRAM and original `$FF0E9A/$FF0E9E` shade tables, with plane-A sky/floor behind the world; composite into the window-resolution viewport while keeping the original HUD fixed to its Genesis presentation.
- Only **after** the above parity tests pass, connect the F12 enhancement to the new renderer, with independent setting persistence and instantaneous fallback to R161 exact rendering.

## Commands

```sh
make -j2 all
make test-r162-world
make test-r162-world-rom ROM='/path/to/original-retail.bin'
make -j4 test ROM='/path/to/original-retail.bin'
```

**Not a playable Windows-Resolution 3D release:** the two working Linux executables have the same behavior and hashes as R161. The ZIP is a complete source and engineering checkpoint for the actual high-resolution implementation, not a misleading on/off switch.
