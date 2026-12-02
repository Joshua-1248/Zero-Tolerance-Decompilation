# Zero Tolerance RE #17 R481

Run `./zt_pc` (GCC) or `./zt_pc_clang` (Clang) with your own retail ROM. R481 reconstructs parallel high-resolution wall rendering inside a single multiplayer viewport, including a human playing against bots. Existing multi-view parallelism remains. Eligible geometry-enhanced MP views automatically use a shared persistent helper when available. Small viewports, contention and edited HD world mode use the serial wall path. `ZT_MP_SERIAL=1` disables MP composition threading for A/B comparison. `ZT_MP_PROFILE=1` enables profiling. `ZT_MP_RENDER_CAPTURE=1` and F10 capture exact submitted frames and native scenes.

See `R481_STATUS.md` and `verification/r481/` for complete validation, measurements and limitations. ROM excluded.
