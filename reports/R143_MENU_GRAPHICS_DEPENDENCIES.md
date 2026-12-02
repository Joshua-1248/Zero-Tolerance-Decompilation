# R143 original menu graphics dependency sweep

Current native startup blocker: `0x0C6520`. This is the original menu controller graphics asset builder, not a complete title loop.

Analyzed original assembly range `0x0C6520..0x0C6684`, containing **16** direct subroutine call sites to **7** distinct targets.

| Callsite | Direct target |
|---|---|
| `0x0C652C` | `0x01F84E` |
| `0x0C6538` | `0x01F84E` |
| `0x0C6544` | `0x01F84E` |
| `0x0C6550` | `0x01F84E` |
| `0x0C6566` | `0x001FC0` |
| `0x0C657E` | `0x001FC0` |
| `0x0C6592` | `0x001FC0` |
| `0x0C65A6` | `0x001FC0` |
| `0x0C65B4` | `0x001FC0` |
| `0x0C660C` | `0x01F7DA` |
| `0x0C662A` | `0x01F7DA` |
| `0x0C664E` | `0x0C6686` |
| `0x0C6658` | `0x01F698` |
| `0x0C665E` | `0x01F6AA` |
| `0x0C666E` | `0x0C6AA4` |
| `0x0C667E` | `0x0C6AA4` |

This is not complete reachability: nested helpers, RAM callbacks, and runtime-specific branches must be validated against original execution.
