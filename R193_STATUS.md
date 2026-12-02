# Zero Tolerance (Sega Genesis) — RE #8, R193 FULL SWEEP

## Revision baseline and boundaries

- Direct parent: **R192 `2d92e24`**. This is a real source-code revision to the native Linux PC port and a broad, ROM-independent regression sweep.
- Scope: original Sega Genesis VDP Mode-5 **VRAM Copy DMA** scheduling, including the original reconstructed 68000 I/O path. This is *not* a new rendering effect, emulator substitution, or rewrite of recovered game code.
- All 59 tracked files under `original_c/` and the 3 generated original 68000/Z80 translation modules remain unmodified. Cheats, controller handling, sound chips, Smooth Presentation, and experimental Window-Resolution 3D remain available.
- No cartridge ROM, cartridge art, or proprietary assets are included; retail-ROM differential parity remains unverified.

## Full sweep findings

### A. DMA/FIFO and memory ordering — fixed in R193

In R192, **VRAM Copy (`reg23[7:6]=11`, CD4 set)** completed all bytes as soon as the second VDP CTRL word was written, even when the reconstructed 68000's VDP was operating in timed FIFO mode. This allowed the CPU to observe copied bytes before the VDP could have performed its read/write accesses. R192's DMA Fill already had per-slot execution; VRAM Copy did not.

R193 routes timed VRAM Copy to the common VDP access-slot scheduler. For every copied byte it schedules:

1. **One source VRAM read slot:** capture the current byte from the 16-bit wrapping source address into a private DMA latch.
2. **One destination VRAM write slot:** commit the latched byte, with the destination auto-increment and write-through sprite Y/size/link cache update.

Only the destination write slot advances the completed DMA byte count, visible source/count register progress, and destination address. **DMA Busy stays asserted** until the final write. Unrelated CPU FIFO entries accepted before Copy drain first; later CPU entries are assigned slots after its reserved burst. CPU FIFO FULL/EMPTY still describes CPU words, independently of DMA Busy. Copy's existing CD4 aliases work in both paths, and overlapping source/destination regions preserve sequential byte behavior (no `memmove`). The CPU adapter starts Copy using the original reconstructed 68000's current master clock immediately after the second CTRL word.

The untimed/direct-fixture mode retains its existing immediate Copy behavior to avoid changing unrelated tests and offline inspection utilities.

### B. Targeted new tests (GCC and Clang)

- New `test-r193-copy`: first/second slot separation, source read latch, partial transfers, DMA Busy, source/destination/length registers, 0x30 and 0x3F control-code variants, overlapping forward Copy, H32 **8 bytes/active line**, H40 **9 bytes/active line**, source wrap, destination auto-increment 0, FIFO order and fifth-write stalls, SAT internal Y cache, 262-line clock rollover, and zero-length-register **65,536-byte** operation.
- New `test-r193-game`: actual `zt_r158_io_write`/`zt_r158_io_read` through the reconstructed 68000 adapter; verifies that an accepted CTRL Copy remains invisible before its scheduled slots, progresses with CPU cycles, and clears Busy on completion.
- Independent baseline regression: a minimal test built against pristine R192 `native_menu_vdp.c` **fails** its pre-drain VRAM assertion because R192 copied immediately; the same test **passes** against R193.
- New standalone and playable integration tests both passed with **GCC and Clang** under AddressSanitizer + UndefinedBehaviorSanitizer.

### C. Inherited hardware/graphics/gameplay-option regressions

A 46-target ROM-independent sweep was executed with GCC and Clang. The final log emitted **97 PASS lines**, because some targets contain multiple checks. All selected targets passed, including:

- Recovered original VDP palette/layer fixture (R145), VDP Window/scroll/SH compositing (R167–R168), CRAM/VSRAM/DMA and 68000 data/control ports (R169–R173), sprite collision/overflow/interrupt timing (R174–R175), and continuous CPU raster/SAT/cache behavior (R177–R183).
- Interlace Mode 2, sprites, horizontal scrolling, X=0 masking, cyclic links, and CD4 DMA Copy aliases (R182–R188).
- Timed FIFO/CPU waits, deferred CPU memory writes, scheduled DMA Fill and playable 68000 I/O paths (R189–R192).
- Standalone sound-chip tests, cheats, Smooth Presentation, original frame stability, and experimental Window-Resolution 3D (R161, R164–R166, R176).

Both complete native Linux executables were rebuilt with `make all` under **GCC and Clang**. The three large generated original-program objects were reused only because the generated sources and build configuration were unchanged; the modified native adapters were freshly compiled. The new source diff does not touch original game code.

### D. Fidelity audit — what is **not** finished

The following are outstanding and must not be represented as finished 1:1 implementations:

1. **68000-bus SOURCE DMA** from ROM/RAM to VRAM/CRAM/VSRAM is still synchronous in the native VDP adapter. It does not yet stall 68000 execution for the correct DMA bus-ownership interval. Its interaction with CPU FIFO and refresh cycles requires separate scheduling.
2. **Blanking access positions** are uniformly spaced estimates (166/204 per scanline); active H32/H40 access slot positions are based on Genesis Plus GX. PAL timing and display-mode transitions during a long DMA may differ from hardware.
3. **Mid-scanline rendering** still samples committed video memory in framebuffer passes; true fetch-by-fetch raster changes and full Interlace Mode 2 double-field composition remain incomplete.
4. **Original level-4 68000 H-INT handler** has not been verified in the retail ROM. The H-INT status/counter model is present, but invented or unverified interrupt code must not be dispatched.
5. **Game mechanics/3D:** the original 3D wall segment renderer and collision behavior require further executable/ROM-backed comparisons. The Window-Resolution 3D option is explicitly experimental, not evidence of original geometry parity.
6. **Presentation/FPS:** existing Smooth Presentation and high-resolution-option regression tests passed, but this sweep did **not** obtain real gameplay benchmarks from the cartridge ROM, so no FPS improvement or pixel-exact game-frame match is claimed.
7. **Remaining VDP corner cases:** Copy while a separate DMA command is reprogrammed mid-transfer, refresh-slot collision, 68000 byte-access open-bus behavior, and special display modes are not independently hardware-trace validated.

## Test command summary

From the repository root, run `make -j6 all test-r193-copy test-r193-game` and optionally the previous `test-r192-fifo`, `test-r192-game`, `test-r191-fifo`, `test-r191-game`, `test-r189-fifo`, and `test-r189-game` targets. The full inherited suite also includes all targets R167–R190 (details in this session's regression log).

The default `make test` contains additional ROM-dependent targets; do not interpret those unrun targets as PASS. No private retail cartridge or ROM-derived fixtures were tested.

## Verified external reference material

- [Sega Genesis Technical Overview](https://segaretro.org/images/1/18/GenesisTechnicalOverview.pdf): VRAM Copy performs repeated VRAM reads/writes; active transfer capacity is 8 bytes per H32 line and 9 per H40 line.
- [Genesis Plus GX `core/vdp_ctrl.c`](https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c): DMA Copy's CD4 gating, source wrapping, internal access-rate adjustment, active FIFO access-slot patterns.
- [Charles MacDonald's VDP documentation](https://plutiedev.com/mirror/kabuto-hardware-notes): register behavior and original VDP port semantics.

Implementation is independently authored; no third-party emulator source was pasted into this port.

## Next prioritized work

**R194: schedule 68000-source DMA and CPU bus stalls** using an explicit ROM/RAM memory callback and verified 68000 bus-ownership timing. First complete the FIFO arbitration and status tests, then add deterministic original-code DMA regression tests. Maintain the separation between original game-code parity, experimental host graphics, and optional Smooth Presentation.
