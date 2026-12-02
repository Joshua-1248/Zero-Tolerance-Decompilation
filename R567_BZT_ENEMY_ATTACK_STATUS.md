# RE #19 R567 — Enemy line of sight and bounded attack decisions

R567 builds from the complete R566 release. The July BZT and retail ROMs were available privately and examined. No ROM images are distributed. Live enemy activation remains guarded.

## Changes
- July $1E80E..$1E91D and retail $166A0..$167AF are 272-byte routines with four changed operand words. Reuse the existing native retail implementation via a bounded local-map adapter. Project the original July map and property tables, and the July collision-shape table (six entries differ from retail). The five traces test the center and four +/-28 offsets. Reject out-of-window offset endpoints rather than read invalid local cells.
- Both attack decisions ($157EE/$16360) have equivalent LOS, stance-dependent probability threshold, original RNG, distance cutoff and damage-code selection. Thresholds are 1024/768 for nonnegative player height and 512/379 for negative height, depending on the $FF0EDC flag. A failed probability test still requests sound IDs $5F and $83; a successful probability test followed by distance >= $400 or damage code zero returns silently. A nonzero damage code requests the player actor callback and both sounds. The planner does not mutate RAM or execute sound/damage callbacks.
- The existing bounded scheduler now commits silent attack results and blocked-shot transitions, including the second enemy's branch directly to $16324 (skipping the timer assignment). Audible attacks/damage and timers 4/3 remain transactional guards. New direct tests cover both enemy types for all three outcomes.

## Verification (per compiler)
- 2592 independent arithmetic LOS comparisons: 2196 blocked, 396 clear, 36 blocked only by an offset ray; three coordinate-range guards.
- 3072 final attack-plan comparisons: 996 probability misses with sound, 892 nonzero damage callbacks, 1184 silent returns. Two blocked plans and six direct attack-state tests. Whole-RAM checks verify rollback on deferred callbacks.
- 4096 RNG states; 434 goal fixtures; 77 normal state updates; 64 target refreshes; 74 rollback guards.
- 240 detached wall-to-enemy sequences, 3960 successful subsequent ticks (R566: 3840), 240 impact expirations and deterministic rollback on the first remaining unsupported callback.
- 1040 mixed automap fixtures, 12144 enemy markers, 2032 capacity/unclassified-actor guards.
- Player regression: 12 rapid shots, concurrent kick/fire for three characters, 10500 movement ticks and ten pickups, 975 extended-control ticks, five characters x seven global quickload scenarios. Both compilers relinked with changed frontend/main objects recompiled and unchanged common engine objects reused. Both report R567.

## Limitations
No live enemy spawning, damage application, attack sound dispatch, death, or lost-target removal implemented. The LOS comparison uses original arithmetic and the shared native routine, not original-emulator differential execution. No X11, physical audio/controller, retail/June campaign or live multiplayer testing in this revision. No new F12 enhancements enabled. Next focus: player damage callback $E024/$E032, attack sound dispatch and lost-target cleanup before enabling special-wall releases.
