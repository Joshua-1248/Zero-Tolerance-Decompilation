# z80tc: original Z80 programs → register-level C (R164)

`z80tc.py` reconstructs the original Zero Tolerance Z80 sound driver and the
Genesis Z80 init stub as C (`src/native_z80_r164_gen.c`), the same way
`tools/m68k2c` treats the 68000 code. It is not an emulator: there is no
opcode fetch and no decoder at run time.

```
ZT_ROM=/path/to/your/ROM python3 tools/z80tc/z80tc.py tools/z80tc/z80_r164.json src/native_z80_r164_gen.c
```

* `z80dec.py` decodes the complete Z80 instruction set, including the
  CB/ED/DD/FD and undocumented forms, with T-states (taken/not taken).
* Each program becomes one function, `zt_z80_run_<name>(ZTZ80 *)`. Every
  original instruction is a labelled block that adds its T-states and
  performs its semantics.
* `CHK(pc)` at each instruction boundary does one of two things: it returns
  when the virtual time target is reached (the function is re-entrant through
  a `switch` on the resume PC), or it accepts the VBlank INT (IM 1 →
  `RST $38`).
* Code discovery follows control flow from `roots`, plus the PCs listed in
  `extra_roots_file`. `driver_executed.txt` lists addresses observed
  executing in reference runs (Z80 PC histogram); it contains no ROM bytes.
* Self-modifying code:
  * `smc`: opcode bytes the driver rewrites, with every value it writes.
    Each site dispatches at run time over pre-translated variants.
  * `dyn_disp`: index-displacement bytes the driver rewrites. These are read
    from RAM at run time.
  * Both lists were checked against every Z80 write in the reference traces
    (see `tools/reference_harness/README.md`).
* `zt_z80_is_<name>()` identifies the program the 68000 uploaded by
  comparing Z80 RAM with the user's ROM at the instruction bytes, excluding
  self-modified bytes.

The data model and bus (YM2612 at `$4000`, bank register at `$6000`, PSG at
`$7F11`, 68000 window at `$8000` with +3 T) are in `src/native_z80_r164.h`.
The host integration is in `src/native_game_r158.c` (R164 audio section).
