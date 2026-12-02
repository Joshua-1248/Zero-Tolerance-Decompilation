# Zero Tolerance RE #6 R146 — native GCC/Clang source handoff

Start with `R146_FULL_SWEEP_STATUS.md` for exact accomplishments, verified tests and remaining blockers.

## Build and test

Both `zt_pc` (GCC) and `zt_pc_clang` (Clang) use native C. They require the user's original retail ROM next to the executable, detected by SHA-256, or `--rom /path/to/rom`.

```
make clean
make -j8 all
make -j8 test ROM='/path/to/original/Zero Tolerance.bin'
```

The **normal launch is not a playable game** and `--preview-menu` is a diagnostic Marine-character screen, not the original power-on title. Avoid asking the user to test unfinished startup repeatedly.

## Implementation notes

R146 extends R145 by importing the two unmodified R91 controller source/header files and implementing source-backed native `$000804` sampling via host 3-button Genesis I/O. Normal startup completes 26 original recovered callback invocations and the first controller frame; a genuine Up press exposes `$0C615A` (original sound handler). The following graphics animation handlers and persistent loop are not integrated.

Do not turn this into a fabricated PC menu, skip original sound events silently, or claim that the existing diagnostic viewport is the actual first-person renderer.
