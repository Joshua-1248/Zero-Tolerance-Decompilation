#include "native_enhancements_r160.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint32_t frame[320*224];
int main(void){
    ZTR160Enhancements e;
    zt_r160_enhancements_defaults(&e);
    for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
        uint32_t color=0x101010u;
        if(x>=32&&x<288&&y>=53&&y<134)
            color=(x&1u)?0x555555u:0x777777u;
        frame[y*320u+x]=color;
    }
    e.remove_vertical_striping=1;
    zt_r160_enhance_view(&e,frame,320,320,224);
    assert(frame[80*320+100]!=0x777777u);
    assert(frame[80*320+30]==0x101010u);
    assert(frame[135*320+100]==0x101010u);
    assert(zt_r160_enhancements_save(&e,"/tmp/zt_r160_enhancements.cfg")==0);
    e.remove_vertical_striping=0;
    assert(zt_r160_enhancements_load(&e,"/tmp/zt_r160_enhancements.cfg")==0);
    assert(e.remove_vertical_striping==1 && e.smooth_gradients==0);
    remove("/tmp/zt_r160_enhancements.cfg");
    for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++)
        frame[y*320u+x]= y<91?0x202020u:0x2e2e2eu;
    e.remove_vertical_striping=0;e.smooth_gradients=1;
    zt_r160_enhance_view(&e,frame,320,320,224);
    assert(frame[90*320u+150]!=0x202020u);
    assert(frame[90*320u+10]==0x202020u);
    /* R288: migrate old all-textures option and persist all 128 independent masks. */
    const char *cfg="/tmp/zt_r288_enhancements.cfg";FILE *f=fopen(cfg,"w");assert(f);fputs("high_resolution_hud=1\n",f);fclose(f);
    zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,cfg));assert(zt_r288_hd_mask(&e)==ZT_HD_ALL);
    for(unsigned m=0;m<=127u;m++){
        f=fopen(cfg,"w");assert(f);fprintf(f,"high_resolution_textures=%u\nquick_kick=%u\n",m,m&1);fclose(f);
        zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,cfg));assert(zt_r288_hd_mask(&e)==(m&ZT_HD_ALL));
        e.hd_texture_mask_set=1;e.hd_texture_mask=m;e.quick_kick=m&1;
        assert(!zt_r160_enhancements_save(&e,cfg));zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,cfg));
        assert(e.quick_kick==(int)(m&1));assert(zt_r288_hd_mask(&e)==(m&ZT_HD_ALL));assert(zt_r290_geometry(&e)==!!(m&ZT_HD_WORLD));assert(zt_r288_high3d(&e)==!!(m&ZT_HD_WORLD));
    }
    remove(cfg);e.hd_texture_mask=ZT_HD_RETIRED_PLANES;e.smooth_gradients=1;e.remove_vertical_striping=0;
    for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++)frame[y*320u+x]=y<91?0x202020u:0x2e2e2eu;
    zt_r160_enhance_view(&e,frame,320,320,224);assert(frame[90*320u+150]!=0x202020u);
    assert(zt_r288_high3d(&e)&&!zt_r290_geometry(&e));
    puts("PASS R288 migration, all 128 texture masks, automatic world path, retired plane bit ignored, gradient restored");
    puts("PASS R160 presentation-only stripe/gradient enhancement boundaries");
    return 0;
}
