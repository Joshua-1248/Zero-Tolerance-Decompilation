# R471 graphical corruption investigation
Run from the extracted folder using your external retail ROM:

    ZT_MP_RENDER_CAPTURE=1 ./zt_pc --rom '/path/to/Zero Tolerance.bin'

When corruption appears during a multiplayer match, press F10. A folder `zt_mp_render_capture.XXXXXX` is created in the working directory. ZIP that folder and share it for analysis. It includes the submitted image, server image if available, native composite, per-view raster and render metadata. PPM files can be opened by GIMP. The capture records the last submitted frame; it can miss a very brief transient.

To isolate dirty-rectangle uploads, repeat with:

    ZT_MP_RENDER_CAPTURE=1 ZT_MP_FULL_UPLOAD=1 ./zt_pc --rom '/path/to/Zero Tolerance.bin'

Both variables are optional and disabled when absent. Substitute `zt_pc_clang` for the Clang executable. The ROM is not included. See R471_STATUS.md and verification/r471 for tests, limitations and checksums.
