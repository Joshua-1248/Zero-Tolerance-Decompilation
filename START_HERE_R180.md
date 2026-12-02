# Zero Tolerance RE #8 — R180 handoff

- **Parent:** R179 `8193e26` (native Genesis Mode-5 sprite table capacity and alignment).
- **New work:** Mode-5 display-enable/backdrop blanking (register 1 bit 6), leftmost eight-pixel blanking (register 0 bit 5), including shadow/highlight mode.
- **Scope:** native host VDP rendering only; all recovered 68000/Z80 code, gameplay and host enhancements untouched.
- **Validation:** GCC/Clang full builds, standalone R180 regression, both sanitizers on VDP code, and selected inherited ROM-independent tests pass.
- **Limitations:** NO ROM-backed visual differential or cartridge gameplay test; level-4 CPU interrupt handler remains unverified, FIFO/DMA stalls and midscanline effects remain incomplete.
- **Build:** `make -j4 all && make test-r180-display`.
- **ROM:** Not included; the user provides original cartridge data privately if needed.

For detailed validation and source references read `R180_STATUS.md`.
