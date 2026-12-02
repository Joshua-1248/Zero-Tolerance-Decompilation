#ifndef ZT_NATIVE_RASTER_R59_ADVANCE_H
#define ZT_NATIVE_RASTER_R59_ADVANCE_H
#include <stdint.h>

/* Original retail M68000 $D71C..$D73D, at the end of the raster-column
 * loop.  Input D0/D5 are the original saved values after the MOVEM restore
 * at $D722 (not the temporary projection D0).  A0/A5 are the pre-callback
 * addresses (the original drawing callbacks save and restore both).
 * The stack pop, RTS, external drawing effects and hardware are NOT modeled.
 */
typedef struct {
    uint32_t d0,d1,d2,d5,d6,a0,a5;
} ZTR59AdvanceInput;
typedef struct {
    uint32_t d0,d2,d5,a0,a5;
    uint32_t next_pc; /* $D68A for next column or $D73E for RTS */
} ZTR59AdvanceOutput;
int zt_r59_advance_column_native(const ZTR59AdvanceInput *in,
                                  ZTR59AdvanceOutput *out);
#endif
