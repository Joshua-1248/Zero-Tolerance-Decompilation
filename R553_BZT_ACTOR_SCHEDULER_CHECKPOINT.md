# R553 source checkpoint — July BZT actor scheduling and projection

This is an overlay for the R552 complete source archive, SHA-256 `6d2224939b68ef823933c9e3ed312e85f0700cf5a50a9248770477123720123f`. Extract the overlay into the existing `ZeroTolerance_RE19_R552` directory. It is not a complete production release; no game executables or ROMs are included. R552 remains the last fully linked game build. The overlay does not change the revision reported by the existing executables.

## Implemented and tested in isolation

- `bzt_actor_scheduler_r553.h` projects ordinary non-linked impact records into the existing retail scheduler, `$131E8`, corresponding to July `$1BE0C`. The native scheduler performs the due-byte decrement, signed branch, coordinate snapshots, saved-next traversal, callbacks and unlink. The adapter validates the original list before dispatch and the returned list before committing changes. Only impact records with known update/render callbacks are admitted. The shared allocator and impact lifecycle from R552 are retained. The full scheduler has **not** been connected to `game_motion_tail` yet.
- `bzt_actor_projection_r553.h` reconstructs the single-actor projection arithmetic from July `$1BECE..$1BF3C`, using the existing exact native distance leaf (28 identical original ROM bytes). It preserves floor/owner matching, signed depth and lateral division, reciprocal scale clamping, and center offset. It does not populate/sort the actor render queue or draw sprites. Only cardinal fixtures were exercised; a full emulator differential trace has not been conducted.
- `bzt_special_trigger_r553.h` extracts the radius-one scan from the existing type-8 guard. It uses the original table and comparison order and returns the first matching cell; map boundaries remain guarded. The two original callers set radius 1, at player position and the last-clear impact position respectively. The live preflight now calls this helper for the player scan; no actual `$14AE6` mutation, enemy release, or live impact activation is enabled.

## Verification

Run from the root of the patched R552 source tree:

```
python3 verification/r553/audit_rom.py '/path/to/Zero Tolerance.bin' '/path/to/Beyond Zero Tolerance (Prototype).bin'
python3 verification/r553/run_focused.py '/path/to/Beyond Zero Tolerance (Prototype).bin'
```

Both exact user-supplied ROM hashes were checked. The two scheduler bodies are each 178 bytes with 31 differing operand/relocation words; the original distance helper is 28/28 byte-identical. The ROM audit distinguishes the physical trigger table order EC ED EE EF F4 F5 F6 F7 from comparison order EC F4 ED F5 EE F6 EF F7.

GCC and Clang each pass the R552 64 allocations, 64 reuses, 12 detached callbacks and 1,792 collision-shape fixtures, plus the new 64 staggered actors, 160 due callbacks, 64 simultaneous expirations, invalid owner removal, signed countdown and transactional guards; 72 original-table trigger fixtures; 2,788 cardinal projection fixtures and owner mismatch. The focused test runner extracts the existing retail C routine bodies verbatim apart from a local dispatcher binding. It deliberately traps the unreachable linked-game callback rather than supplying an implementation. This is not a link against the entire production engine. The updated BZT frontend translation unit was separately compiled with the release flags on both compilers. All 59 original_c C/header files are unchanged relative to R552.

## Remaining work

Connect actor projection to the original ordered actor/tile merge at `$1BF3C` onward; reconstruct the impact sprite callback `$1DC32` and its actual draw; integrate scheduler into the live tick, and handle the original `$14AE6` special-wall activation before committing affected shots. Keep live weapon/actor guards until these are proven together. Live firing, enemy AI, multiplayer, June gameplay, hardware/X11, and full production GCC/Clang relink were not verified here. Do not distribute the old R552 binaries as a new release.
