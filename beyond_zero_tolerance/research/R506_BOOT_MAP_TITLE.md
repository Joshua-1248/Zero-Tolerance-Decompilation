# R506: native reconstruction boundaries

| Entry or table | 3 MiB | June 23 |
|---|---|---|
| Post-reset continuation | 0690 | 0690 |
| Stack-relative RAM clear | 0BF2 | 0BF2 |
| RNG seed routine | 0A26 | 0A26 |
| Link initializer | 1FF82 | 1A2F8 |
| 68000 sound initialization (next call at A1C) | 7AC28 | 6466A |
| Main frontend (BRA.W at A22; displacement 038A relative to A24) | 0DAE | 0DAE |
| Frontend preparation call | 223F0 | 53E28 |
| Menu body candidate | 23996 | 55402 |
| Region table | 97198 | B9498 |
| Map load entry | 971A8 | B94A4 |
| Floor selection stops before window helper call | 973C4 | B969C |
| Window helper | 976BC | B9994 |
| Map-only window-copy suffix | 9773A | B9A12 |

The native implementations in this revision cover bounded startup and map operations, not the full frontend. The frontend preparation routines differ and must be audited before reusing retail menu graphics code. In particular the two prototypes do not use identical graphics transfer sequences. Do not mistake a relocated byte-span candidate for a verified complete routine. Additional ZMAP signatures outside referenced pointer tables are not automatically playable regions. The floor scan uses the original inclusive DBF counter and its original fallback, rather than inventing spawn locations. The fixed window-copy operation remains 32x32 despite variable source-floor dimensions.
