# R158 offline reference harness (research tool — NOT part of the port)

`zthar.c` drives an unmodified **Genesis Plus GX** libretro core, linked from
its object files, with a scripted pad. It produces the *original-ROM execution*
evidence that the R158 native reconstruction is checked against. The shipped
`zt_pc` / `zt_pc_clang` executables contain **no emulator**. This harness is
used only offline, on your machine, with your own ROM. Its outputs are RAM,
VRAM and screenshot captures of the original game. They are ROM-derived, so
keep them private: never commit or distribute them.

## Build (Linux)

```bash
git clone https://github.com/libretro/Genesis-Plus-GX.git gpgx
cd gpgx && git checkout b9c2316441978d4015ba30e9a95d9b0e6f8ee981   # revision used for R158
make -f Makefile.libretro -j HOOK_CPU=1     # the final .so link may fail; only the .o files are needed
cd ..
OBJS=$(find gpgx -name '*.o' ! -path '*/libretro/libretro.o' | sort) # plus gpgx/libretro/libretro.o:
gcc -O2 -w -Igpgx/libretro/libretro-common/include -o zthar \
    path/to/tools/reference_harness/zthar.c $OBJS gpgx/libretro/libretro.o -lm -Wl,--allow-multiple-definition
```

`HOOK_CPU=1` enables the core's CPU hook, which the harness uses for PC
snapshots and write tracing. `--allow-multiple-definition` works around the
core's `cpu_hook` variable being defined in a header.

## Script commands (one per line)

| command | meaning |
|---|---|
| `wait N` / `hold BTNS N` / `tap BTNS` | run N frames idle / holding buttons (U D L R A B C S) / tap |
| `shot f.ppm`, `ram f`, `vram f`, `cram f`, `vdpreg f` | dumps (RAM/VRAM in big-endian order) |
| `save f` / `load f` | emulator save states |
| `snap IN OUT N prefix` | N pairs of RAM+regs+CRAM snapshots when the CPU reaches IN, then OUT |
| `fullat PC prefix` / `fullnow prefix` | RAM, regs, VRAM, CRAM, VSRAM, VDP regs at PC / now (`.full`) |
| `pokeat PC addr val size count` | write RAM when PC executes (e.g. select a level at `$1062`) |
| `tracepc f lo hi`, `tracew f lo hi`, `hist`/`histdump f`, `inddump f` | traces, PC histogram, indirect-call targets |

## Captures used by R158

`make_captures.py` writes the capture scripts. It reproduces:

* `cov/` — 480 paired `$B9A6`→`$16D4` snapshots: 10 per level, all 48 selectors
  (`pokeat 1062 FF28FC <sel>`), with random walking and turning. These feed
  `make test-r158-differential R158_SNAPDIR=.../cov`.
* `game/start2.full` + `game/emu_*` — the full machine state at the original
  `$0E10 BSR $102C`, and RAM at each `$1442` main-loop head with no input.
  This is the tick-by-tick game-state comparison in STATUS_R158.md.
* `cmp/` — screenshots plus `.full` VDP states for compositor comparison.
* `fuzz/ind.txt` — every computed JSR/JMP target observed in randomized play
  across all 48 levels. It is one input to `tools/m68k2c/game_r158.json`.

## R164 audio captures (Z80 write traces + reference audio)

Apply `gpgx_z80_trace_hooks.patch` to the core before building (it adds two
`HOOK_CPU` callbacks: one per executed Z80 instruction, one per Z80 memory
write).  Extra script commands:

| command | meaning |
|---|---|
| `z80w f` / `z80woff` | log every Z80 memory write: `frame mclk_in_frame ADDR VAL pc=PC` |
| `z80hist` / `z80histdump f` | Z80 PC histogram (used for `tools/z80tc/driver_executed.txt`) |
| `audio f.raw` / `audiooff` | the core's audio output, s16 stereo at the printed rate (44,100 Hz) |

The private R164 reference set (`R164_AUDIO_REF=dir`, used by
`make test-r164-audio`) is:

* `boot_w.txt` / `boot_ref.raw` — `audio`+`z80w` from power-on for 600 frames
  (no input): legal screen + SEGA/Accolade/Technopop with their music.
* `game_w.txt` / `game_ref.raw` / `game_first_frame` — the `$4000-$4003`/`$7F11`
  lines of `z80w` and the audio of a gameplay run (shooting, sampled DAC
  effects), started at frame `game_first_frame`.

`tools/audio/z80_write_diff.py` compares the native Z80 YM/PSG write stream
(`ZT_Z80_TRACE`) with `boot_w.txt`; `tools/audio/render_trace.c` feeds
`game_w.txt` through the native chip models alone, and
`tools/audio/compare_audio.py` compares either result with the reference audio.
All of these files are derived from the ROM: keep them private.
