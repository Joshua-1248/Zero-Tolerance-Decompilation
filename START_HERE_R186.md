# Zero Tolerance — RE #8 R186

R186 continues R185 `d022a46` with a Genesis-native SAT linked-list correction.

See `R186_STATUS.md` for technical rationale and limitations.

```sh
make -j8 all
make test-r186-sat-cycles test-r185-budget test-r184-im2 test-r183-blank
./zt_pc /path/to/user_owned_verified_Zero_Tolerance.rom
# Or: ./zt_pc_clang /path/to/user_owned_verified_Zero_Tolerance.rom
```

Both compiled Linux game executables reside at the project root. No retail ROM is bundled. The complete Git history is in `.git`.
