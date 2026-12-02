# Zero Tolerance (Sega Genesis) — RE #8 R186: Linked Sprite Cycles

## Scope and ancestry

- Direct parent: R185, Git commit `d022a46`.
- Target: **original Sega Mega Drive/Genesis VDP Mode-5 Sprite Attribute Table (SAT) link traversal**, not a PC enhancement.
- This revision changes only the host-native VDP adapter, its tests, and build/release documentation. The reconstructed original 68000/Z80 source and generated register-level game modules remain untouched.

## Verified R185 discrepancy

`src/native_menu_vdp.c` used `visited[80]` to stop traversal of a SAT linked list as soon as a sprite index recurred. The real Mode-5 VDP follows a link even if an entry was already encountered; it terminates on a zero link, an invalid out-of-range link, or after at most 64 (H32) / 80 (H40) scanned entries. Cycles therefore can cause the same sprite to be parsed repeatedly. This can change the sprite-overflow and sprite-collision status flags.

The R186 regression **fails against the unmodified R185 VDP** (missing overflow in H32) and passes after the correction.

## R186 change

- Removed the software `visited[]` short-circuit from `zt_vdp_sprite_line()`.
- Preserved the hardware-bounded maximum traversal count of 64 entries in H32 and 80 in H40.
- Continued to terminate when link 0 or an out-of-range link is encountered.
- Preserved SAT cache behavior, sprite rasterization, priority, and Mode-2 8x16 rendering.
- CPU-time sprite collision/overflow and native host raster share this parsing function.

## Evidence

- Kabuto, *Sega Mega Drive/Genesis hardware notes* (Plutiedev mirror), Sprite Attribute Table: the VDP can loop through the linked list for at most 80/64 entries and render a linked sprite multiple times: https://www.plutiedev.com/mirror/kabuto-hardware-notes
- Genesis Plus GX `core/vdp_render.c`, `parse_satb_m5()` / `parse_satb_m5_im2()` use a decrementing `total` bound and link 0 / out-of-range termination, without visited-entry filtering: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c
- No third-party emulator code has been copied into the port.

## Validation

- `make test-r186-sat-cycles`: synthetic self-loop; two-entry loop; normal link-0 termination; out-of-range H32/H40 link termination; off-screen cyclic links; SCOL/SOVR latching and read-to-clear behavior; standard and IM2, H32 and H40.
- GCC and Clang `-O2 -Wall -Wextra -Werror -pedantic` test runs; GCC/Clang ASan + UBSan.
- Inherited ROM-independent native graphics, VDP status, DMA, scroll, interlace, audio chip, cheat and Smooth Presentation tests.
- Both full Linux executables rebuilt with GCC and Clang. Original-68000 CPU bus integration tests R169/R170/R171/R172/R173/R174/R175/R177/R178/R181 passed under both GCC and Clang.
- Original retail-ROM frame/gameplay differential testing **not performed**; no retail game ROM is included or distributed.

## Remaining hardware work

The original 68000 level-4 handler, within-scanline VDP sprite fetches, FIFO slots and DMA-related CPU stalls, and complete hardware differential validation are not implemented in this revision. The software's scanline sprite evaluation remains an approximation where CPU/VDP timing details are undocumented. This change does not establish 1:1 runtime parity.
