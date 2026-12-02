#ifndef BZT_FRONTEND_GRAPHICS_H
#define BZT_FRONTEND_GRAPHICS_H
#include "bzt_native.h"
/* $98B98/$98C32 in the 3 MiB prototype: recursive byte-pair dictionary
 * expansion into VDP longword writes. Bounded on malformed input. */
typedef struct { size_t end_offset; unsigned blocks, bytes, longwords; } BZTGraphicsResult;
int bzt_graphics_unpack(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint32_t source,unsigned tile,BZTGraphicsResult *);
/* Original frontend font transfer, not the complete menu scene. */
int bzt_frontend_font(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,int main_menu,BZTGraphicsResult *);
/* Bounded menu tile upload from the original setup routine. Stops before
 * the next map/layout routine. The two prototypes produce identical font
 * and main-menu tile data, but their 64-byte prefix assets can differ. */
int bzt_frontend_menu_assets(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,BZTGraphicsResult *,uint32_t *next_pc);
/* Initial menu scene through layout and palette staging, stopping before
 * the native fade-in call (the fade and interactive menu are outstanding). */
int bzt_frontend_menu_prepare(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,BZTGraphicsResult *,uint32_t *next_pc);
/* $DAE..$DD3: pending sound flush and two word clears. Stop at native
 * preparation call; the remaining frontend state machine is not executed. */
int bzt_frontend_prefix(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint16_t sr,unsigned poll_limit,uint32_t *next_pc);
#endif
