# Next lifecycle integration — original instruction boundaries

Observed in the unchanged R301/R304 translated source. This is a static audit, not a transition test.

| Boundary | Role | Required action for expanded bank |
|---|---|---|
| `$000E78` | Copies five physical kinds and the high bytes of their amounts into `$FFA8F1..$FFA8FA` | Take a full logical-bank snapshot before original export. The native password does not encode the extra entries. |
| `$0017F8` | Calls `$E78`, then original roster at `$1802` | Record outgoing character and classify death/character selection before deciding which bank to restore. |
| `$001AB8` | Calls `$E78` after updating campaign world, then branches to `$102C` | Preserve full bank on same-character world change. |
| `$00102C` / `$001192` | Level initialization calls original inventory clear `$109E6` | Suspend live dispatch while native startup runs; never retain stale hidden indices through clear. |
| `$001958` | Calls `$EB6`, which clears native inventory and reconstructs it from the five-slot save fields | Keep logical backup outside native RAM; restore correct full bank after native reconstruction, with original equipment effect paths verified. |
| `$00195C` | Calls `$F2A` after inventory reconstruction | Determine whether special scripted grants should be merged through logical pickup dispatcher, not overwritten by a stale backup. |
| `$0019C2` | Clears five item status bytes | Preserve original blink-reset semantics in the extended bank. |
| `$001442` | Verified original main loop head | Validate restored bank, project window, redraw native tiles, resume hooks. |

The original game has multiple transitions through `$102C` and `$EB6`; do not use elapsed VBlanks alone to identify a new campaign. The current diagnostic intentionally refuses `$102C` and `$109E6` while attached. It is not a complete lifecycle guard or a persistence implementation. No decision has been made to extend the retail password format. Until lossless extended persistence is implemented, do not silently truncate the inventory at a level transition or when disabling the enhancement.
