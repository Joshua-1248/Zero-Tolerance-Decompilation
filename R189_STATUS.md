# Zero Tolerance — RE #8 / R189: VDP FIFO occupancy and 68000 wait states

## Source baseline

- Direct parent: R188, Git `f00627e`.
- Hardware fidelity only; original recovered 68000/Z80 routines and files under `original_c/` are untouched.
- Existing game enhancements (Smooth Presentation, high-resolution 3D, audio/cheats, etc.) remain present.
- No retail cartridge data or BIOS included.

## Previously missing

R188 retained the four most recent data-port words for CRAM/VSRAM DMA Fill, but treated the **four-entry VDP FIFO** as empty for every status read. Repeated data writes never incurred an original 68000 CPU bus wait. This breaks timing-sensitive FIFO polling and CPU/VDP synchronization.

## R189 implementation

1. Separate 4-entry **timing/occupancy queue**, independent of the preexisting four-word R188 data latch.
2. H32 and H40 **active-display master-clock write-access slots** taken from hardware timing data modeled by Genesis Plus GX. The duration of a VRAM write occupies two available slots; CRAM/VSRAM uses one. Slot times repeat every 3420 master clocks per scanline, 262 scanlines per NTSC frame.
3. The playable reconstructed 68000 routes its data-port writes through this queue, using its existing estimated master-clock time (already shared by original Z80/FM/PSG and raster tracking). When four writes remain pending, the fifth stalls the 68000 until the first queued word drains. The original CPU's instruction-boundary raster servicing sees the elapsed time.
4. Status-port reads first advance the queue to current CPU master-clock time. VDP **D8 FULL** and **D9 EMPTY** now track occupancy, and status reading does not consume queued entries. Sprite read-to-clear bits and other status behavior are preserved.
5. The standalone/legacy VDP adapter remains untimed unless explicitly enabled. All preexisting synthetic APIs and low-level VDP fixtures keep their old behavior; the playable 68000 initialization enables this correction.
6. Display-disabled / VBlank FIFO access capacity follows 166 (H32) or 204 (H40) accesses per line, with slots distributed uniformly **as an explicit approximation** pending precise horizontal access timing. These approximate slots are not advertised as cycle exact.

## Verification

- GCC and Clang `make -j2 all`: PASS; both complete Linux executables linked afresh.
- `make test-r189-fifo`: PASS GCC+Clang (4 entries, FULL/EMPTY, 5th-write wait, VRAM vs CRAM, H32/H40, blanked display).
- `make test-r189-game`: PASS GCC+Clang (playable reconstructed 68000 I/O, CPU cycles advanced on 5th write, status follows CPU time).
- GCC and Clang ASan+UBSan standalone new FIFO tests: PASS.
- Selected inherited R167–R188 VDP / DMA / interrupt / sprite / original 68000 I/O tests: PASS GCC+Clang.
- Selected R160/R161/R162/R163/R164/R165/R166/R168 host enhancements tests: PASS GCC+Clang. R160 modern-game and R161 native-pacing tests **SKIPPED** because their private original-game fixtures were not present.
- No retail ROM available for ROM-backed gameplay comparison; **100% parity has not been established**.

## Explicit limitations and future work

- **Memory commit remains synchronous.** VRAM/CRAM/VSRAM data appears immediately after the CPU writes its data-port word. The FIFO tracks occupancy and wait states but does **not** yet defer the actual target-memory write until the scheduled drain time. Accordingly, within-scanline tile/sprite fetch, SAT latch, and concurrent DMA memory-observation behavior can differ from real hardware.
- Blanking-period access slots are spread evenly according to documented bandwidth. Precise access offsets, refresh slots and special bus arbitration have not yet been reconstructed.
- DMA Copy, DMA Fill and 68000-to-VDP DMA still complete synchronously. DMA-to-VDP CPU bus stalls, Z80 contention, DMA busy timing, FIFO conflicts, and a level-4 exception dispatch remain outside this revision.
- Original game CPU instruction timings are estimates, not cycle-exact execution of each 68000 instruction. Timing tests are synthetic, not a hardware trace match.
- PAL is not modeled by this R189 timing scheduler; the playable runtime remains NTSC.

## References

- Genesis Plus GX, `core/vdp_ctrl.c`, FIFO slot timings and 68000 data writes: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- Charles MacDonald, *Sega Genesis VDP Documentation* v1.5f, FIFO status bits and write limits.
- Sega Technical Overview, VDP access bandwidth and data write FIFO.

The implementation uses independent host-side code and hardware constants, not a verbatim import of GPL code.
