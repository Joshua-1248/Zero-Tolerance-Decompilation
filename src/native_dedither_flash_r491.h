#ifndef ZT_NATIVE_DEDITHER_FLASH_R491_H
#define ZT_NATIVE_DEDITHER_FLASH_R491_H
#include "native_menu_vdp.h"
#include "native_window3d_r176.h"
#include "native_dedither_r298.h"
/* Match the actual composited VDP snapshot (including private smooth or
 * inventory changes), never the later live palette. No RGB-based inference
 * of flash ownership. The original geometry-specific pass is separate. */
static inline size_t zt_r491_game_dither_map(const ZTNativeMenuVDP *v,const uint32_t *rgb,
        const uint16_t *owner,int gameplay,uint16_t *layers,uint32_t *map){
    uint8_t flash[320*224];
    int active=gameplay&&(((unsigned)v->cram[0x7e]*256u+v->cram[0x7f])&0xeeeu);
    if(zt_r491_dither_layers(v,layers,active?flash:NULL)){
        memset(map,0,320u*224u*sizeof *map);return 0;
    }
    if(active){
        unsigned vx=0,vy=0;int view_ok=!zt_r209_find_view(v,owner,&vx,&vy);
        uint32_t neutral[320*224];memcpy(neutral,rgb,sizeof neutral);
        for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
            unsigned i=y*320+x;
            if(flash[i]&&(!view_ok||x<vx||x>=vx+256||y<vy||y>=vy+80)){
                neutral[i]=0xff000000u;layers[i]=0;
            }
        }
        zt_r474_card_text_guard(neutral,layers);
    }else if(gameplay)zt_r474_card_text_guard(rgb,layers);
    return zt_r298_dither_map(rgb,layers,320,224,map);
}
#endif
