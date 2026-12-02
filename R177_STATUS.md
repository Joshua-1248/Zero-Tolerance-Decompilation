# Zero Tolerance — RE #8 R177: original CPU-time VDP raster servicing

## Provenance

Direct parent: **R176 `8dd8bff`**. R177 refines the existing native 68000/VDP integration. All previously working X11 presentation, experimental Window-Resolution 3D, gameplay, cheats, controls, and audio remain in place. **No recovered original R91 C or generated 68000/Z80 routines were edited.** The change is in the CPU adapter, host VDP integration, and tests.

## Hardware-fidelity correction

R175 implemented the Genesis H-INT register-10 countdown but advanced it only on reads or writes of 68000 VDP registers, flushing the rest at VBlank. This meant extended original-game CPU arithmetic or branches without a VDP port access could run for many scanlines before the native H-INT pending state was updated.

R177 adds a scanline deadline to the **original reconstructed Motorola 68000 instruction-boundary STEP macro**. Every CPU step makes a cheap deadline comparison; when the next synthetic scanline boundary arrives, the game-host adapter advances the *same* R175 H-INT countdown and latches the pending interrupt. The scheduler uses the **same R172 H/V beam timebase** as VDP port reads, so there is no separate drift-prone clock. A long CPU step catches up any skipped visible scanlines; repeated VDP port reads remain idempotent. Independent X11 host refreshes do not advance hardware time or cause H-INT events.

The scheduler uses the existing approximate 128,005-cycle NTSC frame timing and is **not** cycle-exact hardware emulation. FIFO stalls, DMA bus blocking, individual 68K instruction timing and mid-scanline VDP register effects remain outside this revision. Do not imply the revised callback can be used to schedule a genuine 68000 IRQ4 exception without verifying the original retail vector and handler code.

**Level-4 CPU dispatch remains deliberately disabled.** The retail game's original level-4 interrupt handler (or lack thereof) has not been verified from a private retail dump and is not part of the generated original game routines. R177 updates *hardware pending state*, not the missing game exception handler. It does not invent an ISR or change game world logic.

## Test scope

- `make test-r177-raster`: both GCC and Clang link directly against the actual reconstructed CPU-host adapter. Tests show H-INT pending from CPU STEP only with **zero VDP I/O**, request intervals for register 10 = 2, register-0 enable gating, CPU acknowledge clearing, catch-up over a multiscannline instruction, host-refresh independence, and no CPU fault.
- `make test-r175-hint`, `test-r166-smooth`, and `test-r165-cheats`: inherited behavior stays intact.
- Additional inherited native hardware/game and presentation tests may be executed independently. See build log and final release notes for executed commands.

**ROM limitation:** no private retail Zero Tolerance ROM is bundled or available to run a live original-game differential test. Therefore the change is validated in the reconstructed host hardware model only, not certified against original cartridge timing.

## Build

```sh
make -j4 all
make test-r177-raster test-r175-hint test-r166-smooth test-r165-cheats
# Optional with your own original retail ROM:
make test ROM=/path/to/your/private/ZeroTolerance.bin
```

The output release contains a self-contained full-source Git archive and fresh Linux GCC/Clang executables; no cartridge ROM or original ROM capture is redistributed.
