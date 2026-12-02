# Zero Tolerance RE #12 R318

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) with your exact original 2 MiB retail ROM alongside. Both report R318. Build using `make -j2 all`.

Enable Extended Inventory in F12 > Enhancements and restart before starting a campaign. Responsive Movement remains optional and unchanged. Original passwords and original five-slot mode are retained.

To capture companion records, create a writable directory and launch with:

```
ZT_INVENTORY_CONTINUATION_DIR=/absolute/path/to/directory ./zt_pc
```

To restore a chosen record, launch with:

```
ZT_INVENTORY_CONTINUATION_LOAD=/absolute/path/to/record.zti ./zt_pc
```

From the original title choose Options, then Enter Password. Enter the matching nine characters using the original password keyboard and choose DONE. Exit Options, start the campaign, and select a character as usual. The original game decodes the password before the roster and enters the campaign after the roster. R318 correctly tracks that order. The record is restored before original character-specific equipment grants; those grants can change final amounts. A mismatched record does not prevent normal retail-password continuation. The selected companion is attempted only once per game thread; restart to select a different record.

The companion remains an opt-in developer interface, not an in-game file picker or a full save state. Tested using controller-input sequences through the real password UI, a password produced by the original encoder with a controlled fixture, and genuine campaign startup. Not a natural full campaign completion/restart test. Keep the original password separately. Quicksave and Quickload are not yet implemented; see `R318_QUICKSAVE_STATE_AUDIT.md` for the next implementation boundary.
