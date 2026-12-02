#ifndef ZT_NATIVE_ORIGINAL_PALETTE_R145_H
#define ZT_NATIVE_ORIGINAL_PALETTE_R145_H
#include "zt_r41_bus.h"
#include <stdint.h>
/* Original $01F85E palette transition, using the $01F648 CRAM transfer and
 * $01F5FE frame-wait semantics. The supplied callback advances one original
 * VBlank frame; host code schedules it, not an emulated 68000/Z80.
 * No ROM or game artwork is embedded in this implementation. */
typedef int (*ZTNativePaletteFrame)(void *context,const ZTBus *bus);
int zt_native_original_palette_1f85e(const ZTBus *bus, uint32_t source_a0,
                                      uint16_t delay_frames,
                                      ZTNativePaletteFrame frame,
                                      void *context, unsigned *frames,
                                      unsigned *updates);
/* RE6 R148: original $01F866 fade to black, the inverse of $01F85E.
 * Uses the same original VBlank callback and CRAM transfer sequence. */
int zt_native_original_palette_1f866(const ZTBus *bus, uint32_t source,
                                      uint16_t delay, ZTNativePaletteFrame frame,
                                      void *context, unsigned *frames,
                                      unsigned *updates);

#endif
