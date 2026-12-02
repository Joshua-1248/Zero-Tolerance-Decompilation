# Zero Tolerance — RE #8 / R193 FULL SWEEP

**Previous:** R192 `2d92e24` • **New:** R193 (current Git HEAD).

## Build

```sh
make -j6 all
./build/zt_pc          # GCC build; expects your privately supplied legitimate game data
./build/zt_pc_clang    # Clang build
```

The full ZIP also includes top-level `zt_pc` and `zt_pc_clang`, tracked original recovered source code, full `.git` history, and reusable 68000/Z80 build objects. No retail ROM is bundled.

## What changed

Timed VRAM Copy now uses two real VDP access slots per byte: read source, latch byte, write destination. The original reconstructed 68000 starts Copy at the second CTRL word; subsequent DMA bytes and DMA Busy are visible over time. Previous R192 Fill/FIFO and all optional PC enhancements are preserved.

## Tests

```sh
make -j6 test-r193-copy test-r193-game
make -j6 test-r192-fifo test-r192-game test-r189-fifo test-r189-game
```

Read `R193_STATUS.md` for the **full sweep matrix**, source-fidelity boundaries, known missing original interrupt/CPU DMA paths, and hardware references. This is not claimed to be fully 1:1 with a retail cartridge until ROM-backed comparison is available.
