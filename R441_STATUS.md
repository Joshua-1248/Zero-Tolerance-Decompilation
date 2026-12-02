# R441 — native objective reminder timing

Baseline: R440 complete archive, preserved unchanged.

- The original $1464 call at frame head invokes $1E0FA. Its $FF272C completion reminder clock previously stayed frozen in the multiplayer shared world, while `zt_mp_radio_tick` intentionally cleared the private copy to avoid an independent timer per player. The shared lifecycle now executes the original prefix semantics before per-participant display: zero remains zero; 105 becomes 104 and queues ROM pointer $1E7EA; 1 resets to 225 and queues $1E64C; all other nonzero words decrement modulo 16 bits. Original $1E0C2 capacity of 16 is respected, including dropping a reminder when a recipient's queue is full. No queue state or timer is committed if a destination fails validation.
- The shared actor/weapon stage may latch completion ($57EAC). The lifecycle now detects its zero-to-225 edge and appends the original $1E7B8 completion notice after the current display stage. This makes it available on the next display stage. The existing shared actor queue is not removed or used as a new transport.
- Delivery to living participants in the same world (not dead or nonmembers) is a host multiplayer ownership policy, not a claim of native serial-link behavior. Reminders remain text only. Private radio display still executes the existing original $1E0FA routine with its reminder/voice state disabled. New changes are restricted to multiplayer lifecycle, interface comments, the revision label, and verification.

## Verification

Fresh GCC and Clang executable builds succeeded and both report R441. All production host compilation/link commands ran; unchanged original static libraries and generated CPU/video/Z80 objects were reused from R440. Logs and exit status are in verification/r441. Both ROM-free tests ran 69,152 comparisons against recovered generated native C starting at $1E0FA and stopping at $1E12A, with all 65,536 timer values and all queue lengths 0..16 for timers 0..225. Additional checks exercise shared clock, full queue, completion-edge delivery, dead/nonmember isolation, invalid queue rejection, and same-frame radio display with synthetic ROM glyph/message bytes. No new retail-ROM gameplay run or complete lifecycle integration test has been performed; the fixture tests the actual helper and radio stage, not an entire multiplayer session. No changes to original C/header files or generated CPU/view/Z80 sources.

## Remaining

The original $1442 periodic objective recount gate and $57EC4 objective progression, $1728 transition countdown and $1A40 mode-transition consumer still need ownership mapping and integration. Do not mistake the separate $272C reminder clock for the $2724 mode-transition countdown. Full single-player/multiplayer coordinator unification, original link protocol, audio/voice routing, and native hardware timing remain outstanding. No retail ROM is bundled.
