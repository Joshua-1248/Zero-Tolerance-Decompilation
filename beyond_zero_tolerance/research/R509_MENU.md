# R509 original menu boundaries

| Routine | 3 MiB | June 23 |
|---|---:|---:|
| Fade-in family | 22010 | 1C5C4 |
| Fade-out 64-colour entry | 22018 | 1C5CC |
| Wait routine | 21DAE | 1C362 |
| Palette group transfer | 21DFA | 1C3AE |
| Post-fade menu instructions | 23CBC | 5574C |
| Main menu | 23996 | 55402 |
| Cursor writer | 23CDC | 5576E |
| Four-word SAT writer | 21FC2 | 1C576 |
| Two-row text writer | 7B552 | 64FAA |
| Glyph lookup | 7BC44 | 6569C |
| Build/Start/Options strings | 23CF6 | 5578A |

Staging is FF06F8 (retail FF06F6). Palette source for initial menu FF0778, delay 4. Fade equality skips final upload; fade-out equality executes full CRAM clear. Menu text row pitch 128 bytes, plane A addresses C5AA, C730, C830. SAT command stored at FF06F4. Selected index at FF2A4C / FF29C4, two key-repeat bytes FF1058 / FF1052. Native confirmation writes FF0874=2 for Start or 1 for Options (latter also clears FF06DC). The initial delay/release handling, parent menu dispatch, options, character selection and game loop still need integration.
