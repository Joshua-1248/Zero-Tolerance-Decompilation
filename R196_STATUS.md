# Zero Tolerance RE #9 — R196 internal DMA bus mapping

Parent: local R195 `3b3d7fe`, recovered R194 source checkpoint `0baab7f` (original R194 upstream identity `14faa01`). R196 changes only the native adapter, CLI revision identification, tests, build target and documentation. The 59 original C files and three generated original-game translation modules are unchanged from R177.

## Changes
VDP DMA source reads at $A00000–$A0FFFF now select work RAM or all-ones according to the modeled Z80 bus grant and reset state. $A10000–$A1001F samples the existing I/O byte model and drives the result onto both lanes. $A10020–$A1FFFF uses work RAM rather than the ordinary CPU register map. The existing 128 KiB source-bank wrap is preserved. The ordinary CPU bus and audio driver are unchanged. Reference: https://raw.githubusercontent.com/ekeeke/Genesis-Plus-GX/master/core/vdp_ctrl.c (vdp_dma_68k_io). Independently authored implementation.

The CLI adds `--version`, reporting R196 without requiring a ROM.

## Verification
The R196 test fails against the R195 adapter, passes under GCC and Clang, and covers timed and untimed DMA, all four modeled grant/reset combinations, YM-area bypass, controller and version byte duplication, remaining I/O aliases, and both boundary crossings. R193 and R194 integration tests pass under both compilers; R194 and R195 standalone DMA tests pass under both compilers. Clang ASan/UBSan passes for instrumented host code; generated objects are not instrumented. See R196_TEST_LOG.txt. Both freshly linked x86-64 Linux executables identify themselves as R196. No retail ROM was available for gameplay testing.

## Build settings and limitations
Both executables use the normal `-O2 -g` host and original C library flags, with X11 support and dynamically linked Linux dependencies (including libcrypto.so.3 and libX11.so.6). The very large generated game/view modules were compiled at `-O0` instead of the default `-O1` to complete the build in available resources. Clang's generated Z80 module also uses `-O0`; GCC's unchanged generated Z80 object was reused from the R195 `-O1` build. The default Makefile flags are unchanged. This is a functional development build; no performance parity is claimed. To rebuild at the default optimization level use `make clean && make -j2 all`; for lower-resource generated code use `make -j2 R158_GEN_CFLAGS='-O0 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc' all` after cleaning. The latter compiles all three generated modules at -O0.

The I/O-chip model still has unimplemented registers and the actual electrical bus contention can vary. Bus grant timing is still modeled by existing host flags, not electrically exact. Long DMA stalls across frame boundaries, exact refresh slot placement, real ROM/hardware comparison, and full enhancement parity remain outstanding. No performance benchmark or full ROM-dependent suite was run. The ZIP contains the full tracked source tree and new binaries, not old binaries or the retail ROM; the local Git history is preserved in the working repository, not included in the ZIP.
