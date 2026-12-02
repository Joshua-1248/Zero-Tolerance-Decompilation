#ifndef ZT_NATIVE_ORIGINAL_MODE_R143_H
#define ZT_NATIVE_ORIGINAL_MODE_R143_H
#include "startup_menu_r44.h"
/* Source-backed original $001D46 gate and $011286 palette transition.
 * Calls external entry points explicitly. Never substitutes a fake callback. */
int zt_native_original_mode_1d46(const ZTBus *bus, ZT44MenuRegs *regs,
                                 ZT44StartupCall external, void *ctx);
int zt_native_original_palette_11286(const ZTBus *bus, ZT44MenuRegs *regs,
                                     ZT44StartupCall external, void *ctx);
/* $000BAE VDP CRAM 64-word transfer with original FF0002 ready gate. */
int zt_native_original_cram_bae(const ZTBus *bus, ZT44MenuRegs *regs);
/* Original R91 $00D494 entry into its source-backed scaling routine. */
int zt_native_original_scale_d494(const ZTBus *bus, ZT44MenuRegs *regs);
#endif
