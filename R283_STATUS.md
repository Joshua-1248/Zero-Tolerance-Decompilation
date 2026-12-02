# R283 — sustained weapon audit and additional world artwork

Parent R282. Retail ROM external, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. This revision extends the asset inventory and test coverage; the actual optional runtime replacement algorithms are unchanged. Full original held-sprite files, names and frames.txt remain unchanged.

## Held weapon audit
The previous diagnostic provisioned quantity 90 in the low byte of an original 8.8 fixed-point word. Equipment with original 0x0a00 cap is not replenished by the ammunition cheat, so this prematurely depleted extinguisher/flamethrower. R283 uses the original item cap table at $11240. Both weapons remained active for 200 VBlank samples each. GCC/Clang produced 402 identical files (400 SAT/raster records + two complete VDP states). Extinguisher uses base (tile 0, 3x4) and attack (tile 12, 3x3) records; flamethrower uses only base (tile 0, 3x4). The original flamethrower dispatch $11D0C state 13 points to $1282E, where $1285C–$12876 writes a single 3x4 base SAT record; the fire action spawns world actors at $12936 onward. No new held sprite descriptor verified. All ten original graphics banks remain preserved; the nine extra flamethrower tiles and alternate unarmed tile 20 still lack verified descriptors. No claim they are unused or all potential animations recovered.

## New world artwork
A parked diagnostic provisions each of ten held states at the original capacity and exercises the original attack input over 200 VBlanks. Both compilers reproduce all 380 displayed original raster snapshots exactly; live RAM unchanged by scratch trace; no skipped VDP audits. Nine unique original artwork addresses observed, eight new to the 35-record R281 world pack. New addresses and first observed weapon state(s):

| ROM address | Weapon state(s) where observed |
|---|---|
| $10F9BE | Mine |
| $10FBBE | Mine |
| $10EBBE | Mine, Rocket Launcher, Flamethrower |
| $1109BE | Hand Grenade |
| $1167BE | Handgun, Laser Aimed Gun, Shotgun, Pulse Laser |
| $1169BE | Handgun, Laser Aimed Gun, Shotgun, Pulse Laser |
| $116BBE | Handgun, Laser Aimed Gun, Shotgun, Pulse Laser |
| $10E9BE | Flamethrower |

These are source-address observations, not definitive effect names or proof each is a projectile rather than an impact or scenery response. Complete original 32x32 packed source cells exported with transparent index zero and observed palette; each 512-byte source round-trips exactly. All eight added cells account for 4,096 source bytes. IDs remain stable in `hi_res_textures/world/sprites/`; existing 35 artwork PNGs and references preserved. Manifest adds state and first sample provenance. Composite world actors are not yet assembled into complete multi-cell animations.

## Validation
- Both compilers: 2,180 held-sprite tests (1,960 with writes, 220 blank/clipped), 12,421,260 exact host pixels, 1,344,585 mirrored, 6,043,364 nonuniform; ASan/UBSan pass for the held-sprite tests. The test combines original R282 captures of other states with new sustained state 04/13 captures.
- Both compilers: 380 exact original raster replays, 134 scenes changed using synthetic edited PNGs for ONLY the eight new world records; 613,899 replacement writes/changed pixels. All changed pixels checked for verified actor ownership, palette, foreground and protection; unedited entire 43-record pack produces zero writes. Logs match across compilers. No live GUI verification of each new world record or effect sanitizer run claimed.
- Both actual Linux game executables freshly compiled/linked with R282 flags and reused original CPU objects; report R283. Live Xvfb full 1254x1254 handgun replacement test passed each. All 62 original source files (59 original_c files and 3 generated CPU sources) byte-identical to R282 archive. Original R263 reconstruction caveat remains. No complete playthrough.

## Reproduction
Compile `tools/capture_weapons_r283.c` with the R282 capture command for GCC and Clang. Run each with ROM and an empty output directory. Compile `tools/capture_effects_r283.c` with that same command, adding `src/native_world_hd_r281.c` and `-lpng`; run with ROM alone for capture, or ROM, unedited pack path, synthetic edited pack path for verification. Run `tools/merge_effects_r283.py ROM hi_res_textures/world/sprites CAPTURE_LOG...` to merge without overwriting old art. Combine R282 captures (excluding state04/13) and the new state04/13 captures; `python3 tools/test_weapons_r282.py ROM COMBINED --sustained` and repeat `--sanitize`. Preserve user edits when merging the release. No complete ROM, raw capture snapshots, or synthetic test artwork included.
