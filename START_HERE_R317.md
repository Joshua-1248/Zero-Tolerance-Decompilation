# Zero Tolerance RE #12 R317

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) with the exact original 2 MiB retail ROM alongside. Both report R317 experimental. The original five-slot mode and Responsive Movement are retained; enable Extended Inventory through F12 > Enhancements and restart if necessary. Build: `make -j2 all`.

R316 companion capture is still opt-in: `ZT_INVENTORY_CONTINUATION_DIR` must name an existing writable directory. R317 adds a development-only restoration path. It requires an explicitly chosen matching companion at launch (no automatic file search):

```
ZT_INVENTORY_CONTINUATION_LOAD=/absolute/path/to/record.zti ./zt_pc
```

Enter the matching nine-character retail password in the original game. The first eligible password submission is the only attempt for that game thread; restart the program to choose a different record. The original password remains the authoritative campaign progress. If the companion is rejected the original password still works; no stale bank may be used. Restoration replays missing item pickup effects and normalizes transient item animation statuses just like the original world transition, then the original character grants run. The record must have all its owned passive items active and a centered carousel. This interface is experimental: controlled handoff and game-thread tests passed, but a complete real password-screen-to-campaign traversal is not yet verified. Do not rely on it as your only saved progress. It is not a full-game save state.

See R317_STATUS.md for tests and limits. Quicksave/Quickload are not implemented. No ROM is bundled.
