# RE #8 — R177 original CPU-timed VDP raster event fidelity

- Direct continuation of **R176 (`8dd8bff`)**. See `R177_STATUS.md` for scope and limitations.
- Retains R176 experimental Window-Resolution 3D opt-in, Smooth Presentation, cheats, original frontend/audio, and all earlier VDP functionality.
- CPU-time H-INT count now advances from the original reconstructed 68000 instruction stream instead of only VDP port accesses. No invented level-4 interrupt handler is inserted.
- ROM-free check: `make test-r177-raster`.
- Rebuild: `make -j4 all` for both Linux GCC and Clang.
- Use an unchanged private retail Genesis ROM to play the original game. No ROM is included.
- This is an independently authored native host/hardware adapter correction, not yet a cycle-perfect emulation claim.
