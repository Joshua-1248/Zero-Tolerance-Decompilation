# RE #12 R331 validation checkpoint

Use `zt_pc` (GCC) or `zt_pc_clang` (Clang), both unchanged R330. No new playable binary is required for this test-only checkpoint. Place the verified retail ROM beside the executable. Read `R331_STATUS.md` for the new campaign-lifecycle verification and its scope.

To rerun the new diagnostics from source:

```sh
make test-r331-lifecycle ROM='/path/to/Zero Tolerance.bin'
```

The regression creates temporary quicksave fixtures; it does not touch the player's real quicksave. No retail ROM is included in the archive.
