# R297 — Centered Quick Kick behind equipped weapon

Parent R296. Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` (external, not included).

## Changes
- Independent Quick Kick centers each complete 32-pixel ROM sprite descriptor horizontally within the 256-pixel gameplay viewport, keeping original vertical coordinates, phase timing, native art, mirror flags and HD sampling. The original unarmed directional kick remains unchanged. The authored canvas, not the asymmetric opaque silhouette, is centered.
- `zt_r297_sprite_occlusion` builds a visible hardware sprite mask in the actual gameplay viewport using the native VDP plane priority and sprite scanline compositor. The kick renderer skips all foreground sprite-owned samples; this preserves both native and HD equipped weapons, since the existing HD weapon renderer only writes inside the original sprite ownership boundaries. If the mask cannot be obtained, no independent boot is drawn rather than overwriting a weapon. No RGB-only ownership inference or weapon-state changes.
- New renderer test, retail mask test and live X11 test. Existing R293 diagnostic entry point retains historical coordinates for regression checks. No texture renaming or new art.

## Verification
- GCC and Clang full host executables rebuilt with existing flags, both report R297; six original CPU object hashes unchanged from recovered R296 working objects after verifying source inputs. All 59 original_c files and all 1,191 previous PNGs unchanged. All 2,660 prior archive files retained.
- `make test-r297 test-r293 ROM=...`: each compiler passed 13,981 HD samples, 44,511 protected foreground samples, 41,943 visible samples across all three phases and three mask modes, at 997x691. The earlier R293 test still passes 9,604 HD samples. Retail native kick test passed 15 captures, 4,945 opaque pixel comparisons; 307,200 foreground mask samples exactly match the original resolved sprite layer on each compiler. Targeted ASan/UBSan passes both compilers.
- Live Xvfb test using arbitrary-size magenta boot and green equipped-weapon replacements: 331 overlapping sampled positions in the extended frame retain green; full sampled extended-frame match 1.0 on GCC and Clang. This is an intentionally recolored diagnostic fixture, not actual new art. Live test exercised a representative starting weapon with HD weapons enabled and Window-Resolution 3D off. Native/fallback draw cases covered in synthetic tests; not a live all-weapon, all-resolution or campaign sweep. No gameplay damage routine changes.

Reproduce with `make -j4 all test-r297 test-r293 ROM=/path/to/Zero_Tolerance.bin`; live `python tests/test_r297_kick_x11.py ROM EXECUTABLE OUTPUT_PNG`.
