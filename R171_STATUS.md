# Zero Tolerance RE #8 — R171: Genesis Mode-5 VDP data-port fidelity

## Parent and scope

* **Direct parent:** R170 Git commit `b9b51f8` (VDP control-port fidelity).
* No retail ROM is included; recovered original C sources, generated original
  Motorola 68000/Z80 game-code modules, and PC gameplay enhancements are unchanged.
* Changes are limited to native Mode-5 VDP data-port read/write handling and
  the playable 68000 I/O adapter, plus ROM-independent regression tests.

## Hardware/adapter corrections

1. A data-port WRITE issued when the VDP has a READ command now increments
   the VDP address by register 15 without changing VRAM/CRAM/VSRAM contents.
   This is the behavior described by Sega's Genesis development manual,
   §4 VDP and 68000 commands, including its warning on read/modify/write
   instructions that target VRAM. In R170 this was counted as an unsupported
   command and returned without advancing the address.
2. Mode-5 VSRAM READs from the unavailable $50–$7E region alias the first
   VSRAM entry instead of returning zero, following the Genesis Plus GX
   `vdp_68k_data_r_m5()` implementation. The 11 defined bits of the returned
   value are retained; unmodeled FIFO/open-bus upper bits are currently zero.
3. Added the undocumented Mode-5 VRAM byte-read command $0C: it returns the
   VRAM byte at `(address ^ 1)` in the low 8 bits. Undefined high bus bits
   remain zero until FIFO/open-bus emulation exists.
4. The playable original-game 68000 memory-I/O path now selects the proper
   high or low data-port byte on a byte-sized read based on the CPU address's
   low bit. Each byte read consumes exactly one VDP data-port word access.

## Validation and limitations

* **PASS:** full `make -j4 all` native GCC and Clang builds; both output
  executables rebuilt from this source tree.
* **PASS:** `test-r171-ports` and `test-r171-game` GCC/Clang; `test-r170-ports`
  and `test-r170-game`; `test-r169-dma` and `test-r169-game`; R168
  shadow/highlight; R167 VDP/unchanged frame tests; R166 smooth presentation;
  R165 cheats.
* **PASS:** original Genesis menu VDP and original native startup tests under
  GCC and Clang (`test-native-original-menu`).
* **PASS:** standalone R171 VDP data-port test built and run with
  GCC AddressSanitizer + UndefinedBehaviorSanitizer.

* New R171 ROM-independent data-port model tests and playable 68000 bus tests
  exercise first/second data byte lanes, address increment/wrap, VSRAM aliasing,
  undocumented byte reads, and the no-write effect of read-mode writes.
* The R170 control/status behavior, R169 DMA, R168 shadow/highlight, R167
  compositor, R166 presentation, and R165 cheat/control features are retained.
* This **does not** add a speculative VRAM prefetch queue to normal Mode-5
  68000 reads: Genesis Plus GX handles those reads at the current address.
* Still **not** cycle-exact: FIFO timing, open-bus bits, DMA bus stalls,
  mid-scanline VDP changes, and remaining audio/hardware timing are open.
* No verified retail ROM is supplied for frame-accurate cartridge comparisons.
  End-to-end 1:1 gameplay/audio fidelity remains unverified.

## Reference sources

* Sega, *Genesis Software Development Manual* v2.0 (1991-07-09), section 4:
  https://gendev.spritesmind.net/files/md/tech/Genesis%20Software%20Development%20Manual%20%5BVersion%202.0%5D%20%5B1991-07-09%5D.pdf
* Charles MacDonald, *Genesis VDP documentation*, section 7:
  https://www.neperos.com/article/picoxo1fc33c8979
* Genesis Plus GX, `core/vdp_ctrl.c`, `vdp_68k_data_r_m5()`:
  https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c

## Build

```
make -j2 all
make test-r171-ports test-r171-game test-r170-ports test-r170-game \
  test-r169-dma test-r169-game test-r168-shadow test-r167-vdp \
  test-r166-smooth test-r165-cheats
make test ROM=/path/to/your/verified/retail_rom
```

Output native Linux executables: `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang).
