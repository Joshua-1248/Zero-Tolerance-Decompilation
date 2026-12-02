# Zero Tolerance — RE #8 R174 start here

**Use R174, not R173/R164:** directly based on `7696893` (R173). Corrects the R173 wrong VINT read-clear rule and reimplements logical Genesis sprite collision and overflow status.

The complete no-ROM source and Git history are included, as well as two rebuilt Linux binaries in the root (`zt_pc` GCC and `zt_pc_clang` Clang) and build directory. You must supply your own retail Sega Genesis Zero Tolerance ROM.

See `R174_STATUS.md` for exact implementation, references, compiler validation, and remaining timing limitations.

Do not mistake a passing ROM-independent hardware-model test for proof of original-hardware cycle or complete retail-ROM parity.
