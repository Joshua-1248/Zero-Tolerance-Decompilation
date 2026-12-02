# RE #15 R414 — Live elevator retargeting and full Linux builds

Bot logic evaluates the actual intermediate exit's walkable region and reachable player goals while riding. Cancel a now-unnecessary stop when the target route immediately reboards the same shaft; request a previously unplanned intermediate stop if a reachable destination now requires leaving. With no reachable target while stopped in an intermediate vestibule, resume the saved native direction and exit at the terminal. This is a target-loss fallback, not general autonomous exploration or dead-end classification. Bot commands do not write elevator state, height, positions, or floor indices directly.

Retail ROM verification: 12/12 new tests per compiler, covering both Space Colony two-floor shafts in both directions: cancel planned stop, request new stop, and lose the target after intermediate disembarkation. Earlier R413 lift stops (10/10), Space Colony complete rides (4/4), R412 stairs (28/28), extended routes (8/8), same-floor detours (2/2), High-Rise terminal rides (4/4), R411 triangle combinations, R409 synthetic floors, R408 stuck recovery, R406 goal selection and R407 Spycam regressions pass with GCC and Clang. These are controlled native C movement/tile/floor-adapter tests on retail maps, not full multiplayer gameplay or 32-bot performance tests. Mid-ride graph evaluation may increase CPU cost; benchmarking and combat interruption tests remain outstanding.

Build: `make -j2 all` (full native integrated game, both compilers). Launch `./zt_pc` or `./zt_pc_clang` from the package root with your private original retail ROM beside the executable, or `--rom '/path/to/Zero Tolerance.bin'`. Linux x86-64, ROM excluded. Fresh binaries at package root. See verification/r414 for build and test logs. Original C files unchanged from R413. 

Reproduce: `make test-r414-lift-retarget test-r413-lift-stops test-r412-retail-regions ROM='/path/to/Zero Tolerance.bin'`. No live multiplayer match tested for this revision.

Both executable CLI smoke suites pass: 48/48 exact-ROM native map copies, rooftop spawn and wrong-ROM rejection, and R414 version reporting per compiler.
