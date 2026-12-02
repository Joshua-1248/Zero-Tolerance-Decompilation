# R331 — Post-Quickload campaign lifecycle validation

Parent R330. Validation-only checkpoint: normal playable binaries remain R330. No change to gameplay, save format, preferences, renderer, crash logger, original source or generated CPU objects. No ROM included.

New `tests/test_r331_lifecycle.c` and `make test-r331-lifecycle ROM=/path/to/retail.bin` use the production native CPU hooks and existing fresh-runtime disk Quickload interface. The fixture drives the original menu and character selection, fills the expanded bank through original pickup dispatches, and uses the retail map transition tile and original completion/death flags to induce transitions. These are controlled native game-thread tests, not full manual campaign runs. Verified retail ROM SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

Both GCC and Clang pass each of these sequences in original and extended inventory mode:

- Save a real campaign, load into a fresh game thread, replay eight identical gameplay-loop heads (16 per compiler), comparing CPU/RAM/VDP/audio and expanded bank digest.
- Floor 0 to floor 1 with all 15 expanded inventory kinds/amounts, selection and active mask unchanged.
- Character 0 death and successor character 1 selection; exact 15 logical item kinds/16-bit quantities and cursor compared at pre-grant restoration; all 14 acquired kinds and five passive references retained after grants.
- World 0 to world 1, with the same expanded-bank restoration comparisons.
- Quicksave again on the new world and restore into another fresh runtime.
- Trigger last-survivor death, return through original menu to character selection, start fresh character 0 campaign; expanded bank's initial kinds/amounts match its original starting bank, and all roster members reset. New campaign can be quicksaved.

The tests use the unchanged R330 CPU objects and rebuilt diagnostic harnesses. During development, a startup-only menu detector caused a test assertion after game over (it rejects any runtime that has already observed a gameplay head); the fixture now drives the genuine menu to the roster as intended. Both final runs exit zero. A separate test-fixture phase-reset mistake was also corrected. No production defect was established by these failed intermediate fixtures.

All 3,130 R330 archive files retained. Only existing Makefile changed to add the test target. See verification/r331/ for exact build and test logs. Diagnostic executables can be rebuilt via the new Make target. Standard playable executables remain byte-identical to R330.

Limits: only character 0 -> 1 and the first floor/world transition were tested in this sweep, in two inventory modes. No physical gamepad, exhaustive combat, all-level sweep or new user crash reproduction. R330 crash logging beside the executable and all previously verified enhancements remain unchanged.
