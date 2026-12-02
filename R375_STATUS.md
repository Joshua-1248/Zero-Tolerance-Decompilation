# R375 — Long multiplayer development sweep

Continues R374. New modules `new/multiplayer/zt_mp_shared_items.[ch]` and `zt_mp_damage.[ch]` provide detached, serially owned stages. No original reconstructed source, production host code, generated CPU source, save format or executable changed. The release remains an experimental development package with R371 playable binaries and multiplayer launch disabled.

## Inventory and native contact

Expanded inventory reuses `inventory_re12/zt_native_transaction.[ch]`, including its five-slot projection and hidden passive references. A private 64 KiB participant RAM image and copied bank are used for each receipt, with an explicit callback for the original `11084` routine. Success is committed to the bank and the original inventory/screen fields only. Refusal or fault leaves the participant and ledger unchanged. The original receipt behavior, including first-grant and repeat-refill quantities, is retained (repeat quantities are capped by the original routine). Native sound, rendering and full-screen state are not replayed in this adapter. Test callback uses the existing generated diagnostic entry, with no active live inventory hook, hardware reads returning zero and writes discarded. Actual shared-world pickup actor removal is not wired yet.

Lifecycle observes each level's 64 native actor slots, with monotonic generation counters on newly occupied slots and explicit retirement for allocator notifications. Initialize the lifecycle object to zero. Observed disappearance and reappearance produce a fresh identity. An actor remaining in a slot across snapshots retains its identity; same-tick free/reallocate needs an explicit native allocator event, which is not yet connected. Retirement changes host observation metadata, not the native linked list. Raw actor record pointers must not be transplanted or treated as a current linked list after host retirement. Actor identity checks are per-level; invalid or stale requests cannot affect another occupant.

The distance model reproduces original `D7C0` NEG.W, unsigned maximum, wrapped ADD.W and ASR.W. The audited `186B8` family uses the `<96` unsigned distance check at `18714` and actor state byte 52 equal to 3 at `1871E`, after its motion stage. The guarded kind-8 receipt wrappers require a caller-verified native actor family and amount, a current lifecycle generation, and correct level/contact coordinates; they do not identify every pickup kind from raw record bytes or run the original contact handler's movement, sound, link, or despawn tail. Native player proxy coordinates must be supplied by the future backend. Other families are not yet audited.

## Injury

`zt_mp_damage_stage` independently reproduces the original D800..D89E health/reaction/flash calculations: phase and magnitude gates, signed modifier, character-specific scaling, protective reference and raw health subtraction. It does not clamp raw health or model weapon hit detection. The full `zt_mp_native_hit` transaction separately calls the generated original D800 (ordinary injury) or D7DC (fire injury) on a scratch CPU. Original five-slot mode uses native inventory directly. Expanded mode temporarily projects the correct active protection (kind 3 vest or kind 5 suit), then reconciles the bank, including last-charge removal. A busy gate defers the scratch call instead of waiting on hardware. Only documented injury fields, inventory projection and item-removal marker are committed. The callback contract requires a normal native return; scratch faults and stack imbalance reject the operation. All other scratch RAM, world/actor pool state and device effects are discarded. The full injury routine includes authentic knockback and native health HUD clamping; the tests compare the committed fields, not actual displayed frames or audio. Hit creation, target selection, weapon simulation, PvP collision and damage routing, shared NPC updates, death/succession/respawn, scoring, and native input/render/audio composition still need integration. No actual PvP match is claimed.

## Verification per compiler

* 131,585 direct original D7C0 distance comparisons: all 65,536 first-word values with deterministic pseudorandom second words, and a 257x257 local offset grid.
* 8,427 original contact branch comparisons: 53x53 offsets and three state bytes. Test executes the original 186B8 family entry and stops at the accepted/refused/distant branch before receipt or distant movement; no native contact tail is claimed.
* 64 explicit slot retire/reuse cycles plus observed despawn, stale generation, wrong level and malformed order rejection.
* 70 expanded-bank scenarios (14 acquisition rotations x 5 initial selections), 980 first grants and 980 capped-refill attempts. Fault rollback, busy and phase guards tested. Integrated audited contact and both inventory modes, with 36 participants contending and only one successful collector.
* 82,350 independent D800..D89E damage calculations (32,100 entered reaction stage). Covers five character IDs, three modifiers, three protection reference cases, five initial health values, two phase values and magnitude sweep. Controlled native checkpoint at D89E; phase/out-of-range early returns complete normally.
* 360 full native ordinary/fire injury scratch transactions compared against direct generated original routine for committed fields. Six expanded hidden vest/suit depletion sequences (1, 2, 3 charges for each), 12 protected hits and six subsequent unprotected hits; unchanged other bank items and fault rollback verified. Device I/O is stubbed, not real-time hardware.
* All 48 encoded retail map slots boot independently and execute 120 ordinary VBlanks, with 384 observed snapshot updates and 15 actor-record observations (not necessarily unique). 672 additional scratch expanded receipts after normalizing phase/busy eligibility. No natural full playthrough or shared NPC update asserted.
* R370/R371 coordinator and Spycam tests rerun; R372 movement and native walking, R373 tile events and R374 pickup verification tests rerun with existing binaries on both compilers. All passed with identical paired logs. R375 strict GCC/Clang builds passed; the initial damage fixture compile failed on a misleading-indentation warning (retained log), corrected without production modifications.

No fresh production compilation, sanitizer run, physical controller or display tests. ROM and quicksave hashes verified unchanged; neither is distributed. Fixture generated code is linked from existing production CPU objects with four test-only symbol exports. Reproduction uses your own exact retail ROM.

## Reproduce

```
make -j2 build/test_r375_shared_items_gcc build/test_r375_shared_items_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r375_shared_items_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Next: attach native allocator events to slot generations, add additional original pickup contact families and actual despawn, shared NPC world ticks and weapon hit generation/target routing. Integrate per-participant state, inputs and Spycam into a live native backend before enabling matches.

Archive integrity: 5,349 of 5,351 inherited regular files byte-identical. Only Makefile and README modified; new source, tests, status and verification records added. Original production executables remain R371.
