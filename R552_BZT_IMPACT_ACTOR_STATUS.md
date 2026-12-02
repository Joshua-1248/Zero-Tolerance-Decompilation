# RE #19 R552 — shared impact-actor foundation

R552 extracts the existing July type-8 wall-hit preflight into a bounded shot trace (`src/bzt/bzt_impact_trace_r552.h`) that retains both the first obstructed sample and the previous clear sample. The live preflight still stops at `$141EC` when it encounters an impact; there is intentionally no claim of newly playable BULIGUN firing.

`src/bzt/bzt_actor_pool_r552.h` supplies detached, source-backed adapters for the July actor allocator and ordinary impact actor initializer/update. They call existing native retail routines through the shared native dispatch rather than introducing another allocator or effect scheduler. July uses 64 records of 88 bytes at `$FF123A`, count `$FF283A`, head `$FF283C`; retail uses 64 records of 76 bytes at `$FF11E8`, count `$FF24E8`, head `$FF24EA`. The adapter validates ordered physical-slot links and count before projecting records. Only the original allocator's writes and mapped callback addresses are copied back; recycled payload bytes are preserved. Original retail callbacks `$13466` and `$15AC4` supply allocation and the update/unlink path, respectively. BZT-only actor initializer `$14238–$1426D` sets the coordinates, height, phase 3 and callbacks `$1DC20` and `$1DC32`. The detached non-linked update transitions 3 -> 2 -> 1 -> 0 -> removed, raising height by two on each of the first three calls. Linked paths are rejected. The tests invoke the due callback directly; no live scheduling, actor rendering, weapon commit, or enemy spawning is implied.

The original July `$141EC` trace uses 32 samples in 1/8 direction increments, then `$1C090` allocation and the original `$14A10` area scan at the impact position. The original type-8 activation `$14620` also calls `$14A10` around the player and actor/world interaction branches. Eight tile-code comparisons at `$14A48..$14A90` use ROM table bytes `$149F0..$149F7`: EC, F4, ED, F5, EE, F6, EF, F7 (comparison order). The area handler invokes `$14AE6` for matched tiles. These facts identify where the special-wall investigation should continue; actual enemy creation, animation state and trigger conditions are NOT reconstructed in this revision.

## Verification (per compiler)

- Fresh native objects built from the R551 source; full production executables rebuilt and report R552.
- 64 sequential allocations, 64 hole reuses, full pool and malformed list guards; 12 detached update/removal calls across three actors.
- 1,792 trace shape fixtures and separate signed rounding, miss, bounds, and last-clear checks.
- Three real July starting scenes (characters 0–2): first hit step 13; last-clear coordinates `$1A80,$0900`, hit `$1A80,$08E0`. Each impact was initialized and updated four times on a **copy** of genuine game RAM; the live game remains unchanged.
- Historical R547 clear-world firing fixture, directional unarmed swings, 516 debit boundaries and unsupported firing guards pass.
- R551 movement/pickup regression: 10,500 ticks over 30 routes, ten acquisitions and ten rendered pickup messages, zero guards on those routes.
- Tests are native integration/fixture tests, not an original-emulator differential execution trace. No new X11, physical hardware, retail live gameplay, June gameplay, or multiplayer tests.

## Next boundaries

Integrate the original `$14A10/$14AE6` area trigger, `$1BE0C` due-actor scheduler, `$1BEBE` actor projection and ordered renderer, `$1DC32` impact sprite, then turn on real wall-impact shots with the original sound/debit order. Do not bypass the wall trigger, actor contact, or linked-game guards. The live BZT firing limitation remains; the new pool and lifecycle are detached tests and scaffolding, not a finished in-game feature.

Reproducible Linux builds: `BZT_3M='/path/to/your/July prototype.bin' python3 verification/r552/build.py gcc test_r552_impact test_r552_live_impact_trace test_r547_kind8 test_r551_walk_pickups` and repeat with `clang`. The script uses the recorded release build flags and Makefile-generated shared objects. It requires GCC, Clang, Make, Python 3, OpenSSL, libpng and X11 development dependencies. ROMs are not included.
