#ifndef ZT_NATIVE_ORIGINAL_HUD_D98E_H
#define ZT_NATIVE_ORIGINAL_HUD_D98E_H
#include "reset_reference.h"
/* Original Genesis $00D98E..$00DAB7 status-bar tile builder.
 * Direct ROM table fetches at $16E618; only native C bus operations.
 * $2CDC's register-preserving CPU delay has no bus-visible effects.
 * The caller must provide original ROM-backed reads and actual VDP writes.
 * Host-side bus implementation is NOT a CPU emulator. */
int zt_native_original_hud_d98e(const ZTBus *bus);
#endif
