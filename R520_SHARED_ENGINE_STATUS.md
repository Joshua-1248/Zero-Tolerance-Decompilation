# RE #18 R520 — Shared engine consolidation

## Architectural invariant
Shared implementation is always the highest implementation priority. Retail Zero Tolerance, Beyond Zero Tolerance, single player, cooperative play, deathmatch and bots must converge on the existing engine. Campaign-specific ROM data, relocated addresses, memory layout and real behavioral differences are parameters or narrow variant adaptations, not separate gameplay/rendering engines. Underground integration remains deferred. Do not extend a separate BZT renderer or game loop.

## Implemented consolidation
- `src/native_shared_leaves_r520.h`: 32 common routine bodies and five valid interior entry points. Retail native game (37 wrappers), native presentation renderer (13 wrappers) and BZT adapters use these same authoritative source bodies. Address parameters preserve original PC accounting. Static inline implementations may be compiled into multiple objects; shared source does not imply a single machine-code copy.
- `bzt_backported.c`, `bzt_render_leaves.c`, `bzt_engine_leaves.c`: removed copied engine bodies; retained adapters and ROM-span checks. Thirty routines retain the existing per-span SHA-256 guard. Three legacy register helpers retain their pre-R520 calling behavior. Historical generators guarded against reintroducing duplicate implementations.
- `bzt_native.c`: controller decoding, probing and RNG stepping reuse existing `original_c` functions.
- `src/native_shared_projection_r520.h`: retail $CA4C–$CCB5 / July BZT $D27A–$D4E3, 618 instruction bytes, 183 instruction blocks. One common wall clipping/projection implementation with FP displacement and PC relocation parameters. Three top-level retail entry paths in the game and presentation closures, seven additional retail game entry points, and the BZT projection adapter share the implementation. Retail indirect continuations and invalid-target handling retained; unrelated potential entry paths not blindly merged. Prior BZT projection math removed. Prior code retained solely in independent regression-test references.

## Verification (per compiler unless stated)
- 44,352 shared leaf comparisons (37,176 actual July prototype, 7,176 June address-layout fixtures); 1,612 corrupt-span rejection cases; 65,536 controller and 100,000 RNG comparisons.
- 40,960 full state comparisons of ten original retail projection entry paths, including registers, flags, RAM, cycle/step counters, continuation, invalid targets and early returns, against retained R519 retail C.
- 32,768 BZT projection full-RAM comparisons against independently retained retail reference and verified relocated ROM bytes.
- July audit: 335 matching relocation records, 309 unique address/length spans, 51 RTS leaf candidates (32 shared; 19 remaining candidates). Span matches are not proven function boundaries or decompilation completion.
- R519 vs R520 GCC and Clang retail menu frame SHA-256 identical; July BZT menu frame SHA-256 identical. See `verification/r520/menu-hashes.log`.
- Both final production builds and the complete R519 regression script passed (including live multiplayer death/respawn, bot floor navigation, quick turn and audio options). Regression and build logs under `verification/r520/`. Actual July ROM and retail ROM were supplied; June prototype unavailable, tested only via recorded-layout fixtures. Comparisons are C/ROM-backed differential tests, not independently measured cycle-exact hardware proof.

## Remaining architectural blockers
This is a consolidation checkpoint, not a unified engine completion claim. BZT still has a separate host/frontend entry, partially duplicated wall traversal, wall-face/span/renderer setup and cold campaign dispatch. BZT still reaches $D756 after its first 44-column wall span and cannot display a complete gameplay frame; audio remains silent. No execution boundary advancement is claimed. The next priority is to consolidate the frame/game dispatch and state layout into the existing runtime, then integrate true BZT differences in the shared renderer, actor and gameplay paths. Do not create a new BZT gameplay loop. Preserve retail single-player and multiplayer regression tests and add BZT profile coverage. No Underground-specific development.

## Reproduce
Supply your own unchanged ROMs and set `ZT_ROM` and `BZT_3M` to their paths. Run `make -j3 all`, `verification/r520/run_leaf_tests.sh`, `verification/r520/run_projection_tests.sh`, and `verification/r519/run_tests.sh`. The archive includes the complete retained source and fresh root-level Linux GCC/Clang binaries. ROMs are not included.
