# Zero Tolerance RE #12 R316

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang), with the original verified 2 MiB retail ROM beside it. `--version` reports R316 experimental. F12 > Enhancements retains Extended Inventory and Responsive Movement from R315. Build both with `make -j2 all`.

Optional development-only companion export (no automatic restore yet):

```
mkdir -p inventory_continuations
ZT_INVENTORY_CONTINUATION_DIR="$PWD/inventory_continuations" ./zt_pc
```

With Extended Inventory enabled, normal floor password generation writes a separate `.zti` file for the full bank. The original password is unchanged. See R316_STATUS.md. The ROM is not included.
