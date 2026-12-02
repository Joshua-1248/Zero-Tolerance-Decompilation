# R507: native audio and next frontend reconstruction boundaries

| Routine/data | 3 MiB | June 23 |
|---|---|---|
| Cold 68000 audio entry | 7AC28 | 6466A |
| Alternate channel-state initialization (separate entry) | 7AC34 | 64676 |
| Sound pointer wrapper | 7A71C | 6410C |
| Z80 program upload | 7A814 | 64204 |
| Z80 reset pulse | 7A858 | 64244 |
| Command queue begin | 7A880 | 64270 |
| Sound descriptor table | 7AA98 | 64484 |
| Sound dispatcher (entry before A6 save) | 7ACE4 | 64726 |
| Pending sound flush | 7AE76 | 648C0 |
| Frontend | 0DAE | 0DAE |
| Frontend preparation | 223F0 | 53E28 |

Descriptor table extent (through the next initializer) is 400 bytes in 3 MiB (133 complete triples + one alignment byte), 486 bytes in June (162 triples). Class distribution in 3 MiB: 8 class 0, 60 class 1, 65 class 2, no class 3. June: 7 class 0, 60 class 1, 36 class 2, 59 class 3. This is a static table census, not proof that every index is reached during gameplay. The 3 MiB frontend's initial sound flush condition is pending ID <=2 or exactly $42; June uses <=2 or exactly $88. The pending word is A6-$55AE / A6-$5638. Both frontend paths clear two variant-specific words, call their own preparation routine, then branch on RAM state. Do not reuse the retail frontend or dispatch table unchanged. The 68000 sound initialization is reconstructed functionally; general sound dispatch, the pending flush, frontend and full interrupt paths are not implemented here.
