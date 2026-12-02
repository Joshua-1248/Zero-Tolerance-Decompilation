# RE #19 R563 — July BZT wall release and concurrent Quick Kick

R563 starts from the supplied R562 full release. It uses the privately supplied July prototype and the shared retail native allocator and distance leaf. Both production binaries have been relinked using freshly compiled changed runtime/main objects and the unchanged R562 common objects. No ROM included.

## Production fix

Quick Kick previously refused to start while any actor was alive and stopped at $1E4FA if an actor existed when the kick progressed. The July contact routine filters by $40/$80/$08 (standing/positive/negative height). The only live-supported actor type, ordinary impact status $0001, cannot match. The runtime now uses the existing validated impact-only context for both decisions; unknown enemy actors remain guarded. Three real starting BULIGUN characters complete simultaneous kick and rapid fire, including two overlapping impact actors, exact ammunition debits and complete kick animation. Kick damage against enemies is still unsupported.

## Detached wall release reconstruction

- $15480 calls $DFE4 and splits at unsigned distance $0800; $1549A..$154AE is the distant path. The helper reports the original signed word indexed store address and byte, without actually writing it. This address may be outside the local map; the original behavior requires further investigation.
- $154BA..$15540 and $1556E..$155FC initialize two 88-byte actors, using $A628/$A64E descriptor data, original callback addresses, status $00DD, coordinate pairs, initial state $CD, and opposing target offsets. Existing shared allocator is reused. Sound and $293DE finalization are deferred; optional indirect $FFAC5C callback and linked mode are guarded. Insufficient capacity is rejected transactionally, not claimed to reproduce the original partial-allocation branch.
- First due update for each descriptor: $1567A..$156F2 selects the role using counts of the same update callback; $161EC..$16200 sets original second-kind initial control fields. Later phases remain guarded.
- These are opcode-derived detached native fixtures using authentic ROM data and copies of the real starting-map RAM, not original CPU differential traces. The new headers are not installed into the live wall-spawn call chain. Enemy AI, enemy rendering, sound/finalization and distant-map writes are unresolved, so live special-wall triggers are still guarded.

## Verification per compiler

288 near-pair fixtures (576 records), 288 distant branch checks, exact 2047/2048 split, full-pool/linked/optional callback guards. 240 full detached wall-to-pair sequences, 720 persistent transitions, 480 first-due enemy initializations plus role-3 branch. Three live concurrent-kick/fire character scenarios. Regression: 12 rapid shots, 10,500 movement/turning ticks with 10 pickups, 975 extended control ticks, five-character kick continuity, 720 persistent wall updates, 960 occupied-slot fixtures, 500 renderer waits, 12 visual poses, grant/save replay, 35 global quickload scenarios. All run logs in verification/r563. No new X11 window, retail campaign, June gameplay, multiplayer, physical audio or gamepad test. No additional F12 enhancement rows enabled. Window-resolution 3D, HD textures, smooth gradients, extended inventory, full-screen automap, remaining cheats/preferences and shared live multiplayer remain pending.
