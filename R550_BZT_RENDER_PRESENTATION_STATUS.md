# RE #19 R550 — July prototype renderer, presentation and Quick Kick

Baseline: R549. The user's reported turning freeze, black flickering and slowdown took priority over further equipment shortcuts.

## Renderer

R549 stationary turning tests missed movement-dependent geometry. Walking then turning reached $CE68: original wall properties 3 and 4 represent diagonal faces. R550 reconstructs the original face branches ($CE68/$CEA6/$CEEA/$CF2A through $CFAC/$D016/$D082/$D0F2), including endpoints, texture words and shading state. The separate diagonal camera-cell origin path at $C23E was reproduced in live X11 after walking. R550 integrates the origin wrappers $CF6E/$CFD8/$D044/$D0B4, quadrant shape tests, ray enumeration and DMA suspension/resumption. This is original-opcode-guided reconstruction, not a complete differential emulator trace.

Each compiler completes 7,000 ticks in 20 full stationary and walk-then-turn stress scenarios across all five characters, plus 738 mixed-input ticks before ten expected item-event guards at $ED9E. Live X11 movement followed by sustained turns completes 725 GCC / 738 Clang gameplay ticks without renderer interruption, with 90 nonblack sampled frames each. Frame sampling cannot establish absence of every transient artifact on a physical display.

## Presentation

The old BZT X11 path cleared the visible window to black before uploading each image, allocated a new XImage, and used XPutPixel per scaled pixel. R550 keeps a reusable full-window XImage, fills letterboxing offscreen, uses precomputed horizontal mapping and color conversion, and uses direct native-order 32-bit writes where applicable (portable fallback retained). One complete frame is uploaded without a separate visible black clear. No change to game pacing or shared VDP state.

Final Xvfb benchmark, exact RGB readback comparison, mean ms per presentation:

| Size | GCC old / new | Clang old / new |
|---|---:|---:|
| 640x448 | 4.487 / 2.560 | 4.250 / 1.655 |
| 1920x1080 | 25.709 / 6.886 | 26.052 / 3.162 |
| 1000x720 | 12.932 / 2.441 | 9.949 / 1.585 |

This measures presentation only, not gameplay FPS on the user's machine.

## Controls

Optional Quick Kick reuses the shared host control and compositor with July ROM-specific kick assets. Modern controls and Quick Kick enhancement enabled, default V. All five character fixtures pass animation, activation edge and equipped weapon bank preservation. Enemy contact/damage remains unfinished. Other extended shortcuts remain pending.

## Verification and limits

Final tests: verification/r550/{gcc,clang}-verified.log and x11-{gcc,clang}.log (all exit 0). Earlier logs record intermediate states before final fixes, including the original diagonal-origin failure. Source-layout check and protected-source audit included. Changed sources rebuilt and both native executables relinked; unchanged common objects reused. No retail/June gameplay replay, physical controller/display or audio-device test in this sweep. Mixed movement may still stop at the item-event boundary $ED9E. Other unsupported geometry, actors and combat are not claimed complete. New terminal diagnostic prints the PC, tick, heading, position and ray count if a guarded gameplay path stops.
