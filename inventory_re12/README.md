# Zero Tolerance RE #12 — detached inventory integration adapter

NOT a playable R303 release. R302 production source and retail ROM were not available. The recovered R297 original inventory model and generated 68000 translation establish the addresses and quantity arithmetic. This package does not alter the game or replace any existing release. Test ROM tables are synthetic, not original game data.

- Import the five native slots at FF1036, original selected slot and status, reject malformed count/permutation, zero-initialize the ten extra slots. Reserve logical slot 15 for fists as a provisional position (preserves original five slots).
- Store stable 15-slot bank; add pickups to first free nonreserved slot or update existing owned kind anywhere in the bank. Use original ROM quantity table locations and unsigned repeat-add/clamp behavior.
- Project five consecutive slots into detached work RAM and reconstruct a valid physical selection permutation. Recompute active attribute with the original ROM lookup. Write only documented inventory fields. Use snapshot to transactionally reconcile visible quantity decreases, status changes and removals without altering hidden slots; reject stale projections or unrecognized insertions. Empty cells are selectable, no pages.
- Route passive debits by logical ownership; preserve suppressed vest. Return original display tail plan to caller, not execute it.

Live game integration still needs original pickup flags/side effects, passive presence gates and palette transition handling, complete redraw and original sound calls, weapon depletion and lifecycle hooks, saved default-off toggle, save/password semantics, and retail regression. Do NOT write projections into live game RAM before the passive fields and consumers are routed. This adapter deliberately leaves native passive index fields unchanged. No gameplay executable included. The test harness uses synthetic fixtures and does not prove actual character startup inventory, hardware behavior or live enhancement parity.

Run `./run_tests.sh` for GCC/Clang strict builds and ASan/UBSan. See TEST_RESULTS.txt.
