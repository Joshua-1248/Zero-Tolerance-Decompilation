/* R176: Original-view-compatible, independent-resolution live overlay tests.
 * Synthetic ZMAP/texture scene only. No retail ROM or gameplay screenshots. */
#define _POSIX_C_SOURCE 200809L
#include "native_window3d_r176.h"
#include "native_enhancements_r160.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static uint8_t rom[2097152],ram[65536],cram[128];
static uint32_t frame[320u*224u],low[256u*80u],out[512u*320u];
static void init(ZTR162WorldScene *s){
    memset(rom,0,sizeof rom);memset(ram,0,sizeof ram);
    ram[0x1024]=0x00;ram[0x1025]=0xff;ram[0x1026]=0x7c;ram[0x1027]=0xd6;
    ram[0x7bc6+1]=1;rom[0xe23eu+1]=1;
    for(unsigned i=0;i<8;i++)ram[0x63c6+i*2+1]=1;
    for(unsigned x=8;x<24;x++)ram[0x7cd6+12*32+x]=1;
    for(unsigned y=5;y<27;y++){
        ram[0x7cd6+y*32+8]=1;ram[0x7cd6+y*32+23]=1;
    }
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++){
        unsigned c=(x+y)%14+1;
        rom[0x12ef26u+512u+x*32u+y]=(uint8_t)((c<<4)|((c%14u)+1));
    }
    for(unsigned i=0;i<16;i++)cram[i*2+1]=(uint8_t)((i&7u)<<1u);
    *s=(ZTR162WorldScene){ram,sizeof ram,rom,sizeof rom,cram,sizeof cram,
            15u*256u+128u,17u*256u+128u,0,-256,0};
}
int main(void){
    ZTR162WorldScene scene;
    ZTR176WindowStats st;
    ZTR160Enhancements opt;
    unsigned actor_x=0,actor_y=0;
    int found=0;unsigned not_scaled=0;
    char path[]="/tmp/zt_r176_config_XXXXXX";
    int fd;
    init(&scene);
    assert(zt_r162_world_render(&scene,low,256u*80u,256u,256u,80u,NULL)==0);
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        frame[(53u+y)*320u+(32u+x)]=low[(size_t)y*256u+x]&0xffffffu;
        if(!found && x>=64u&&x<=191u && y>=24u&&y<56u &&
           (low[(size_t)y*256u+x]>>24u)){
            actor_x=x;actor_y=y;found=1;
        }
    }
    assert(found);
    /* Emulate original actor/foreground pixel that differs from lowres wall. */
    frame[(53u+actor_y)*320u+(32u+actor_x)]=0x00fa19e4u;
    assert(zt_r176_wall_overlay(&scene,frame,320u*224u,320u,
                   out,512u*320u,512u,512u,320u,&st)==0);
    assert(st.wall_pixels>500u && st.replaced_pixels>100u &&
           st.protected_pixels>0u);
    for(unsigned y=0;y<320u;y++)for(unsigned x=0;x<512u;x++){
        unsigned sy=y/4u,sx=x/2u;
        uint32_t px=out[(size_t)y*512u+x];
        if(sx==actor_x&&sy==actor_y)assert(px==0u);
        if(px && px!=low[(size_t)sy*256u+sx])not_scaled++;
    }
    assert(not_scaled>100u); /* independent geometry/texel sampling */
    /* Representative 2560x1440 letterboxed 4:3 game viewport: the actual
     * host 3D rectangle is roughly 1645x514. Prove this is an independent
     * raycast at output resolution and respects allocated bounds. */
    {const unsigned rw=1645u,rh=514u;
     uint32_t *large=(uint32_t*)malloc((size_t)rw*rh*sizeof(uint32_t));
     ZTR176WindowStats big={0};
     assert(large);
     assert(zt_r176_wall_overlay(&scene,frame,320u*224u,320u,
                   large,(size_t)rw*rh,rw,rw,rh,&big)==0);
     assert(big.replaced_pixels>st.replaced_pixels);
     free(large);
    }
    {uint32_t saved=out[0];
     assert(zt_r176_wall_overlay(&scene,frame,320u*224u,320u,
              out,512u*320u,512u,4097u,320u,NULL)==-1);
     assert(out[0]==saved);
     scene.ram_len=0;
     assert(zt_r176_wall_overlay(&scene,frame,320u*224u,320u,
              out,512u*320u,512u,512u,320u,NULL)==-1);
     assert(out[0]==saved);
    }
    zt_r160_enhancements_defaults(&opt);
    assert(!opt.window_resolution_3d);
    fd=mkstemp(path);assert(fd>=0);close(fd);
    opt.window_resolution_3d=1;
    assert(zt_r160_enhancements_save(&opt,path)==0);
    zt_r160_enhancements_defaults(&opt);
    assert(zt_r160_enhancements_load(&opt,path)==0);
    assert(opt.window_resolution_3d);
    unlink(path);
    printf("PASS R176: %u wall px, %u safe replacements, %u protected px, %u subpixel differences, settings persisted\n",
            st.wall_pixels,st.replaced_pixels,st.protected_pixels,not_scaled);
    return 0;
}
