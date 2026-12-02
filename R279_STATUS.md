# R279 — whole first-person weapon frame replacement

Parent R278. The existing High-Resolution HUD toggle also controls the new first-person frame loader. The existing arbitrary-resolution PNG loader and its aggregate 512 MiB decoded memory budget are reused. The native frame manifest enumerates complete tightly cropped transparent images with their original dimensions. At runtime, the host-only VDP helper resolves visible sprite pixels using the existing scanline sprite ordering, masking, fetch limits and plane priority. Within the original x32–287/y40–127 gameplay weapon area, the entire visible RGBA sprite crop must match an original reference byte-for-byte, independent of absolute position. Each output pixel also requires the original frame color and non-raster ownership. The HD overlay runs after the high-resolution world compositor; missing, unedited, blank, unrecognized or protected pixels remain native. Alpha is blended against the native sprite pixel; silhouette expansion/erasure is not implemented. No original game logic or animation changes.

## Assets
13 distinct visible frame crops (5 handgun, 3 unarmed, 5 shotgun) obtained from 600 consecutive sampled parked gameplay VBlanks, 120 per character. Ordinary controller inputs select the character and hold original Genesis B during steps 10–84; capture at 60 Hz VBlank boundaries. The original game chooses the starting weapon, with no weapon-state RAM injection. The observed attack/recoil sequences are not a complete animation inventory. Reference PNGs at `hi_res_textures/hud/whole/reference/weapons/`, independent editable 4x templates at `weapons/`, and `frames.txt` / `manifest.json` describe dimensions, exact original RGBA hashes and sample placements. Unknown states, palette changes or visible clipping can fall back. Remaining weapons and additional animations are not yet supported.

## Validation
- Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- Both freshly linked executables report R279, with unchanged compiler flags and retained original CPU objects.
- Both GCC/Clang test executables pass all 600 captured RGBA frames (4,199,620 exact HD writes per compiler at an odd-sized 1366x901 viewport with nonzero offsets); 5 native VDP snapshots independently reproduce the captured layer and displayed RGB in each compiler. Tested nonproportional synthetic PNGs 1254x107 through 1266x119. Owner/color protection, unknown/blank fallback and free/reset pass. Both ASan/UBSan runs pass.
- Both live Xvfb game tests at 1280x896 use only an edited 1254x1254 handgun idle PNG; verified actual game-window replacement pixels, 6,976 HD writes, high-resolution world compositor active, disabling restores the native sprite, saved config verified. Not a live test of every weapon animation frame or a complete 3D regression.
- R275 inventory/portrait, R276 quantity (7,000 cases), R277 status (120), R278 radio (1,440 plus retail captures) and arbitrary-size Thomas portrait regressions run for both compilers; all pass. Original 62 protected files checked against R278 archive. The earlier R263 reconstruction and R272 vertical-striping caveats remain.

## Reproduce
Build capture helper from the source root using the original compiled GCC objects (after `make gcc`):
```
gcc -O2 -std=c11 -ffunction-sections -fdata-sections -Ioriginal_c -Isrc -Itests tools/capture_weapons_r279.c src/native_game_r158.c src/native_present_r158.c src/native_direct_controls_r160.c src/native_frame_stability_r161.c src/native_audio_r164.c src/native_sound_chips_r164.c src/native_cheats_r165.c src/native_intro_skip_r165.c src/native_window3d_r176.c src/native_menu_vdp.c build/gcc_native_view_r158_gen.o build/gcc_native_z80_r164_gen.o build/gcc_native_game_r208_adapted.o -Wl,--gc-sections -pthread -ldl -lm -lcrypto -o /tmp/r279_capture
mkdir -p /tmp/zt_weapon_capture
ZT_AUDIO_DEVICE=null /tmp/r279_capture "$ROM" /tmp/zt_weapon_capture
python tools/extract_weapons_r279.py /tmp/zt_weapon_capture hi_res_textures/hud/whole
python tools/test_weapons_r279.py /tmp/zt_weapon_capture
python tools/test_weapons_r279.py /tmp/zt_weapon_capture --sanitize
python tests/test_r279_weapon_x11.py "$ROM" build/zt_pc hi_res_textures/hud/whole
```
The capture is a diagnostic, not a campaign playthrough. ROM and raw diagnostic capture files are not packaged. Preserve user-edited artwork when upgrading.
