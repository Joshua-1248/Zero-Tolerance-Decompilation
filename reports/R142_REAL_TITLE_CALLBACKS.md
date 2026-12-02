# R142 — authentic five-slot title/menu dependency audit

Recovered entry: `0x0029DA`; input controller `0x0C6362`.
Distinct from R44 `$002CEC`, which is a level/status selection screen.

Unique targets: 9; bridged: 8; outstanding: 1.
Actual next startup boundary: **`0x001D46`**.

| Occurrence | Original PC | Native bridge | Source line |
|---:|---|---|---:|
| 1 | `0x001A34` | Present | 22 |
| 2 | `0x001A0C` | Present | 25 |
| 3 | `0x000CAA` | Present | 31 |
| 4 | `0x000C5A` | Present | 31 |
| 5 | `0x001F72` | Present | 33 |
| 6 | `0x002CDC` | Present | 36 |
| 7 | `0x002CDC` | Present | 39 |
| 8 | `0x00D98E` | Present | 43 |
| 9 | `0x01E00E` | Present | 45 |
| 10 | `0x001F72` | Present | 51 |
| 11 | `0x001D46` | Missing | 97 |

## Important gaps

- 0x001D46 dispatches to further original 68000 menu-selection/graphics state handlers
- Original VDP tile/plane/sprite compositor and native screen presentation unfinished
- 0x0C6362 original menu input transitions and Z80/YM2612/PSG timing unfinished
- Gameplay scheduler, AI, firing, and damage unfinished

**Original cartridge remains required at runtime.** This report contains no cartridge data.
