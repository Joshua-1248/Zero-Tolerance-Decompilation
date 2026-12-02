# Zero Tolerance — RE #8 R175: Genesis VDP H-INT Line Counter (ROM-independent)

## Source provenance

Direct parent: **R174 `c82bfc3`**. This step extends the host-side Genesis Mode-5 VDP model with the missing register-10 horizontal interrupt countdown and latched pending state. No original 68000/Z80 reconstruction, original R91 C translation, cheats, controls, audio model, or modern renderer has been rewritten. The complete no-ROM source tree and Linux GCC/Clang binaries are delivered together.

## Implemented in R175

1. **Register-10 H-INT countdown.** During visible scanlines, a nonzero counter decrements once per scanline. A zero counter generates an H-INT request and reloads the current register-10 value; N schedules an event every N+1 active lines (e.g. 2 = every third line). A change to register 10 takes effect at the *next reload*, not retroactively.
2. **Independent H-INT pending latch.** Requests are recorded even if register 0 bit 4 disables level-4 interrupts. A separate `zt_native_menu_vdp_hint_irq()` reports the requested level-4 line after applying the enable gate. `zt_native_menu_vdp_hint_ack()` clears the latch; ordinary VDP status-port reads do not.
3. **VBlank boundary.** The VDP finishes any unprocessed visible lines on entry to VBlank, accounts for the H-INT counter's zero test on the first VBlank line, and reloads the counter for the next active frame. VBlank lines do not continuously clock the H-INT counter.
4. **Gameplay-adapter integration.** Original 68000 VDP port accesses advance this model to the same approximate NTSC beam position already used by R172. Register writes synchronize the old countdown before changing the reload value. Optional high-refresh PC presentation never updates H-INT.
5. **No fake interrupt handler.** The current native generated 68000 runtime contains only the reconstructed level-6 VBlank exception handler; the retail game's level-4 handler and vector are **not** integrated. R175 does **not** yet actually dispatch the level-4 exception into the game; pending, countdown, enable, and ack are exposed for that future work. This intentionally avoids redirecting execution to fabricated game code.

## Verification

- GCC and Clang ROM-independent R175 line-counter tests, including count/reload, status-read persistence, acknowledge, enable gating, register-10 changes midframe, H32/H40, 224/240 visible lines, and disabled display.
- AddressSanitizer + UndefinedBehaviorSanitizer on R175 VDP unit tests for both toolchains.
- Original 68000 I/O-path R175 integration tests: H/V port polling and register writes synchronize the H-INT counter.
- Inherited R165–R174 tests for controls, cheats, smooth presentation, VDP/window/SH, DMA, control/data/status ports, H/V beam, sprites and original menu.
- Rebuilt GCC + Clang native Linux executables. Specific per-command results are captured in the accompanying build log when available.

## Honest limitations

- **Not yet full horizontal interrupt CPU delivery.** The original 68000 level-4 handler must be recovered and routed by its real retail ROM vector before taking exceptions. This matters for any raster interrupt effects used by the original game.
- **Not cycle-exact.** R172's synthetic beam is approximate. H-INT phase relative to horizontal blanking, CPU instructions, and VDP slots has not been validated against real hardware; FIFO, DMA bus stalls, and mid-scanline changes remain unmodeled.
- **No retail-ROM differential** was performed in this pass. ROM is not distributed, and complete 1:1 fidelity is not asserted.

## Primary external hardware references

- Genesis Plus GX `core/system.c` active display H-counter decrement/reload and first VBlank-line pending behavior: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/system.c
- Sega Genesis Technical Overview — H-INT register 10, every N+1 scanlines: https://segaretro.org/images/1/18/GenesisTechnicalOverview.pdf

The implementation is independently authored; no emulator source is copied.

## Build and test

```sh
make -j8 all
make -j8 test-r175-hint test-r175-game test-r174-sprite test-r174-game \
    test-r173-status test-r172-beam test-r171-ports test-r170-ports \
    test-r169-dma test-r168-shadow test-r167-vdp test-r166-smooth \
    test-r165-cheats test-native-original-menu
# Optional retail-ROM comparison (ROM not in package):
make test ROM=/your/private/ZeroTolerance.rom
```
