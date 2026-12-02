#ifndef ZT_NATIVE_HUD_FLASH_R492_H
#define ZT_NATIVE_HUD_FLASH_R492_H
#include <string.h>
#include "native_hud_assets_r275.h"
/* Host-only SP HUD replacement. Use the snapshot actually composed, not the
 * live VDP (private inventory/map presentation can change sprite data).
 * As in MP R489, only the native CRAM-63 pixels keep the original flash. */
typedef struct {
    const uint8_t *mask;
    unsigned x,y,w,h;
    ZTR274HudPixel put;
    void *ctx;
    size_t count;
} ZTR492HudTarget;
static inline void zt_r492_hud_pixel(void *opaque,unsigned x,unsigned y,uint32_t rgb){
    ZTR492HudTarget *t=opaque;
    if(x<t->x||y<t->y||x-t->x>=t->w||y-t->y>=t->h)return;
    unsigned nx=(unsigned)((uint64_t)(x-t->x)*320/t->w),ny=(unsigned)((uint64_t)(y-t->y)*224/t->h);
    if(t->mask[ny*320+nx])return;
    t->put(t->ctx,x,y,rgb);t->count++;
}
static inline size_t zt_r492_hud_draw(const ZTR274Hud *legacy,const ZTR275Hud *whole,
        const uint8_t *rom,size_t len,const ZTNativeMenuVDP *displayed,const uint32_t *frame,
        unsigned vx,unsigned vy,unsigned x,unsigned y,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
    if(!displayed||!frame||!put||!w||!h||((!legacy||!legacy->loaded)&&(!whole||!whole->loaded)))return 0;
    if(!(((unsigned)displayed->cram[0x7e]*256u+displayed->cram[0x7f])&0xeeeu)){
        size_t n=zt_r274_hud_draw(legacy,frame,vx,vy,x,y,w,h,put,ctx);
        return n+zt_r275_hud_draw(whole,rom,len,displayed,frame,vx,vy,x,y,w,h,put,ctx);
    }
    uint16_t layers[320*224];uint8_t mask[320*224];
    /* Unsupported video mode: keep native pixels rather than guess. */
    if(zt_r491_dither_layers(displayed,layers,mask))return 0;
    uint32_t neutral[320*224];ZTNativeMenuVDP vdp=*displayed;
    vdp.cram[0x7e]=vdp.cram[0x7f]=0;
    memcpy(neutral,frame,sizeof neutral);
    for(unsigned i=0;i<320*224;i++)if(mask[i])neutral[i]=0xff000000u;
    ZTR492HudTarget t={mask,x,y,w,h,put,ctx,0};
    zt_r274_hud_draw(legacy,neutral,vx,vy,x,y,w,h,zt_r492_hud_pixel,&t);
    zt_r275_hud_draw(whole,rom,len,&vdp,neutral,vx,vy,x,y,w,h,zt_r492_hud_pixel,&t);
    return t.count;
}
#endif
