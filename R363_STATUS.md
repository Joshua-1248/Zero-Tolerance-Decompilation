# R363 — all-level and full-intro indirect-control-flow verification

This is a **verification-only source revision** of R362. The inherited production executables are unchanged and still identify as R362. No new gameplay defect was reproduced; there is no production patch in this sweep. All previous stack and presentation corrections remain intact.

## Tests

- New test-only fixture `tests/test_r363_floor_edges.c` selects each of 48 map slots through the retail roster level selector, then runs 420 VBlanks of ordinary pad inputs (movement, turning, firing, map input and idle). No gameplay RAM is modified after selection. No-clipping is off. A 512 KiB worker stack is used; each completed case requires more than 128 KiB observed free stack. This is not a full completion of each level.
- Both compilers completed all 48 slots, 20,160 post-initialization VBlanks each. The CPU-state digest includes RAM, registers, cycle and instruction counts and IRQ PC. Per-case state checksums and indirect-edge counters match exactly between GCC and Clang. Lowest sampled free stack: GCC 503983 bytes, Clang 505719 bytes. Each compiler recorded 667528 transfers including startup, covering 130 sites and 1265 unique edges.
- New `tests/test_r363_full_intro.c` uses the full original intro (all four recorded stages) and actual roster input to select all five characters in independent runs, with 600 subsequent VBlanks each. Both compilers passed all five; state digests and edge counters match. Each recorded 349886 transfers including startup, covering 120 sites and 192 edges. Minimum free stack: GCC 506143, Clang 507223 bytes.
- Total new runs: 53 per compiler; 23160 post-initialization VBlanks and 1017414 recorded transfers per compiler. Every case exited successfully without a native CPU fault or stack reserve fault.

## Combined historical census

- Baseline R362: 91/179 sites, 339 distinct source-to-target pairs, 131278 transfers per compiler.
- Combined R362 + R363: 137/179 sites (62 JMP, 75 JSR), 1468 distinct pairs, 1148692 transfers per compiler. 46 additional sites and 1129 additional pairs. 42 sites remain unobserved. All observed sources and targets were checked against the inventory and generated native dispatch switch.
- The 106 new test runs observed 2034828 transfers across both compilers. They use the same production CPU objects as R362 plus the existing test-only observer. This census is not a proof of all possible runtime targets or stack safety. Tests are short post-initialization samples and not extended complete campaigns. No new X11, physical hardware, or long-duration idle soak was run in this revision; R362's earlier idle evidence remains inherited.

## Reproducibility

Run `bash verification/r363/reproduce.sh '/path/Zero Tolerance.bin' /path/to/logs` from the source root. The fixtures and individual cases were executed using the existing R362 build objects; the consolidated reproduction script was syntax-checked but not rerun end-to-end. Raw logs, individual exit codes, compiler invocations, and the merged JSON census are in `verification/r363/`. No private ROM or quicksave is distributed.
