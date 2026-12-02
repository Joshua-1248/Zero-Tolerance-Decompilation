# R364 — Extended all-level native stability verification

Verification-only revision of R363; production executables remain R362. No new production fault was observed, so no production source or executable was altered.

## Executed tests

- `tests/test_r364_mixed_edges.c` selects each retail map slot at roster, independently in original and expanded inventory modes. Thereafter it supplies 40 deterministic 30-VBlank pad input blocks (all eight original buttons, combinations and releases). No gameplay RAM writes after selection. No-clipping is disabled. All 96 scenarios completed per compiler, with 1,200 post-initialization VBlanks each on a restricted 512 KiB stack. This is not a full playthrough of any map.
- Both compilers recorded 3,794,224 indirect transfers per compiler including startup, with identical per-case counters and CPU/RAM/VRAM state digests. Minimum sampled free stack: GCC 503,663 bytes; Clang 505,607 bytes. Expanded inventory was active for all 1,200 sampled frames of each of its 48 cases and inactive for all original-mode cases. Movement and turning were observed in each case. No runtime fault or reserve fault.
- Combined R362–R364 census: 140 of 179 sites, 2,341 distinct pairs, 4,942,916 transfers per compiler. Three new sites ($00B502, $011ADE, $012F4A), 873 additional pairs. 39 sites remain unobserved.

## Broader graph audit

`tools/r364_observed_tail_audit.py` parses 2,554 native generated bodies and contracts the earlier loop wrappers. Four graph variants cover 2,453 nodes: annotated tail edges (2,157 edges), plus observed indirect JMP (3,532), annotated tail plus recognized direct guest calls (3,597), and all recognized direct and observed indirect calls (6,413). Each has zero cyclic groups. This conservative function-level analysis includes duplicated site owners, but does not model returns, interrupts, host callbacks, internal gotos, unrecognized syntax or unobserved targets. It is not a proof of universal stack safety. The JSON also supplies an owner, predecessor and nearby source-context ledger for each of the 39 still-unseen sites, for targeted follow-up.

## Reproduction and limits

Run `bash verification/r364/reproduce.sh '/path/Zero Tolerance.bin' /path/to/logs` from the source root. Both fixtures were built against recovered R362 CPU/view/Z80 objects; 344 shared source/tool/inventory/original files were byte-compared with the prior build workspace and matched. The cases were actually run in two batches; the consolidated reproduction script was syntax checked but not rerun end-to-end. Raw exit codes, build commands, traces and state digests are included. No fresh production rebuild, long idle soak, X11 or physical hardware test. Retail ROM and private quicksave not distributed.
