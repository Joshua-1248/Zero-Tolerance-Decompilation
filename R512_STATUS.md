# RE #18 R512 — Beyond engine-leaf expansion

Base R511. Added 13 candidate leaf bodies (350 opcode bytes per profile) in `beyond_zero_tolerance/source/bzt_engine_leaves.c/.h`, generated from retained retail C and R505's recorded unique RTS-ended span matches for both prototypes. The generator independently hashes the supplied exact retail ROM spans. The dispatcher rejects mismatched spans before state mutation and preserves original PC-relative diagnostic offsets, instruction order and flags. No ROM instruction fetch. The caller must still authenticate the full prototype ROM. The 17 R511 rendering leaves are untouched.

- Four VDP helpers (clear selected destination, clear loop, interrupt-masked clear, 128-byte palette transfer).
- One interleaved raster-copy helper, one approximate distance arithmetic helper.
- Two RAM flag setters/clearers, two packed-bit stream helpers, two byte XOR/rotate stream helpers, one 64-byte sound-command ring enqueue helper (caller supplies registers and ring pointers).
- Per compiler: 6,656 complete CPU/RAM/ordered bus comparisons, 95,998 instruction steps, 51,456 bus writes, 700 single-byte corruption rejections. An initial independent palette-transfer assertion incorrectly assumed both halves of a longword went to the same VDP address; corrected to check alternating C00000/C00002. Reference is retained retail C; test fixtures populate the recorded prototype addresses with original retail spans. Neither genuine BZT prototype was available in the current environment. Actual-ROM mode remains supported using BZT_3M and BZT_JUNE.
- Both production Linux executables rebuilt and report R512. Retail menu dump hashes match between GCC and Clang. No complete campaign test performed. New routines have no live BZT caller yet. Parent menu, character selection and gameplay remain unreconstructed; Start and Options still stop at the R510 development boundaries. No Underground changes, and no ROMs distributed.

Run `ZT_ROM='/path/to/Zero Tolerance.bin' bash verification/r512/run_tests.sh` then `make -j2 build/zt_pc build/zt_pc_clang`.
