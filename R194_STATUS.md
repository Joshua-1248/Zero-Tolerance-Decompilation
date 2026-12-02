# Zero Tolerance (Sega Genesis) — RE #8, R194 FULL SWEEP

## Baseline and engineering constraints

- **Direct parent:** R193 `4905cb8`. This revision implements clocked **68000-source DMA from ROM/RAM to VDP** in the reconstructed native Linux port. It is a real code change, not just a proposed schedule.
- **Source protection:** all **59 tracked files in `original_c/`** and the three large generated 68000/Z80 original-game translation modules are preserved byte-for-byte. New behavior lives in the host VDP/68000 adapter. Existing cheats, modern controls, Smooth Presentation, and experimental Window-Resolution 3D are untouched.
- **No retail cartridge ROM** was included, loaded, or compared. Passing the deterministic hardware tests does **not** establish 1:1 retail gameplay accuracy.

## Full-sweep findings and corrections

### A. CPU-bus-source DMA transfer slots and 68000 bus ownership — implemented

R193 used the same FIFO slot scheduler for CPU writes, DMA Fill and VRAM Copy, but ROM/RAM-to-VDP source DMA still completed **synchronously** when the second command word was accepted. The reconstructed 68000 could then continue without any DMA bus wait. R194 adds an explicit DMA-source operation to the existing scheduler:

1. **Start:** the second VDP CTRL word captures the source bank, source word address, destination address, command, auto-increment, 16-bit DMA length (where zero means 65,536 words), and callback to the source's original 68000 bus.
2. **Slot reservation:** previously queued CPU FIFO and DMA operations keep their earlier access slots; the incoming transfer reserves its own slots before subsequent CPU FIFO words. In active display, VRAM requires **two slots per 16-bit word**; CRAM/VSRAM require **one slot per word**.
3. **Timed source access:** the 68000-bus word is read at the first reserved access slot. For VRAM, that word is latched until the second access slot commits the 16-bit VRAM write. CRAM/VSRAM read and commit on their single slot.
4. **Progress:** destination auto-increment, source 128-KiB-window wrap, DMA length/source registers, and the internal SAT cache advance when destination writes commit, not when the command is accepted. Legacy direct/untimed fixtures still perform immediate DMA.
5. **CPU contention:** the native original-68000 adapter advances the virtual CPU time to the last reserved source-DMA access slot before the next original instruction. It then drains all due VDP events and updates the existing scanline/sprite state. This models the 68000's inability to execute while the VDP occupies its source bus.
6. **Status:** 68000-source DMA is not exposed as CPU-readable DMA Busy because normal 68000 execution is blocked until it completes, in line with Genesis Plus GX's treatment of this mode. FIFO FULL/EMPTY remains independent and remains driven by CPU-word occupancy.

The reference for the transfer rates, 68000 bus ownership, 128-KiB source wrap and lower address-bus aliasing is [Genesis Plus GX `core/vdp_ctrl.c`](https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c). The implementation is independently authored; no emulator code was pasted into the project.

### B. Upper 68000 DMA source region uses underlying work RAM — corrected

The previous DMA source callback always used the same read function as a normal CPU instruction. That is incorrect for most addresses `$800000`–`$FFFFFF`: the Genesis 68000 DMA reads underlying work RAM when ordinary CPU mapping would expose other devices, including VDP ports at `$C00000`. R194 routes this range through the project's original RAM, preserving 64-KiB address aliases; the special `$A00000`–`$A1FFFF` Z80/I/O range remains on the existing reader, pending closer bus-arbitration reconstruction.

This correction also prevents accidental recursive reads of the VDP data port during source DMA. An explicit reentrancy guard ensures that any unusual I/O callback cannot recursively advance its currently executing DMA event.

### C. Regression coverage and direct R193 reproduction

New standalone `test-r194-dma` and playable-68000 `test-r194-game` each run under GCC and Clang. These checks cover:

- VRAM read-slot vs. write-slot behavior, source-word latching, odd/even byte ordering and SAT-cache updates;
- CRAM/VSRAM single-slot words; H32/H40 active line rates (8/9 VRAM words or 16/18 single-slot words per active scanline);
- source-bank wrapping inside 128 KiB and source register word addressing;
- FIFO operations before and after the transfer, DMA length/source register progression and CPU bus-wait duration;
- 65,536-word register-zero DMA, spanning multiple scanlines and frames without counter/clock overflow;
- ROM, RAM, `$C00000` work-RAM alias, the `$C1FFFE` final RAM word, and an I/O-region source callback that must not recurse.

The independent baseline program (see `R194_BASELINE_REPRO.txt`) was compiled against R193's original VDP and reconstructed game adapter. It **fails** its explicit DMA CPU-stall check (CPU cycles unchanged); the *same program* compiled against R194 **passes** (CPU cycles advanced).

The full final `make -j6 all` + **48 ROM-independent make targets** was executed: **101 PASS lines** in `R194_REGRESSION_LOG.txt`, spanning VDP, DMA, FIFO, sprite/SAT, H/V status, interrupt model, 68000 I/O, YM2612/PSG audio, cheats, Smooth Presentation, Window-Resolution 3D and earlier original-frame tests. The executable builds passed under both GCC and Clang.

`R194_SANITIZER_RESULTS.txt` records **four passing runs**: standalone and playable integration, each with AddressSanitizer and UndefinedBehaviorSanitizer under both GCC and Clang. The original recovered modules were reused from unchanged compiler objects to avoid expensive redundant generated-C compilation. The modified native adapters were freshly compiled.

The default `make test` includes additional **retail-ROM-dependent** targets; they were **not run**. They must not be counted as passing.

### D. Remaining known fidelity gaps

1. **Precise DMA refresh contention:** active-display access slots are based on Genesis Plus GX's H32/H40 tables; blanking slots are **evenly spaced approximations**. In particular, real CPU-bus-source DMA to CRAM/VSRAM loses some blanking slots to refresh (161/198 effective words vs 166/204 gross accesses). The exact slot pattern and conflict priority remain unverified.
2. **68000/Z80 arbitration for `$A00000`–`$A1FFFF` DMA sources:** the special region is not fully matched to Z80 bus grant, resets, and I/O-chip/open-bus behavior. The generic original-68000 read callback is retained there, with reentrancy safety, rather than inventing an unverified result.
3. **Interrupt/VBlank during very long DMA stalls:** the scheduler advances the original CPU clock and clocks VDP effects in order, but its host VBlank/level-6 dispatch and frame-pacing still occur at original C instruction boundaries. A DMA that crosses more than one VBlank may need further interrupt scheduling work. The original **level-4 H-INT handler remains unverified** and is not fabricated.
4. **Mid-scanline rendering and field composition:** the output renderer does not yet fetch every display pixel at the hardware's exact VDP access slot. Full Interlace Mode 2 double-field compositing remains incomplete.
5. **Original game mechanics:** no ROM-backed comparison of original walls, collisions, enemy behavior, sprites, or audio in full gameplay was possible. Window-Resolution 3D is experimental, not evidence of original renderer parity.
6. **Frame rate:** the build and Smooth Presentation tests pass, but no cartridge-backed FPS benchmark was run and no performance gain is claimed for R194. Host CPU stall timing is an accuracy correction, not a rendering optimization.
7. **Concurrent DMA reprogramming:** starting a new internal DMA while an earlier DMA remains active, during dynamic register/display changes, is not yet traced at a bus-slot-exact level.

## Build and verification commands

At project root:

```sh
make -j2 all test-r194-dma test-r194-game
make -j2 test-r193-copy test-r193-game test-r192-fifo test-r192-game test-r191-fifo test-r191-game test-r190-fifo test-r190-game test-r169-dma test-r169-game
```

The full 48-target list and its individual commands/results are recorded in `R194_REGRESSION_LOG.txt`. ASan/UBSan results are in `R194_SANITIZER_RESULTS.txt`. ROM-dependent intro/title/gameplay parity tests were not executed.

## Next work

Finish **blanking refresh contention**, especially reduced effective CRAM/VSRAM DMA bandwidth, and **Z80/I/O DMA bus arbitration**; improve VBlank and IRQ polling across very long CPU-bus DMA stalls; then verify against real retail-ROM traces. The original code and optional host enhancements must remain separately auditable and untouched by unrelated fixes.
