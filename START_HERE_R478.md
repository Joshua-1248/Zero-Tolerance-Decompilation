# Zero Tolerance RE #16 R478
Run ./zt_pc (GCC) or ./zt_pc_clang (Clang) with your original ROM. R478 optimizes shared compositor foreground masks and checkerboarding with exact differential tests. See R478_STATUS.md and verification/r478/. ZT_MP_PROFILE=1 enables frame profiling; ZT_MP_RENDER_CAPTURE=1 and F10 captures the submitted frame. Fullscreen slowdown remains under investigation.
