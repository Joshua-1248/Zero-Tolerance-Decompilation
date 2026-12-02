# Zero Tolerance — RE #8 R181

Start with `R181_STATUS.md` for the exact hardware fix, tests, caveats and build instructions. The R180 (`4ddc234`) code is the direct parent; R181 adds write-through Genesis Mode-5 SAT caching. All original 68000/Z80 code, PC features, and the R176 Window-Resolution 3D experimental option are preserved.

To rebuild: `make -j2 all`. To run ROM-independent tests: `make test-r181-sat test-r181-game`. For ROM-dependent comparisons you must provide your own verified retail ROM; no ROM is shipped.
