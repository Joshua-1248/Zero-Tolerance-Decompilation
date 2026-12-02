#ifndef ZT_NATIVE_ORIGINAL_MENU_ANIM_R147_H
#define ZT_NATIVE_ORIGINAL_MENU_ANIM_R147_H
#include "reset_reference.h"
#include <stdint.h>
/* Source-backed translation of original $0C68F0 text/plane switch,
 * $0C683C/$0C6896 32-frame scroll/sprite refresh and $0C6A50 cleanup. */
typedef int (*ZTR147Vblank)(void *,const ZTBus *);
int zt_native_original_menu_refresh_c68f0(const ZTBus *b);
int zt_native_original_menu_cleanup_c6a50(const ZTBus *b,
                                             uint32_t d0, uint16_t d2);
/* +1 for original $C683C (Up), -1 for $C6896 (Down). */
int zt_native_original_menu_anim_r147(const ZTBus *b,int direction,
                                  ZTR147Vblank frame,void *ctx,unsigned *frames);
#endif
