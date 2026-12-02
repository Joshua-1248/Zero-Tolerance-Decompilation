# R245 — No-Clipping and current-level Kill All Enemies

Parent: R244. Both options are in F12 → Cheats; no-clipping defaults off and persists in the existing host cheat configuration. Kill All Enemies is a one-shot queued action, not a persisted setting.

## Implementation

- Host-adapted original movement path at $DDB2 accepts the proposed player coordinates and continues at $E1AE/$A1D2 when no-clipping is enabled. Outer map coordinates are bounded to the interior [0x0100,0x1EFF] for both axes. Original collision and tile event path is unchanged with the cheat off. Scratch CPUs cannot apply the live cheat.
- Kill request captured at parked VBlank and consumed at the next original $1442 gameplay loop head. Captures the selected character, campaign selector and physical current floor's grid pointer; stale scope is rejected. The physical floor need not be the mission target floor.
- The original $57E0C counter's active-enemy flag criterion ($14) and physical floor identity select live enemies; all ten mobile enemy descriptor types in ROM $AB0C select dormant enemy map markers. The original ROM $AA0C mapping and RAM tile lookup convert dormant markers to corpse tiles. Active actors are unlinked with the original $13526 removal semantics. Corpse placement for known active enemy types is best-effort in a nearby empty cell; no pickup or other nonempty tile is overwritten. Validation of the list and mappings precedes writes. No combat death sequence, score award or normal death animation is claimed; the original level-clear logic executes on subsequent normal game updates.
- No original recovered/generated files modified. Both game translation adapter objects rebuilt with established GCC/Clang flags; both executables freshly linked. Existing verified original view and Z80 objects retained. No rendering or AI timing changes in this revision.

## Tests

- Both GCC and Clang: host cheat unit suite passes including scope mismatch, other-floor isolation, non-enemy preservation, one-shot behavior, bounds, scratch rejection and config persistence. ASan/UBSan unit suite passes on both compilers.
- Retail ROM (verified SHA-256): nine diagnostic authored map slots per compiler, plus repeated wall test with no-clipping enabled (20 boots total). Eight slots had actual enemies (48 to 127 on sampled floors, with one 45-enemy floor); their counters reached zero and original clear status became 197. Slot 2F is a diagnostic edge case with physical floor 15 empty while target 16 has a count of five; target counter remained five as required by physical-floor scope. No live/dormant enemy remained on the tested current floor after 360 VBlanks. These are diagnostic slot selections during original character selection, not a full campaign playthrough.
- Solid-wall fixture in slot 10: both builds stop at x=991 with cheat off (wall starts x=1024) and enter the wall at x=1084 with cheat on. Original runtime remained fault-free. This is a crossing into solid geometry, not exhaustive traversal through all types of geometry. Rendering from inside solid walls may expose original renderer limitations.
- Original-source SHA-256 comparison against uploaded R230: all 62 identical; both binaries retain 2,528 distinct original-address symbols. Full source inventory preserved from R244. Original renderer, 8 Hz AI and stabilized cadence code unchanged; no separate full rendering/cadence regression sweep this revision.
- See R245_RETAIL_LOG.txt, R245_UNIT_LOG.txt, R245_SANITIZER_LOG.txt, R245_BUILD_LOG.txt and R245_BUILD_PROVENANCE_LOG.txt. Run `make test-r245-retail ROM=/path/to/retail.bin` and `make test-r165-cheats`.

Retail ROM not included.
