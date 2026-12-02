# R167 — Continue from this source, not an older Zero Tolerance package

Source ancestry: R166 `c7296be` → R167 (see `git log`).
Read `R167_STATUS.md` for exact changes and limitations.
The entire original C restoration, fully reconstructed 68000/Z80 game, cheats,
frontend, controls, audio, and R166 smooth presentation are preserved.
This revision adds only Genesis VDP Window and independent column vertical
scroll to the host compositor and unit tests. Bring your own retail ROM.

Build: `make -j2 all`.
Test without ROM: `make test-r167-vdp`.
No original cartridge binary is included.
