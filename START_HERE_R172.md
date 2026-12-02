# Zero Tolerance RE #8 R172 — start here

**Current baseline:** R172; **direct parent** R171 `bcb051c`.

This revision corrects the native playable 68000 VDP H/V counter and
HBlank/VBlank status modeling. It includes source, tests, full Git history,
and rebuilt Linux GCC (`build/zt_pc`) and Clang (`build/zt_pc_clang`) builds.

Read `R172_STATUS.md` for implementation scope, test results and limitations.
Original ROM is not included. Do not substitute an older R171 executable.
For the next revision, continue from this Git HEAD and preserve all working
R165–R171 behavior. ROM/hardware validation remains pending.
