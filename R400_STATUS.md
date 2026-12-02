# R400 — integrated standard executables

R399 gameplay retained. Standard `zt_pc` and `zt_pc_clang` now link the multiplayer frontend and all its simulation/rendering modules directly into the same ELF as single-player. No companion binary is needed. The menu invokes the same executable with `--multiplayer-runtime` in a child process; this intentionally isolates the native CPU/audio globals and parks the host menu, and it still uses a distinct match window. Closing that window returns to the original menu. No claim that this is an in-process/same-window mode.

The complete source archive now contains the freshly built binaries at its root, as well as the Makefile targets to rebuild them. Old R393 companion executables are not shipped. The label is now Start Multiplayer. The mode remains experimental.

## Verification
- GCC and Clang strict release builds succeeded; both report R400 and export `zt_mp_runtime_main`.
- Each executable was copied alone into an isolated directory. Actual X11 menu launch, independent native roster templates, verification of the child `/proc/PID/exe` identity, return to menu, and clean host exit passed for both compilers.
- Both integrated executables passed the actual retail quicksave 180-tick X11 regression (movement/fire masks 3, Spycam mask 3, independent map zoom -5,0,0,0, 3 audio commands, no audio failures).
- Original ROM, generated CPU source and original_c unchanged. Changes to existing host glue src/main.c and src/gui_x11.c are specifically for integrated dispatch/menu text. No new inter-map travel, projectile ownership or equipment behavior in this revision.
- Static transition audit: map selector at RAM $28FC, saved selector $28FD; $00101E calls $058A74 and $001024 restores saved selector. Native link path $01C9CA calls $01CF36 and branches according to mode, with $01CA0A saving the selector to $28FD. Campaign progression $058EFE increments $28FC and $058F0C looks up its validity via the native table. These are static findings only; the link protocol and world handoff have not been validated or integrated for independent inter-map travel.

Build: `make -j2 all` (requires X11 development headers in addition to prior dependencies). Run `./zt_pc` or `./zt_pc_clang` with original ROM beside executable, or `--rom /path/to/ROM`. Enable multiplayer and select Start Multiplayer in Multiplayer Options. No special launcher filename.

Direct diagnostic mode: `./zt_pc --multiplayer-runtime '/path/to/Zero Tolerance.bin' --new 2 0 dm 180`.
