# Zero Tolerance — RE #6 R136

## Native source-backed interactive development view

**This build is NOT a playable version of the original game.** It now has an
interactive X11 *diagnostic* loop, exposing the original recovered gamepad
input and movement/collision C, and the original column-raster work-RAM bytes.
It does not yet generate the real first-person view, enemies, damage or sound.

Place your *own* matching 2 MiB retail ROM beside either native Linux binary.
The executable identifies the original cartridge by SHA-256, independent of
filename and working directory.

```
./zt_pc --play
./zt_pc_clang --play
./zt_pc --rom /path/to/your/original/ROM.bin --play
```

`--play` opens the **interactive developer viewport**. Controls:

- W / Up: forward. S / Down: backward.
- A / Left and D / Right: rotate. Hold Shift + direction keys to strafe.
- Space: original modifier+up jump input.
- Esc or Q: exit.

The left panel is the verified **original level map**, displayed with
**diagnostic grayscale tiles**; it displays the recovered original RAM player
position and direction as an arrow. The right panel shows the original
**10,240-byte interleaved R59 raster buffer** unpacked to 128×80 pixels and
magnified 4×, in **debug grayscale only**. Until the missing real renderer
compositor writes that work RAM, its output may be blank. **It is not the
original game screenshot, Genesis VDP palette, or HUD.**

The live movement tick uses `zt_port_step_player_slice` and the previously
reconstructed R10/R11/R12 original controls, collision and corner correction
at 60 ticks/s. There is no fabricated independent movement engine. A negative
result stops advancing rather than concealing an unresolved original game
state. It is *not* the complete original R13/R14 gameplay scheduler.

ROM-free verification:

```
make clean
make -j8 all test-native-raster test-rom-discovery
```

`tests/test_native_play.c`: every R59 framebuffer address once, row-major
unpacking, buffer bounds/rollback, R10 keyboard bit mapping and no fabricated
fire/weapon-select inputs. `tests/test_native_play_gui.c` is an **Xvfb-only
synthetic GUI smoke test**, not a cartridge game test.

**Cannot verify real ROM movement or original first-person frame generation
without the SHA-256-verified retail ROM.** Remaining priority: original scene
projection/wall renderer→VDP frame/palette/HUD; original game startup/frame
schedule; player interaction/actor population/AI/weapons/damage; Z80/YM2612/
PSG/DAC sound. ROM analysis/emulator references are for testing only, never
the final engine.
