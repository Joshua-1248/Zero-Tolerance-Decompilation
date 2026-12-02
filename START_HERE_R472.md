# R472 — reproduce the corrupted multiplayer frame

Run from the extracted directory with your external retail ROM:

    ZT_MP_RENDER_CAPTURE=1 ./zt_pc --rom '/path/to/Zero Tolerance.bin'

When corruption is visible, press F10, then ZIP the entire `zt_mp_render_capture.XXXXXX` directory created in the working directory. Include whether Smooth Presentation and Window Resolution 3D were enabled. The capture includes the exact last submitted frame and its private pre-raster scene, VDP state and traced geometry; it may miss very brief transients. PPM images open in GIMP. No automatic upload or ROM dump is performed. The capture may contain game-state data and artwork pixels.

For a full-upload comparison, add `ZT_MP_FULL_UPLOAD=1`. Both switches are opt-in. Substitute `zt_pc_clang` for the Clang executable. See R472_STATUS.md for verification and limitations.
