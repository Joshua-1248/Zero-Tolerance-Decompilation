# Zero Tolerance (Sega Genesis) — RE #9 R200 full sweep

Parent: R199 `baa4df0`. The playable FIFO/DMA scheduler now uses the same synthetic raster origin as the native H/V beam. No original game translation code, optional enhancement algorithms, or gameplay mechanics were edited.

## Correction
R199 treated absolute master-clock zero as raster line 0 at the beginning of the horizontal access table, even though the playable beam starts at line 224 near H00. The mismatch could apply active-display access rates during VBlank and conversely use blanking access rates while the display was active. R200 shares the beam's raster-origin helper (224 × 3420 + 764 H32 / 796 H40 master clocks) with the FIFO slot selector. It calculates relative distances to the next slot and returns deadlines in the existing absolute CPU clock domain. The change applies to queued CPU writes, DMA Fill, VRAM Copy, and 68000-source DMA via their common selector. Standalone FIFO fixtures continue to use line zero at clock zero. Current active-display/blanking access tables and the R195 refresh-loss approximation remain unchanged.

## Verification
- R199 fails the new playable FIFO phase assertion before modification (`R200_BASELINE_REPRO.txt`). R200 passes the new test with both GCC and Clang, comparing 4,716 FIFO reservations and status observations per compiler (three samples per line across 262 lines and six display configurations), plus CRAM DMA with refresh loss and post-boundary FIFO writes. The 240-line configuration tests the existing synthetic NTSC model, not a claim of hardware-exact 240-line NTSC behavior.
- `make -j5 -k all` plus 69 named ROM-independent regression targets completed with exit 0 and 177 PASS log entries; entries include overlapping cases. The complete list and log are included. No retail-ROM-dependent tests were run.
- Both Linux x86-64 executables were freshly linked using R200 host sources at -O2, and both `--version` calls report R200. All 59 tracked original C files and all three original generated translation sources match R199. As before, reused unchanged generated game/view objects were built at -O0, Z80 at GCC -O1/Clang -O0. A full optimized rebuild and gameplay/FPS validation are still outstanding.

## Remaining issues / next sweep
The physical refresh-slot positions, exact bus timing and dynamic display-mode changes during outstanding FIFO/DMA reservations remain approximate. A new inspection and synthetic experiment showed a FIFO-full wait behind a 65,536-byte internal Fill can span seven modeled VBlanks: the queue helper advances memory directly to the acceptance timestamp before the host handles intervening frame events. Further verify intermediate frame presentation and refactor this CPU wait to advance time incrementally, including any frame-budget change. Level-4 interrupt delivery is unverified. The retail ROM is not present, so original gameplay fidelity cannot be asserted. Window-Resolution 3D is still experimental.

## Usage
Supply your own original cartridge ROM; the ZIP contains source and both freshly linked binaries, not the retail ROM or full Git history. Build: `make all test-r200-game`.
- The expanded R200 test passed combined ASan/UBSan with GCC and Clang (host sources instrumented; unchanged generated objects reused).
