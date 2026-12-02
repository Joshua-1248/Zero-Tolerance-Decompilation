# Zero Tolerance RE #9 — R225 hidden background composition
Parent: R224 `1360e32`.

R224 captures the original floor/ceiling copy source but refuses to contract wall pixels into transparent background. R225 extends the optional normal-mode VDP metadata with the color index that would win if Scroll B were absent. Plane A/window and the resolved sprite keep their priority ordering; otherwise the backdrop is selected. The metadata is produced during the existing composition pass and copied into the asynchronous overlay job, included in its viewport cache key, and used only for verified transparent background lanes at contracted wall edges. Unsupported modes, blanked pixels, invalid metadata, unverified background, actors and foreground ownership retain conservative fallback. Legacy overlay and compositor APIs continue to work without hidden-layer metadata. The RGB output of original composition is unchanged.

## Verification
- Fresh optimized GCC and Clang host links using the existing optimized generated gameplay/audio objects. Both executables report R225.
- 18 focused ROM-independent make targets completed (exit 0); 98 PASS log entries, overlapping coverage. See R225_FOCUSED_LOG.txt. Not a full regression run.
- Actual GUI asynchronous worker fixture: hidden A tile recovered after contracting wall into transparent background; independent oracle is normal composition with the covering tile removed. R224-compatible call cannot reveal it. Both compilers pass. Existing opaque restoration, transparent wall samples and stale-frame guards also pass.
- 96 synthetic VDP scenes per compiler: original RGB and owner/palette metadata remain identical; hidden-layer validity verified for blanking, left blank, shadow/highlight and interlace mode 2.
- GCC and Clang ASan/UBSan combined runs of the GUI fixture pass (R225_SANITIZER_LOG.txt).
- All 59 original_c files and three original generated translation sources unchanged. No retail ROM included.

## Limitations
This is hidden background recovery using original VDP layers, not independent sky geometry or a complete window-resolution renderer. Actor transparent background recovery, floor/ceiling geometry and full scene depth remain incomplete. Smooth Presentation, 15 Hz automap, partial 10 Hz enemy AI and 15 Hz texture scheduling retain their existing limitations. Asynchronous workers remain in place; no measured gameplay FPS gain or retail visual verification. No new Smooth Presentation changes. A retail ROM is needed for live visual and performance validation.
