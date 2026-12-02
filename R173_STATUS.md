# Zero Tolerance — RE #8 R173: Genesis VDP V-INT/ODD status fidelity

## Provenance

Direct parent: **R172 `c2d773e`**. Only native VDP host-interface, its call at the original VBlank boundary, new tests, Makefile and this handoff were edited. The recovered original 68000/Z80 routines and original R91 C files were not edited. The provided source bundle includes the complete R172-derived Git history and both newly rebuilt Linux executables, without a retail ROM.

## R173 corrections

1. **V-INT occurrence, status bit 7 (`$0080`).** Previously the host VDP always returned zero for this flag. The native VDP model now sets it at the original VBlank event regardless of VDP register #1's IRQ-enable bit, and clears the occurrence flag after a status-port read. This is distinct from CPU IRQ request/acknowledge state, which R173 does not attempt to schedule differently.
2. **ODD field, status bit 4 (`$0010`).** When VDP register #12 enables interlace (`$02`), successive VBlank events alternate odd and even field state. Non-interlaced display does not advertise an odd field. This is **status** fidelity; rendering interlaced output is not implemented by this change.
3. **68000 read lanes and command cancellation.** The existing C00004/C00006 status-port paths retain their 8-bit/16-bit behavior; the existing status-read cancellation of a partial VDP command remains intact.
4. **No gameplay/audio timing edits.** The original VBlank interrupt handler dispatch, DMA, FIFO reporting, gameplay simulation, PC controls, smooth presentation, audio and cheat settings were not modified.

## Validation

- New ROM-independent GCC/Clang unit tests: VINT occurring with CPU IRQ disabled, read-to-clear behavior, consecutive VBlank transitions, interlace field parity, return to non-interlace, and partial VDP command cancellation.
- New ROM-independent GCC/Clang original-68000-bus tests: high/low status byte lanes, C00004/C00006 mirrored ports, read-to-clear and field parity.
- GCC AddressSanitizer/UndefinedBehaviorSanitizer on standalone new unit tests.
- Inherited R165–R172 tests and both full Linux builds (see recorded build logs / release manifest).

**Boundary:** This is not cycle-perfect Genesis VDP emulation. Horizontal interrupts, separate interrupt acknowledge timing, FIFO contention, scanline-accurate status changes, sprite collision/overflow, interlaced graphics and retail-ROM/hardware differential remain unverified or incomplete. In particular, the reconstructed main CPU's VBlank event is approximate in 68K cycles, as documented in R172.

## Hardware references

- Charles MacDonald, Genesis VDP notes, status and interrupts: https://www.neperos.com/article/picoxo1fc33c8979
- Genesis Plus GX (`core/system.c`, `core/vdp_ctrl.c`), VINT occurrence and interlaced field progression: https://github.com/ekeeke/Genesis-Plus-GX
- Genesis Software Manual, VDP status register: https://fabiensanglard.net/another_world_polygons_Genesis/GenesisSoftwareManual.pdf
- Hardware test discussions: https://gendev.spritesmind.net/forum/viewtopic.php?t=787

## Rebuild / test

```sh
make -j4 all
make -j4 test-r173-status test-r173-game \
  test-r172-beam test-r172-game test-r171-ports test-r171-game \
  test-r170-ports test-r170-game test-r169-dma test-r169-game \
  test-r168-shadow test-r167-vdp test-r166-smooth test-r165-cheats \
  test-native-original-menu
# Original retail cartridge not included:
make test ROM=/path/to/your/verified/retail/ZeroTolerance.rom
```
