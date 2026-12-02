#ifndef ZT_NATIVE_RASTER_R59_COLUMN_H
#define ZT_NATIVE_RASTER_R59_COLUMN_H
#include "native_raster_r59_dispatch.h"
#include "native_raster_r59_span.h"
#include <stddef.h>
#include <stdint.h>

/* Native C linkage of the original 68000 $D69E..$D71B raster-column path
 * and its $4766..$48A6 copy callback. Entry is AFTER $D69A has saved D0/D5
 * on the original stack; the host must still handle that outer save/restore.
 * The callback only touches A0/A5 and memory; $D6E0/$D718 restore A0/A5.
 * This is NOT a standalone renderer, framebuffer allocation, ROM interpreter,
 * sound driver, or emulated Motorola 68000 CPU.
 */
typedef struct {
    uint8_t *bytes;
    size_t length;
    uint32_t base_address; /* Original Motorola 68000 linear bus address. */
} ZTR59RasterMemoryWindow;

typedef struct {
    ZTR59TopSpanInput top; /* D2/D3/D4/A4 and (A4)+ / $FF0E1A values. */
    uint32_t a0, a5, a3, sp; /* Registers at original $D69E. */
} ZTR59RasterColumnInput;

typedef struct {
    ZTR59TopSpanOutput projection;
    ZTR59RasterDispatchOutput upper, lower;
    uint32_t d0, d3, d4, a0, a5, a3, a4, sp;
    uint16_t upper_rows, lower_rows;
    uint32_t next_pc; /* Always $D71C on successful completion. */
} ZTR59RasterColumnOutput;

/* Copies upper then lower spans using the exact R91 callback byte order.
 * Windows represent caller-supplied original-addressed source and destination
 * memory; they MAY alias and MAY refer to a cartridge or RAM buffer. This
 * does not allocate a synthetic framebuffer or assume a particular asset.
 * Any required span outside either window is rejected before ANY writes.
 *  0: success; -1: invalid args; -2: required memory range not mapped.
 * On error neither the window contents nor *out is changed. If there are
 * zero drawn rows, memory window bytes may be NULL.
 * Returning at $D71C means the saved outer D0/D5 and column advance are
 * explicitly NOT consumed here; use the original $D71C..$D73E continuation.
 */
int zt_r59_draw_column_native(const ZTR59RasterColumnInput *in,
                              const ZTR59RasterMemoryWindow *destination,
                              const ZTR59RasterMemoryWindow *source,
                              ZTR59RasterColumnOutput *out);
#endif
