# Zero Tolerance — RE #8 R181: Mode-5 Sprite Attribute Table write-through cache

## Source baseline

Direct parent: **R180 `4ddc234`**. This revision changes only the native 68000/VDP host adapter, its unit/integration tests, Makefile targets, documentation and freshly rebuilt Linux executables. The generated original 68000 and Z80 game-code files and the SHA-exact R91 recovered original C remain unmodified. Modern Controls, Smooth Presentation, cheats, audio and the experimental Window-Resolution 3D feature are preserved.

## Hardware behavior corrected

Original Mode-5 Genesis hardware stores the first two words of each SAT entry (sprite Y coordinate, size, and chain link) in a write-through internal SAT cache. Sprite tile attributes and horizontal X position are fetched from VRAM separately. Previously, the native compositor read all four sprite words directly from VRAM.

R181 adds an 80-entry, four-byte-per-entry internal cache to `ZTNativeMenuVDP`. VDP-data-port writes and all implemented VRAM DMA variants (68000-source, fill, byte-copy) update SAT cache fields when the selected SAT address is written. Both scanline collision/overflow evaluation and normal/shadow-highlight display resolve Y, size, and links from the cache after activation; X position and tile attributes remain live VRAM reads. Existing base address and H32/H40 index bounds are preserved.

References:
- https://plutiedev.com/mirror/kabuto-hardware-notes (sprite table write-through cache)
- https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c (cached SAT parsing)
- https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c (SAT cache hardware model)

## Compatibility and limitations

Direct-VRAM synthetic fixtures historically seed `vram[]` directly without emulating CPU memory writes. To preserve their coverage, R181 starts the SAT cache at the first emulated SAT write. Before that point, it reads raw VRAM as the legacy host adapter did. On first activation, the cache is seeded from the currently selected SAT in VRAM, and is then maintained strictly by the emulated VDP writes. This initialization compromise is **not** an assertion of exact power-on SRAM or mid-scanline SAT-fetch timing.

This change does **not** implement the exact timing of the SAT internal RAM, all corner cases of changing SAT base during active display, 68000 FIFO stalls or DMA bus-slot arbitration. The original game-specific level-4 interrupt handler still needs ROM-backed verification. The retail ROM was not present for an in-game differential; no exact cartridge parity claim is made.

## Tests performed

- `make -j2 all`: **PASS GCC and Clang**, source-linked with original untouched generated game objects. Both executables freshly rebuilt.
- `make -j2 test-r181-sat`: **PASS GCC and Clang**, including original SAT fields, post-write VRAM aliasing, live sprite X, CPU data writes, 68000-source DMA, DMA copy and DMA fill.
- `make -j2 test-r181-game`: **PASS GCC and Clang**, using the reconstructed original 68000 control/data ports and CPU RAM DMA path.
- R181 standalone SAT tests under **GCC and Clang ASan + UBSan**: **PASS**.
- Selected inherited ROM-independent tests: **PASS** under both compilers for the R166–R180 VDP, H-INT, sprite, scene/render compatibility, gameplay-VDP I/O and presentation paths.
- No ROM-based gameplay/visual differential, cartridge initialization, full-cycle FIFO, or live X11 gameplay session was performed.

## Build

```sh
make -j2 all
make test-r181-sat test-r181-game
# ROM-dependent original-game validation (requires separately owned cartridge dump):
make test ROM=/private/path/ZeroTolerance.rom
```

The release archive is **source + preserved Git history + rebuilt GCC and Clang Linux executables**. No retail cartridge ROM is distributed.
