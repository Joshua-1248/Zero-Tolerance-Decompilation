# Zero Tolerance RE #12 R313

Use `zt_pc` (GCC) or `zt_pc_clang` (Clang). Both contain the latest centered continuous inventory enhancement. The two names will stay stable across releases; version information is inside the program (`--version`).

Place your verified 2 MiB retail ROM beside the executable. No ROM is bundled. In F12 > Enhancements set Extended Inventory to On, exit and relaunch. Begin a new game. The original five visible slots scroll one position at a time through all 15 logical slots; empty slots are selectable. With Modern Controls, E and R default to next and previous item. The enhancement is Off by default; original mode is unchanged in tested cases. Do not use an original Genesis password as a lossless save for expanded inventory.

Build: `make -j2 all` (GCC and Clang, X11/libpng/OpenSSL development dependencies, Python 3 and GNU Make). Outputs: `build/zt_pc` and `build/zt_pc_clang`. The old R301 reference build is available separately via `make r301-reference`. See `R313_STATUS.md` for tests and limitations.
