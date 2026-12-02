# R335 — Smooth Presentation deadline recovery and solid-wall Quickload validation

Parent R334. Validation-only revision: shipped R330 `zt_pc` and `zt_pc_clang`, original code and production source remain unchanged. Retail ROM SHA-256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb (ROM not included).

## Scratch rendering

Existing R215 worker regression passed with GCC and Clang. New R335 synthetic-renderer test forces periodic CPU-budget expiry and final wall-clock deadline expiry, both with and without tracing. Four failures per compiler are deliberately induced, not crashes in the retail game. Every test asserts fault 0x2130, rejection of the incomplete raster, usable native fallback, retry cooldown, subsequent successful rendering and unchanged live input snapshot. Both compilers pass all four recovery cases. The synthetic long sleep may exceed the wall ceiling before the final check; this is not proof of hard preemptive cancellation. See `verification/r335/deadlines.log`.

Actual release executable X11 profiling used the R334 combined settings (no-clipping, invincibility, Extended Inventory, Responsive Movement, Modern Controls, Window-Resolution 3D, Smooth Presentation, stabilized frame rate; HD textures off) at 1280x896 and 1920x1080. Ten three-second movement combinations per executable, plus inventory inputs, in an isolated first campaign. Separate runs avoid simultaneous executable contention. 41 complete profiler intervals per executable recorded GCC 1,893 scratch attempts, zero failures/timeouts, maximum observed scratch time 8.209 ms; Clang 1,887 attempts, zero failures/timeouts, maximum 26.625 ms. These maxima are measurements of this environment, not a general compiler benchmark. No game stop or crash report observed. The profiler intentionally disables Quicksave; it is unset for the next regression. The previous R334 sampled timeout was not reproduced in these sessions.

## Solid-wall save/load

Actual release executable X11 tests with the same enhancements and profiler disabled. The test reads the authentic Quicksave RAM section using a compiler-built layout helper and checks both the file checksum and retail ROM identity. Map classification follows the original tile-property lookup. Each executable started at floor 00, (0x0f80,0x1d80), then moved into solid tile 0xbc (property 0x01) at (0x0f80,0x1ade) through real keyboard input. Both successfully Quickloaded an unmodified earlier save captured at that solid tile and a subsequent save confirmed the same position and solid classification. The sampled title after reload reported native fallback, awaiting original render trace, with zero reported scratch failures/timeouts. The game remained running. This validates safety in this specific solid tile, not full high-resolution rendering inside every wall or pixel-perfect visual output.

## Run

From the source root:

```
make test-r215 test-r335-scratch-deadlines
make build/r335_snapshot_ram_offset_gcc build/r335_snapshot_ram_offset_clang
python3 tests/test_r335_noclip_profile_x11.py /path/to/retail.bin ./zt_pc gcc-profile.log
python3 tests/test_r335_noclip_profile_x11.py /path/to/retail.bin ./zt_pc_clang clang-profile.log
python3 tests/test_r335_solid_tile_x11.py /path/to/retail.bin ./zt_pc build/r335_snapshot_ram_offset_gcc
python3 tests/test_r335_solid_tile_x11.py /path/to/retail.bin ./zt_pc_clang build/r335_snapshot_ram_offset_clang
```

Run tests separately. X11 tests require Python/Pillow, Xvfb, libX11, libXtst, and xwininfo. Logs and exit statuses are in `verification/r335/`. Scratch and layout diagnostic tests were compiled; release binaries were not rebuilt. User's original crash remains unreproduced. Additional floors, all geometry types, physical gamepads, HD replacement assets and audible sound output are outside this sweep.
