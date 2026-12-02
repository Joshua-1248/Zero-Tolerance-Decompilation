#ifndef ZT_MENU_INPUT_R43_H
#define ZT_MENU_INPUT_R43_H
#include "zt_r41_bus.h"
#include <stdint.h>
/* Caller owns the external routines; original CPU ROM targets are passed verbatim.
 * D0/D1/D3 and A0 are the argument registers on entry, not invented API states.
 * PC == 0xFFFFFFFF denotes the saved A1 indirect per-frame handler. */
typedef int (*ZT43MenuHook)(void *user,const ZTBus *bus,uint32_t pc,
                            uint32_t a0,uint16_t d0,uint16_t d1,uint16_t d3);
/* Returns 0 on original exit, 1 if host's frame budget expires, negative error.
 * The original has no frame budget: it's only protection for standalone tests. */
int zt43_menu_controller(const ZTBus *bus,ZT43MenuHook call,void *user,
                         uint32_t saved_a1,unsigned max_frames);
#endif
