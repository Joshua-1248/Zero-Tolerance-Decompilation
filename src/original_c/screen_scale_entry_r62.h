#ifndef ZT_SCREEN_SCALE_ENTRY_R62_H
#define ZT_SCREEN_SCALE_ENTRY_R62_H
#include <stdbool.h>
#include "zt_r41_bus.h"
/* R42 entry at 00D49A skips when scale==cached scale. R60 mode-switch JMP
 * to 00D494 instead loads D0 and branches straight to 00D4A6, always
 * re-rendering. 0=unchanged, 1=rendered, -1=invalid bus, -2=host guard.
 * The original 68k bypass does not read A6-29154 before the update. */
int zt_r62_screen_vertical_scale(const ZTBus *bus,bool from_d494);
#endif
