# Zero Tolerance — RE #8, R170: Original Genesis VDP control-port protocol

## Verified source ancestry

R170 continues **directly** from R169 Git commit `db66635d6594b687acbfccaffc932b2047234e3c`.
All previously recovered original `original_c/*` and reconstructed 68000/Z80 source is unchanged.
Both Linux native binaries were rebuilt from this exact tree with GCC and Clang.
No retail ROM is included.

## Changes

* A first word of a Genesis Mode-5 VDP control command immediately updates the
  address's A13..A0 and the command's CD1..CD0, retaining the old upper address
  and command bits until the second word. Previously, the full address/code only
  became visible after the second command word.
* A read of the control/status port cancels an incomplete two-word command,
  without rolling back those already-active low bits. Data-port access still
  clears the pending half-command latch.
* VDP register writes now recognize the documented don't-care bit 13 ($Axxx
  as well as $8xxx), and do not store values in nonexistent registers 24–31.
  Register writes reset the current data-port access code.
* The playable original-game 68000 I/O adapter uses the same status-port latch
  behavior. The status word now reports FIFO empty for its synchronously
  drained writes (bit 9) and pending DMA fill (bit 1), when applicable.
* No game logic, input controls, audio implementation, cheats, rendering,
  presentation interpolator, or DMA transfer rules were modified.

## Tested (ROM-independent)

* PASS full native Linux `make -j2 all` (GCC and Clang).
* PASS `make test-r170-ports test-r170-game` GCC and Clang, including tests of
  half-written commands, status reads, register writes and 68000 bus callbacks.
* PASS sanitizer build of new control-port tests (AddressSanitizer + UBSan).
* PASS earlier R169 DMA model and game I/O integration regressions, R168
  shadow/highlight, R167 Window/vertical scroll and unchanged frame renders,
  R166 smooth presentation, R165 cheats, R164 chips, controls, frame timing,
  native palette and original-game runtime tests.
* Source changes confined to `src/native_menu_vdp.c`, `src/native_menu_vdp.h`,
  `src/native_game_r158.c`, Makefile, two new tests and this release documentation.

## Fidelity limitations and follow-ups

These are **logical port-side-effect corrections**, NOT a cycle-exact VDP
implementation. The synchronous VDP adapter cannot accurately reproduce FIFO
full/empty transitions, active DMA bus stalls, mid-scanline VDP writes, precise
status-HBlank/VBlank timing, VRAM prefetch, or original analog output.
DMA fill reports busy while awaiting its seed word; synchronous completed DMA
reports idle. A retail-ROM differential gameplay test was **not performed**:
no verified retail ROM is available in this workspace. The crouch/damage crash
is **not claimed fixed**. Complete 1:1 game parity is **not verified**.

## Hardware references

* Charles MacDonald, *Sega Genesis VDP documentation*, revision 1.5f,
  section 7 (pending flag, register commands, control/data port rules):
  https://www.neperos.com/article/picoxo1fc33c8979
* Sega, *Genesis Software Manual*, VDP control port status and register format:
  https://nemesis.hacking-cult.org/MegaDrive/Documentation/GenesisSoftwareManual.pdf
* Genesis Plus GX, `core/vdp_ctrl.c` (`vdp_68k_ctrl_w`):
  https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c

## Build and tests

```sh
make -j2 all
make test-r170-ports test-r170-game test-r169-game test-r169-dma \
  test-r168-shadow test-r167-vdp test-r166-smooth test-r165-cheats
make test ROM=/path/to/your/verified/retail_rom
```

Native Linux binaries: `build/zt_pc` (GCC), `build/zt_pc_clang` (Clang).
