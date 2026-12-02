# Zero Tolerance (Sega Genesis) — RE #9 R203 full sweep

Direct parent R202 `4427b21`. R203 introduces a timed Mode-5 DATA-port prefetch latch in the native host VDP. R202 read the live VRAM/CRAM/VSRAM directly even with prior CPU writes pending. A ROM-free reproduction returned 0000 instead of ABCD and left one FIFO entry outstanding; R203 returns ABCD with the FIFO drained.

## Implementation
- A completed read CTRL command initiates a one-word prefetch; it does not occupy a write FIFO entry. Pending CPU writes and reserved DMA bursts precede read slots in this model. VRAM word reads take two slots, preserving the first fetched byte across the second slot; CRAM/VSRAM and byte-VRAM reads use one. The existing slot calendar is reused. The address increments at fetch completion, and consuming a buffered word starts the next prefetch. New CTRL or DATA writes cancel the previous speculative latch. Standalone untimed callers retain their original direct access semantics.
- The playable 68000 waits via R201's chronological raster/VBlank wait scheduler, rather than advancing future memory directly. Byte reads consume a word and select the requested CPU lane. A ready latch does not add another CPU stall. Existing memory masks/aliases and undefined bus-bit handling remain unchanged.
- References: Kabuto's [hardware notes](https://www.plutiedev.com/mirror/kabuto-hardware-notes) and [VDP internals, part 3](https://raddad772.github.io/2024/07/21/genesis-vdp-pt-3.html), including FIFO priority and word-vs-byte slot usage. Independently written host code; no emulator code imported.

## Verification
- `R203_BASELINE_REPRO.txt` and `tests/repro_r202_stale_read.c` document the failure on R202 and the corrected result. The R190 playable test formerly expected the stale read; its expectation was corrected, preserving the other deferred-write and cross-frame assertions.
- New standalone tests cover four queued writes, separate byte fetches and retained latched value, odd addresses, CRAM/VSRAM aliases, byte reads, command cancellation, and wrap. New playable adapter tests cover full FIFO, byte lanes, ready-latch read without wait, and a 65,536-byte Copy with read waiting across multiple VBlanks, no original CPU instruction execution, deferred IRQ, and audio disabled. Both new targets pass GCC/Clang.
- Removed existing test executables before running `make -j5 -k all $(cat R203_REGRESSION_TARGETS.txt)`. All 74 requested ROM-independent targets passed (exit 0); 187 PASS log entries, which include overlapping tests. Both freshly linked x86-64 Linux executables report R203. New standalone and playable host-side ASan/UBSan runs passed under both compilers (four runs; unchanged generated objects uninstrumented in integration tests).
- All 59 tracked files under original_c/ and the three generated original-game/view/Z80 translation sources are unchanged. Host modules freshly compiled at -O2; reused unchanged generated game/view objects at -O0 and Z80 GCC -O1/Clang -O0. Both builds linked successfully. ZIP contains full tracked source and fresh binaries, excluding retail ROM and full Git history.

## Limitations and next sweep
- No retail ROM was available; no live gameplay, performance benchmark, or real hardware differential test was performed. Window-Resolution 3D remains experimental. Existing physical refresh-slot approximations and incomplete original H-INT handling remain.
- Read pipeline is a modeled approximation: exact byte fetch phase, register/half-command collision effects, FIFO/open-bus upper bits, invalid VSRAM addressing nuances, and concurrent DMA/read priority need hardware-trace validation. In particular, read scheduling conservatively waits for reserved DMA bursts; it does not model hardware interleaving. No assertion of cycle-exact or 1:1 hardware parity.
- Next investigate hardware-defined CRAM/VSRAM/8-bit VRAM read bus masks and FIFO latch selection, then verify command collision/arbitration with real hardware traces.

Build: `make all test-r203-prefetch test-r203-game`. Supply your own retail ROM for actual gameplay.
