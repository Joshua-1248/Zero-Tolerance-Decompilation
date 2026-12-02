# Zero Tolerance — RE #8 R180: Mode-5 display blanking fidelity

## Baseline and boundaries

**Direct parent:** R179 `8193e26`. R180 changes the native Mode-5 host VDP presentation adapter, four rendering-test fixtures and a new focused rendering regression. There are **no edits** to recovered original R91 source, generated 68000 instructions, generated Z80 routines, gameplay/AI/collision logic, audio pipeline, controls or host enhancements (Smooth Presentation, Window-Resolution 3D).

## Original hardware behavior corrected

In R179, `zt_native_menu_vdp_frame()` composited sprites/plane A/plane B unconditionally, even when register 1 bit 6 (display enable) was clear. It also ignored register 0 bit 5, which commands blanking of the leftmost eight display columns. In original Sega Genesis Mode-5 rendering, blanked output is the backdrop color selected by register 7 / CRAM, independent of foreground tile and sprite priority.

R180:

- Respects VDP register 1 bit 6: with the display off, fills only the requested active viewport with the backdrop color.
- Respects register 0 bit 5: overwrites columns 0–7 with the backdrop color, including over high-priority sprite pixels. Supports output width under eight pixels without writing beyond the active width.
- Applies both rules in shadow/highlight mode using the normal-intensity backdrop color.
- Leaves VDP VRAM, CRAM, VSRAM, sprite collision/overflow and original game-state timing untouched: this is a **host frame-snapshot compositor** fix, not mid-scanline emulation or a CPU clock change.
- Updates four preexisting rendering test fixtures to explicitly enable the display. Prior R179 tests rendered through the old compositor with display disabled; changing their fixtures expresses the intended hardware state without altering the expected framebuffer results. The R167 R166-hash compatibility test still passes.

The algorithm follows Genesis Plus GX's `render_line()` behavior: the renderer checks `reg[1] & 0x40`, writes the backdrop marker to blanked lines when disabled, and fills eight leftmost pixels with the backdrop marker when `reg[0] & 0x20` is set. See:
- https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c
- https://plutiedev.com/mirror/kabuto-hardware-notes

## Tests (ROM-independent)

- `make -j4 all`: **PASS**, both GCC and Clang freshly rebuilt.
- `make test-r180-display`: **PASS GCC and Clang**. Tests display-disabled blanking, eight-column mask against high-priority sprite pixels, changed backdrop palette, shadow/highlight normal-intensity backdrop, output clipping/stride, render reenable, and no graphics-memory mutation.
- R180 standalone test under **GCC and Clang AddressSanitizer + UndefinedBehaviorSanitizer**: **PASS**. Instrumentation covers the standalone host VDP path, not every generated game-code module.
- All selected inherited ROM-independent tests for R145 native palette/VDP, R164 sound chips, R165 cheats, R166 presentation, R167 Window/compositor compatibility, R168 shadow/highlight, R169 DMA and 68000 bus, R170–R171 ports, R172–R175 timing/status/sprites, R176 high-resolution walls, R177 CPU-driven interrupts, R178 CPU-driven sprite events and R179 SAT limits: **PASS**, both compilers.
- No retail ROM was available here. This **does not prove** full 1:1 gameplay or actual commercial-game frame parity, and no ROM-dependent lifecycle test or live X11 gameplay differential was performed.

## Outstanding work

Original level-4 interrupt exception dispatch requires the verified cartridge handler. DMA bus stalls, clocked VDP FIFO, within-scanline raster changes, the complete native-resolution actor/weapon renderer and other hardware details remain incomplete. Continue from the final R180 tree, never revert to an earlier revision.

## Build

```sh
make -j4 all
make test-r180-display
# ROM-dependent original verification only with the user's own retail ROM:
make test ROM=/absolute/path/to/privately_owned_zero_tolerance.rom
```

The no-ROM archive includes complete source history plus rebuilt Linux executables (`zt_pc`, `zt_pc_clang`), no Sega cartridge bytes.
