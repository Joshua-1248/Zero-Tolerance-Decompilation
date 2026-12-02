# Zero Tolerance RE #8 — R169: Shared Genesis Mode-5 VDP DMA Semantics

## Provenance and scope

**Direct parent: R168 release commit `612c66f`**, retaining R168 source commit
`2cafe4f`, R167 `38db28f`, R166 `c7296be`, and R165 `4632568` in Git ancestry.
R169 changes the host/native VDP port decoder, 68000 bus bridge, the playable
original-game I/O adapter, and ROM-free regression tests. No recovered original
68000/Z80 generated C, original R91 C modules, campaign data, gameplay rules,
controls, cheats, audio-chip logic, or smooth presentation algorithms are edited.

## Reimplemented and corrected

- **68000 -> VDP memory DMA** on the completed two-word command when enabled
  (`VDP register 1, bit 4`): registers 19/20 define length in **words**;
  registers 21–23 define the original CPU-bus source, with 128-KiB source
  window wrapping, and register 15 defines VDP destination auto-increment.
  The same transfer engine is used by the standalone menu port and by the
  playable original-game I/O adapter. The CPU reader is supplied per request,
  so pointers to transient game state are never stored in the VDP snapshot.
- **VRAM DMA fill** (`register 23 bits 7:6 = 10`): command arms a fill; next
  data-port word starts it. Original starting address gets the **low byte**;
  its adjacent address and following auto-incremented adjacent positions get
  the **high byte**. Handles odd addresses and 16-bit address wrapping.
- **VRAM-to-VRAM DMA copy** (`register 23 bits 7:6 = 11`, command CD4/CD5 set):
  byte-by-byte source increment and independent destination auto-increment,
  with 64-KiB wrapping and sequential behavior for overlapping regions.
- **Length zero** is a 65,536-unit transfer (words for 68000 DMA, bytes for
  fill/copy). DMA completion clears length registers and advances source
  low/mid registers, following documented Genesis Plus GX behavior.
- **CRAM/VSRAM word addressing:** CRAM uses A7..A1; VSRAM's 40 accessible
  words are no longer spuriously aliased by modulo-80 at invalid addresses.
  Writes beyond the active VSRAM range are ignored. This corrects address
  decoding but does not model open-bus read values or analog circuitry.
- The original-game DMA duplication has been replaced by calls into the shared
  decoder, eliminating differences in the first fill word and source wrapping.
  The other gameplay code and original cartridge logic are unchanged.
- The adapter's 68000 DMA reader now recognizes RAM mirrors throughout
  `$E00000-$FFFFFF` (not just `$FF0000-$FFFFFF`).

## Tests run

- **PASS GCC and Clang:** `make test-r169-dma` (fill/copy/68000 DMA, odd
  addresses, overlap, 64-KiB wrapping, source window wrap, length zero,
  DMA-disabled normal writes, CRAM/VSRAM decoding).
- **PASS GCC and Clang:** `make test-r169-game` using the playable original-game
  68000 I/O write callbacks without a retail ROM (RAM-sourced DMA + fill/copy).
- **PASS GCC ASan + UBSan:** `build/test_r169_dma_san`.
- **PASS GCC and Clang:** all of `test-r168-shadow`, `test-r167-vdp`
  (including 8 R166 image-identity cases), `test-r166-smooth`,
  `test-r165-cheats`, `test-r159-host`, `test-r160-direct`,
  `test-r160-enhancements`, `test-r161-frame`, `test-r164-chips`,
  `test-r145`, `test-r158-runtime`; also the R138 native VDP port test.
- **PASS full native GCC + Clang** `make -j2 all`.

## Boundaries / future work

This is **logical VDP DMA transfer fidelity, not exact scanline/cycle timing**.
VDP FIFO slots, DMA busy/status transitions, CPU bus stalls, raster changes,
untested peripheral/open-bus DMA sources, exotic CRAM/VSRAM fill modes,
VDP word prefetch and console analog color/audio remain separate concerns.
No verified retail-ROM image was available here; no ROM-backed in-game
comparison or original-hardware differential was run. The previously reported
crouch-plus-damage crash is NOT claimed fixed. Complete 1:1 parity is not
established. No copyrighted retail ROM is distributed.

## Authoritative hardware references

- Charles MacDonald, *Sega Genesis VDP documentation*, revision 1.5f,
  sections 8–11 (VDP addressing and DMA).
- Sega, *Genesis Software Manual* / *Genesis Technical Overview* (DMA mode,
  source/length registers and auto-increment).
- Genesis Plus GX `core/vdp_ctrl.c` (source/length write-back semantics and
  hardware-informed special cases).

## Rebuild / verify

```sh
make -j2 all
make test-r169-dma test-r169-game test-r168-shadow test-r167-vdp \
  test-r166-smooth test-r165-cheats test-r164-chips test-r158-runtime
# Private, verified retail ROM needed for original-game verification:
make test ROM=/private/path/to/retail_zero_tolerance.rom
```

Distributable native binaries: `zt_pc` (GCC), `zt_pc_clang` (Clang).
