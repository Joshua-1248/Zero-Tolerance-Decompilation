#ifndef ZT_NATIVE_NOCLIP_R245_H
#define ZT_NATIVE_NOCLIP_R245_H
/* Retail R245 bounds keep camera inside the 30x30 interior of the 32x32
 * render window. Shared between native CPU and recovered layout adapters. */
static inline int zt_r245_bound_coordinate(int x){return x<0x100?0x100:x>0x1eff?0x1eff:x;}
#endif
