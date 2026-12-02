# Zero Tolerance native-C recovery accelerator

Scope: original Genesis title/menu. **Not a playable build.**

Recovered original C callbacks: **17 unique**.
Native startup bridge cases: **8**.
Unimplemented: **9**.

| Original 68000 address | Native bridge | R91 source listing | Original C line |
|---|---|---|---|
| 0x00E238 | implemented_subroutine | map_collision_e1b2_r11_decoded.asm:103 | 27 |
| 0x001A34 | implemented_subroutine | video_and_link_1a0c_r8_decoded.asm:18 | 56 |
| 0x001A0C | implemented_subroutine | video_and_link_1a0c_r8_decoded.asm:4 | 57 |
| 0x0C633A | implemented_subroutine | high_rom_dispatch_wrapper_r63_decoded.asm:4 | 59 |
| 0x000CAA | implemented_subroutine | vdp_clear_full_caa_r39_decoded.asm:5 | 59 |
| 0x000C5A | implemented_subroutine | vdp_clear_fast_c5a_r39_decoded.asm:5 | 59 |
| 0x001F72 | implemented_subroutine | vdp_bulk_transfer_r62_decoded.asm:4 | 61 |
| 0x05755E | implemented_subroutine | jit_cluster_14_05755e_r64_decoded.asm:4 | 79 |
| 0x00079A | UNIMPLEMENTED | vdp_flush_79a_r40_decoded.asm:5 | 84 |
| 0x000D36 | UNIMPLEMENTED | link_stream_d36_r40_decoded.asm:5 | 84 |
| 0x00D760 | UNIMPLEMENTED | sound_dispatch_d760_r15_decoded.asm:4 | 95 |
| 0x001D18 | UNIMPLEMENTED | mode_buffer_cleanup_r62_decoded.asm:4 | 123 |
| 0x01C0F6 | UNIMPLEMENTED | link_exchange_c0f6_decoded.asm:5 | 125 |
| 0x01C52C | UNIMPLEMENTED | link_message_c52c_r38_decoded.asm:6 | 125 |
| 0x01C03A | UNIMPLEMENTED | link_enqueue_tx_c03a_decoded.asm:5 | 128 |
| 0x0C6344 | UNIMPLEMENTED | high_rom_dispatch_wrapper_r63_decoded.asm:12 | 131 |
| 0x0029DA | UNIMPLEMENTED | menu_graphics_29da_r43_decoded.asm:6 | 131 |

## Automated procedure

1. Trace original menu dependency targets together, not one at a time.
2. Recover and verify bounded original 68000 behavior in native C.
3. Use frame stepping and VDP snapshots in a reference debugger for real presentation state.
4. Compare the native C state and rendered frames to original cartridge execution.
5. Merge only verified source-backed functionality into the native engine.

The first outstanding original startup callback is `0x00079A`.
The original ROM is *not* copied into the report or release archive.
