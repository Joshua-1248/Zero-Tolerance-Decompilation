#ifndef ZT_NATIVE_RASTER_R59_MATH_H
#define ZT_NATIVE_RASTER_R59_MATH_H
#include <stdint.h>

/* Bounded native-C reconstruction of original M68000 0x00D61E..0x00D673.
 * Precondition: caller has completed the original R59 signed-clip prefix
 * and the original hardware-sync gate. NOT a complete wall renderer. */
typedef struct {
    uint16_t left;      /* Original FF0E64 (A6 - 0x719C) */
    uint16_t right;     /* Original FF0E68 (A6 - 0x7198) */
    uint16_t mode;      /* Original FF119A (A6 - 0x6E66) */
    uint32_t d0,d1,d5,d6; /* Incoming M68000 data registers, upper-word semantics retained */
} ZTR59ColumnInput;
typedef struct {
    uint32_t a0,a4,a5,d0,d1,d5,d6;
    uint8_t short_column; /* 1 when original D670 branches to RTS D5D6 */
} ZTR59ColumnOutput;
/* Pure C, no emulation/recompilation. Input/output must be non-null. */
int zt_r59_prepare_column_native(const ZTR59ColumnInput *in,
                                 ZTR59ColumnOutput *out);
#endif
