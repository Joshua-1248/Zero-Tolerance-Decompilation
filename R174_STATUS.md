# Zero Tolerance — RE #8 R174: Genesis Mode-5 Sprite Status and 68000 VINT Acknowledge

## Source provenance

Direct parent: **R173 `7696893`**. This release corrects a specific incorrect R173 vertical-interrupt status assumption and adds sprite-status calculation to the native VDP adapter. It does **not** replace the original 68000/Z80 game logic, original R91 C files, Modern controls, sound engine, cheats, or existing PC enhancements. Includes full Git history and separately rebuilt GCC/Clang Linux executables; excludes retail cartridge ROM.

## Verified changes

1. **Vertical-interrupt status flag D7 ($0080)** — Mode-5 68000 VDP control-port reads **do not** clear this flag. Genesis Plus GX's 68K status path clears only sprite overflow/collision (`$0060`); its level-6 IRQ acknowledgment clears vertical-interrupt pending (`$0080`). R173 had incorrectly cleared D7 on status reads. R174 uses an explicit VINT-ack operation at the existing reconstructed CPU level-6 dispatch, without changing its timing. The flag can be observed while CPU VINT is disabled.
2. **Sprite collision D5 ($0020)** — The native VDP now detects overlapping nonzero sprite pixels using original VRAM patterns and linked SAT order, regardless of tile priority. Fully transparent sprite pixels do not produce collisions.
3. **Sprite overflow D6 ($0040)** — Reports more than 16 sprites on a line in H32 or more than 20 in H40. The existing display's sprite limits/masking are unchanged.
4. **Read-to-clear sprite flags** — Reading the 68000 VDP status port clears D5/D6 while leaving D7 untouched; a completed later scanline can set D5/D6 again. Both $C00004 and its mirrored address retain original byte-lane handling and command cancellation.
5. **No presentation-triggered VDP events** — Sprite-status scanlines are evaluated through the native 68000 I/O path, not through optional high-refresh host frame rendering. Original VBlank handling finishes pending lines and starts a new scanline scan; the host redraw rate cannot multiply collision events.
6. **Display disabled** — Mode-5 sprite events are not generated while VDP display output is disabled.

## Validation performed

- GCC and Clang full native Linux builds: PASS.
- New standalone sprite/VINT status tests: PASS GCC/Clang, including ASan+UBSan on each compiler.
- New original 68000 I/O integration tests: PASS GCC/Clang, including display-position scanline advance, D5 read-to-clear, and D7 level-6 acknowledge.
- Original R173 tests corrected to require hardware-accurate acknowledge semantics, passing on both compilers.
- Inherited R172 beam, R171 data-port, R170 control-port, R169 DMA, R168 shadow/highlight, R167 original Genesis rendering, R166 smooth-presentation, R165 cheats/knockback, and original-menu/VDP tests: PASS GCC/Clang.
- Original R91 C and recovered original-game generated 68000/Z80 source files: unmodified.

## Remaining fidelity gaps / precise limits

- This is **scanline-level logical status**, not cycle-exact sprite fetching. Raster location is derived from R172's approximate 68K-cycle beam. Partial-line sprite collisions, VRAM/SAT writes during a scanline, precise overflow timing, left/border behavior and sprite masking edge cases need genuine hardware captures or additional original-ROM differential verification.
- The original-game CPU's interrupt handler is reconstructed with approximate timing. Actual VINT acknowledge scheduling, enabling VINT midframe while pending, H-INT interrupt scheduling, VDP FIFO and DMA bus stalls remain incomplete.
- An original retail ROM is *not* supplied in this archive. No full retail-ROM gameplay differential was completed for R174; therefore no complete 1:1 parity claim is made.

## Primary references

- Genesis Plus GX VDP CPU interface, `core/vdp_ctrl.c`, particularly `vdp_68k_ctrl_r` (sprite flags cleared) and `vdp_68k_irq_ack` (VINT cleared): https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- Charles MacDonald's Genesis VDP notes, status bits 5-7 and per-line limits: https://www.neperos.com/article/picoxo1fc33c8979
- Sega Genesis Software Manual, VDP status: https://fabiensanglard.net/another_world_polygons_Genesis/GenesisSoftwareManual.pdf

No emulator source code was copied: only hardware behavior was referenced.

## Rebuild and tests

```sh
make -j8 all
make -j8 test-r174-sprite test-r174-game test-r173-status test-r173-game \
    test-r172-beam test-r172-game test-r171-ports test-r171-game \
    test-r170-ports test-r170-game test-r169-dma test-r169-game \
    test-r168-shadow test-r167-vdp test-r166-smooth test-r165-cheats \
    test-native-original-menu
# For original ROM differential, provide your own verified retail cartridge:
make test ROM=/path/to/your/retail/ZeroTolerance.rom
```
