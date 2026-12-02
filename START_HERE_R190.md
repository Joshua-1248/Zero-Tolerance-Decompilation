# Zero Tolerance RE #8 — Start here (R190)

**R190 follows R189 (`4a57fd5`)** and adds CPU-to-VDP FIFO **deferred memory writes** to the native 68000 game path. Until a queued word's scheduled access slot, VRAM/CRAM/VSRAM and SAT cache keep their old contents. The VDP destination address already advances when the CPU accepts the write. Original game-code modules and existing Linux PC enhancements are preserved.

The archive includes the complete source/Git history, rebuilt Linux GCC and Clang programs (`zt_pc`, `zt_pc_clang`), retained original-code build objects, ROM-independent tests and technical reports. **Retail cartridge ROM not included.**

From the extracted source folder:

```bash
make -j2 all
make -j2 test-r190-fifo test-r190-game test-r189-fifo test-r189-game
```

See `R190_STATUS.md` for detailed behavior, tests and fidelity limitations. DMA and its bus stalls are still synchronous/approximate. The native FIFO scheduler is not cycle-exact and cannot substitute for retail-ROM validation.
