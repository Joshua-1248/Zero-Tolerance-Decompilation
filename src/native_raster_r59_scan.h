#ifndef ZT_NATIVE_RASTER_R59_SCAN_H
#define ZT_NATIVE_RASTER_R59_SCAN_H
#include <stddef.h>
#include <stdint.h>

/* Native, manually reconstructed Motorola 68000 R59 column scan:
 * original $D61E..$D73E, using existing R129/R130/R131/R132/R134 modules.
 * The original signed clipping ($D5CE..$D60A), hardware synchronization and
 * frame scheduler MUST already be handled by a higher-level engine.
 *
 * The historical A6=$FF8000 work-RAM map is fixed here, as in the recovered
 * retail code. The caller provides real work RAM and ROM assets; this module
 * never interprets original 68000 code, emulates console hardware or
 * substitutes a diagnostic image for the game renderer.
 */
#define ZT_R59_RAM_BASE UINT32_C(0x00FF0000)
#define ZT_R59_RAM_SIZE 65536u
#define ZT_R59_FRAME_BASE UINT32_C(0x00FF3926)
#define ZT_R59_FRAME_BYTES 10240u
#define ZT_R59_DEPTH_BASE UINT32_C(0x00FF6126)
#define ZT_R59_SOURCE_RAM_BASE UINT32_C(0x00FF6226)
#define ZT_R59_SOURCE_ROM_BASE UINT32_C(0x0000D074)

typedef struct {
    uint8_t *ram; /* Genesis work RAM, exactly 64 KiB, $FF0000..$FFFFFF. */
    size_t ram_length;
    const uint8_t *rom; /* Loaded, externally verified original retail ROM. */
    size_t rom_length;
    /* Original incoming registers before $D61E. The original code overwrites
     * D0.W, D1, D5.W, D6.W, A0, A4, A5 during setup and D2 at
     * $D67C on normal entry; an early $D670 RTS retains incoming D2. It
     * preserves D3,D4
     * except for projection/copy side effects. A3 carries callback address. */
    uint32_t d0, d1, d2, d3, d4, d5, d6, a3, sp;
} ZTR59ScanInput;

typedef struct {
    uint32_t d0,d1,d2,d3,d4,d5,d6,a0,a3,a4,a5,sp;
    uint32_t next_pc; /* Original $D73E, or $D5D6 when no columns. */
    uint16_t columns;
    uint32_t upper_copied, lower_copied;
    uint8_t source_mode; /* Original nonzero $FF119A -> RAM source banks. */
} ZTR59ScanOutput;

/* Returns 0 on success; -1 invalid pointers/size; -2 corrupt clipped bounds,
 * invalid mapped ranges or bad source. Atomic: RAM and output are unchanged
 * on failure. Internally stages the RAM copy so a failed later column cannot
 * leave earlier columns half rendered. ROM bytes are never modified.
 * On success modifies only original framebuffer bytes within supplied RAM.
 * This is a native renderer COMPONENT, not an X11 or Genesis game-frame loop.
 */
int zt_r59_scan_columns_native(const ZTR59ScanInput *in,ZTR59ScanOutput *out);
#endif
