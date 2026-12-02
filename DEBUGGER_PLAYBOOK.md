# RE #5 R100 — original-ROM breakpoint and save-state workflow

## Preferred emulator: BlastEm 1.0.0 standalone for Linux

Official website: https://www.retrodev.com/blastem/

RE #4 already used an instrumented BlastEm libretro core to collect traces. The standalone 1.0.0 version exposes a native interactive debugger, breakpoints/watchpoints, and quicksave/quickload. Use an **unmodified retail ROM** with the known SHA-256. Do not patch the ROM or invoke `set` to force unseen routines. A breakpoint only watches execution; only a **natural gameplay hit** counts as execution evidence.

Launch, assuming `blastem` on PATH:

```bash
blastem -d '/path/to/Zero Tolerance.bin'
```

(If using the GUI normally, press `u` during gameplay to enter the 68000 debugger.)

Default bindings in recovered BlastEm `default.cfg`:

- `u`: enter debugger
- backtick (`` ` ``): quicksave current console state
- `l`: quickload current console state

Debugger commands verified against the recovered source README:

```
breakpoint 0x009C50
breakpoint 0x00A1C8
breakpoint 0x0125C4
continue
step
next
```

The **complete 22-site list** is `data/blastem_22_breakpoints.txt`. Paste its lines in the debugger when you want all sites active. Use `help` to inspect your installed version's native commands.

If a breakpoint fires, immediately note ROM PC, `A0-A7`, `D0-D7`, frame/scene, and the intended branch/call destination. Save state just before the trigger to reproduce with the same emulator build. A loaded state has no evidentiary value without a genuine execution trace and original bytes.

## Cross-check emulator: MAME with debugger (Linux)

Documentation: https://docs.mamedev.org/debugger/index.html

Example for US/NTSC Genesis:

```bash
mame genesis -cart '/path/to/Zero Tolerance.bin' -debug -debugscript data/mame_22_breakpoints.cmd
```

The command file contains 22 `bpset` entries. Make sure the active debugger CPU is the **68000**, not Z80, before manually entering commands. If running MAME without `-debugscript`, enter:

```
bpset 009C50
bplist
go
```

Useful debugger commands:

```
statesave highrise_before_corridor
stateload highrise_before_corridor
```

MAME debugger uses `~` to interrupt gameplay. Its save-state storage is emulator-specific; BlastEm and MAME state files should **not** be treated as interchangeable. In MAME debugger, `source data/mame_22_breakpoints.cmd` can load the command file after you select the 68000 CPU.

## How to capture the rooftop sniper legitimately

- Load High Rise, first floor (Rooftop) by normal game/password entry.
- Save a state before the far corridor. Gather idle/control evidence first.
- Walk the corridor and reproduce distant background shooter attack; record health/timing/projectile/audio/visual evidence.
- Repeat using bulletproof vest and using a projectile weapon if possible.
- Save state *before* triggering the relevant event, then replay while the 22 site breakpoints are enabled.
- Identify PC and target dynamically, from captured unmodified-ROM execution. Record byte-level source evidence and check both original ASM and reconstructed C semantics.
- Four `link/messages` sites may require a real two-console multiplayer state; do not manufacture hits.

A callback can be conditionally unreachable during a particular scene, or can run through other registers or callers. **No hit in a run** is not proof a site never executes. The 22 sites remain outstanding until observed.

Other original-game leads: first-level destructible wall transformation and bottom-left low-ammunition HUD warning.
