# RE #18 R513 — Start here

Fresh Linux GCC `zt_pc` and Clang `zt_pc_clang` at the root. Use your own ROMs. `./zt_pc --campaign beyond --rom '/path/to/Beyond Zero Tolerance (Prototype).bin' --gui` (or choose Beyond at startup). Original July Options and character selection now work in the native development runtime; cold single-player confirmation loads the first floor and stops before actor/window setup at $973C4. No BZT gameplay yet. June and Underground not expanded. See `R513_STATUS.md` and `verification/r513/` for precise limits and tests.

Build: `make -j2 build/zt_pc build/zt_pc_clang`.
