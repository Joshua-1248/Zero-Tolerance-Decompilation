# RE #8 R177 — Verified regression results

The following commands completed successfully against the complete R176-derived source and generated 68000/Z80 modules:

```sh
make -j4 all test-r177-raster test-r175-hint test-r166-smooth test-r165-cheats
make -j2 test-r176-window test-r174-sprite test-r173-status test-r172-beam test-r171-ports test-r170-ports test-r169-dma test-r168-shadow test-r167-vdp
make -j4 test-r169-game test-r170-game test-r171-game test-r172-game test-r173-game test-r174-game test-r175-game test-native-original-menu test-r176-window
```

- Native GCC binary: built successfully.
- Native Clang binary: built successfully.
- CPU-time raster event test: GCC **PASS**, Clang **PASS**.
- Clang AddressSanitizer + UndefinedBehaviorSanitizer (host adapter linked with normal generated game objects): **PASS**. Does not sanitize the original game objects compiled without sanitizers.
- Original-game 68000 bus tests: R169–R175 **PASS**, both compilers.
- R176 original-ROM-texture wall enhancement / setting persistence ROM-independent test: **PASS**, both compilers.
- R167–R174 VDP/window/SH/DMA/port/HV/sprite hardware tests: **PASS**, both compilers.
- R166 smooth presentation and R165 cheats: **PASS**, both compilers.
- R138 and R141 original-menu/VBlank tests: **PASS**, both compilers.

No original retail ROM was supplied; therefore there was no live gameplay test with an actual cartridge, no ROM-versus-PC frame differential, and no verification of the original IRQ4 vector/handler. This release retains a synthetic timing model and **does not claim cycle-exact Sega Genesis or game 1:1 parity**.
