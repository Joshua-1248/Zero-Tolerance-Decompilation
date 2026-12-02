# RE #18 R528 — shared ray return and live BZT continuation

One shared engine remains the primary architectural goal. Common code stays in `src/`; only cartridge-specific code goes in `src/bzt/`. ZTU is untouched and excluded.

## Implemented

The ordinary BZT renderer invokes its ray body through BSR.W at `$C254` (target `$C3AA`), which leaves `$C258` as the return address. Four ordinary face handlers tail-branch into `$D276`; projection uses `JMP (A5)` at `$D4E0` (A5 = `$D4E4`), not a subroutine call. The ordinary projection rejection, clipped/empty/normal-span RTS and all four grid-exit/duplicate-hit RTS addresses are therefore valid continuations for the supported direct path. `verification/r528/audit_return.py` checks both ROM identities, the face tail branches, projection JMP, all seven RTS opcodes, all eight duplicate-hit branches, and the complete stride/limit sequence. No nested neighboring-face or shape-special paths are inferred to be complete.

`src/native_shared_ray_enum_r527.h` now exposes the shared return sequence (advance, compare, signed branch), with an optional A6-relative stride load preserving D3 and instruction flag/timing semantics. The unsplit retail gameplay path and both presentation loop paths reuse it; the split retail entry still uses the same constituent primitives so the original entry boundaries remain. BZT's cold adapter uses the common code with `$FF5EC2` and the existing angle preparation and rendering operations. It advances on proven RTS sites only, including ordinary duplicate hits and early clipping exits. It stops on unsupported paths; a zero/oversized stride or unknown return PC is rejected. This is not a fully unified orchestration or gameplay pipeline; the temporary BZT adapter remains in `src/bzt/`.

All five July prototype character starts, on GCC and Clang, now return from 64 rays and stop at `$C3AA` for ray index 64, angle 0. Original zero-angle branch enters `$C3F0` (retail `$BCD6`); the cardinal paths are the next integration target. The actual initial raster has 6,880 nonzero bytes and 86 nonzero depth entries (FNV-1a `08a46f01`), versus 3,520 bytes/44 entries in R527. First-hit bookkeeping remains available as diagnostics. No complete gameplay viewport is displayed; audio remains silent, and BZT remains unplayable.

## Verification

- `verification/r528/run_ray_return.sh`: 196,608 state/timing comparisons per compiler, 14 ordinary RTS continuation/loop exit cases, four guard cases. Clang ASan/UBSan passes for the isolated helper and adapter (linked view object not instrumented).
- Genuine retail and July ROM hashes verified. R527 angle/counter checks and R521 cross-ROM columns pass. New cold-start test supersedes historical R519 first-wall-only assertion in the full regression runner; the old test is retained for history. Ten cold-start outputs match the new raster checksum and exact boundary.
- Fresh production GCC and Clang binaries built using retained unchanged object cache; modified renderer objects and production executables rebuilt. Both report R528. Source generator retains 269 indirect-transfer guards. Both campaigns' menu SHA-256 hashes match R527. `original_c/` unchanged and layout guard passes. See source-delta and regression logs for exact validation scope. No independent cycle-exact hardware validation or interactive play testing.

## Reproduce
```
make -j4 all
make check-bzt-layout
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/july.bin
python3 verification/r528/audit_return.py "$ZT_ROM" "$BZT_3M"
bash verification/r528/run_ray_return.sh
bash verification/r527/run_ray_enum.sh
bash verification/r521/run_cross_rom.sh
bash verification/r519/run_tests.sh
```

The final full regression suite finished with exit 0, including both native death/respawn checks, bot navigation, floor transitions and triangle routes. An initial compile failure in the new cold-start test (hex-literal tokenization) was fixed before the final run.
