# R439 — RE #16 native automap/contact prefix fidelity

Baseline: uploaded complete R438 archive. R439 is a new revision derived from that recovery baseline; a separate historical R439 archive was not available.

## Changes

- `new/multiplayer/zt_mp_combat.c` splits ground event handling from the native E816 contact coordinator. At $E838/$E85E it now commits the clamped 8.8 automap coordinates at $FF0DE8/$FF0DEA, preserving the fractional byte; the actual pose and contact cell remain unclamped.
- Original negative $FF1062 mode ($E88A..$E8B4) takes the changed-cell branch instead of a pending pickup retry. The retry flag survives that changed-cell frame. Original nonnegative mode ($EA64..$EA84) handles the retry first, then tests the previous-cell pointer and dispatches the changed-cell callback. The wrapper retains this order and reports a pickup once. Retry only invokes the existing pickup adapter, not the local special effects. This retains the existing multiplayer event ownership and rollback mechanisms.
- No new movement, damage, timing, or rendering constants. No changes to the original single-player gameplay worker. Version identifiers updated to RE #16 R439.

## Verification on this host

- Fresh GCC 14.2.0 and Clang 17.0.0 builds: PASS, including recompilation of the generated/adapted native CPU, view and Z80 objects and original source libraries from the provided R438 sources. Both binaries report R439.
- New `test_r439_ground_stage` executes the actual recovered native E816 prefix, stopping with a deliberate hook before subsequent map/SAT processing. 4096 comparisons per compiler (8192 total) across 16 floor indices, 32 coordinate pairs with varying fractional bytes, both modes, changed/unchanged cell and pending/no retry. Compares clamped words, cell pointers, retry flag and unmodified actual coordinates; observes original callback order. Synthetic empty map and synthetic zero ROM, no actual commercial ROM data. This does not verify active pickup callbacks, device writes or live map parity. Run `make build/test_r439_ground_stage_gcc build/test_r439_ground_stage_clang` then run both test executables without arguments.
- All 59 original C/header files and all three generated native source files byte-identical to uploaded R438. The only changed production files are the multiplayer combat adapter and two revision-label files. Makefile adds regression target. Logs in `verification/r439/`.
- The private retail ROM was not in the R438 package or mounted in the current worktree. R438's existing retail test records are retained as historical records, not fresh R439 results. Retail active pickup comparisons, live multiplayer/single-player playthroughs and complete frame parity remain unverified in this revision.

## Remaining architecture

Native E816 also performs device/SAT operations, not migrated by this change. Native $1728..$1734 countdown raises $FF2722, which immediately branches at $173A/$173E to the native $1A40 transition handler; do not add an isolated countdown without its consumer and transition ownership. The native SAT transfer, raster sentinel, frame gating, shared automap/presentation, audio, native Options entry and campaign progression remain open. Multiplayer still has a separate frame coordinator. No claim of complete engine unification or native link-cable equivalence.
