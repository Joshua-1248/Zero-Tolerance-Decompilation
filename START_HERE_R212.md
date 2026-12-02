# R212 — performance recovery

Use `zt_pc` (GCC) or `zt_pc_clang` (Clang) with your usual retail ROM. Both binaries have newly linked optimized gameplay and Z80 modules. F12 → Enhancements → Window-Resolution 3D remains experimental. The 15/10/15 Hz Smooth Presentation clocks are preserved, with their existing limitations. For a live diagnosis run `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log`, enable the enhancement and reproduce the scene. The log identifies whether the high-resolution overlay actually changes pixels, and separates game tick and presentation costs. For the synthetic performance comparison run `tools/r212_benchmark.sh`.

Read `R212_STATUS.md` for verification and limitations. Full independent high-resolution scene rendering and retail-ROM visual validation remain outstanding.
