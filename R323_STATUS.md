# R323 — Fractional ammunition synchronization

Parent: R322. User crash report $011284 / $30520000, level selector 32 at $1880,$1C80, Modern Controls and frame stabilization on. Earlier crash remains unreproduced; this is a distinct confirmed inventory defect, not proof of that crash's cause.

## Source correction
The original weapon routines at $012528 and $012900 each subtract 64 from the selected item's fixed-point amount, and their final-ammo removal calls $010B8C directly. They bypass the existing $010B00 wrapper used by whole-unit ammunition debits. Prior to R323, the logical bank and private presentation icon values could remain stale until a subsequent hooked operation. The original RAM quantity itself was correctly debited. R323 extends the already installed $1442 loop-head hook `zt_r308_loop`: if an expanded campaign is active, not retired/suspended/in a nested transaction, and not faulted or in an IRQ, reconcile the native five slots into the logical bank and publish the host presentation values. No original RAM writes, extra VDP traffic, original instructions, or timing cycles are added by this branch. Reject invalid state with a separate 323000xx fault family instead of silently repairing data. The existing initialization, original-mode gate, carousel, and transition hooks are retained.

## New verification
- Verified ROM SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- New `tests/test_r323_mixed.c` boots a real campaign as character 0, fills through original pickup dispatcher, enables stabilization, then uses original controller firing and modern previous selection. It checks every visible logical kind/amount and presentation value against native RAM at safe gameplay heads. The R322 host hook with the same test and translated CPU fails at tick 412: kind 10 native amount 2240, logical and HUD 2304. This deliberately failing assertion is a reproduced synchronization defect, not an original-runtime crash.
- R323 GCC and Clang: 1,451 checked heads, 108 observed quantity decreases, 70 fractional weapon debit observations, 5 item removals, 30 carousel selections each; identical logs. Counts are observations at the loop head, not necessarily distinct native instructions. Injected pickups and sustained fire, not natural full campaign completion.
- Both compilers: previous reported crash location reached through the original password editor; 30 next and 30 previous selections, starting and full banks, with stabilization. No crash. Same intentionally mismatched companion fixture as R322.
- Both compilers: 1,500 VBlanks in original mode match R322's five per-character reference hashes exactly.
- Standard production executable names and R323 version verified; rebuild used unchanged R321/R322 generated CPU objects and strict host compile flags. No new physical controller, live X11, sanitizer, or full campaign sweep in this pass. R322 diagnostics and R320 quicksave work retained unchanged.

Run `make test-r323-mixed ROM='/path/to/Zero Tolerance.bin'` for the source target (clean build can regenerate large original translation objects). Existing R322 tests remain available.
