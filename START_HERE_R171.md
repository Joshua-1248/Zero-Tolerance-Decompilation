# Zero Tolerance — RE #8 R171

**Use this R171 complete-source release as the new baseline, not R170 or earlier.**

This is a direct, additive source change to R170 (`b9b51f8`). It corrects
Genesis VDP data-port read-mode writes, VSRAM aliasing, byte VRAM read code
`$0C`, and playable CPU byte reads. Original recovered game code and modern
PC enhancements remain intact.

See `R171_STATUS.md` for coverage, documented hardware references, and
remaining fidelity limitations. No Sega Genesis ROM is included.

Rebuild from the included sources with `make -j2 all`; use the ROM-independent
`make test-r171-ports test-r171-game` checks before external ROM gameplay tests.
