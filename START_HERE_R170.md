# RE #8 — R170: Start Here

R170 is the latest full-source continuation of R169 `db66635`.

* Read `R170_STATUS.md` for the scope and limitations.
* Use `build/zt_pc` (GCC) or `build/zt_pc_clang` (Clang), supplying your own
  legally obtained original retail ROM; the ROM is not distributed.
* Build both Linux versions with `make -j2 all`.
* Run the non-ROM VDP tests with `make test-r170-ports test-r170-game`.
* To test full gameplay against a retail image, set `ROM=...` per `Makefile`.
* Preserve existing options and original-game behavior when enhancements are
  disabled. Do not base subsequent revisions on older R165/R166/R167 archives.
