#include "native_highres_world_r162.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t rom[2097152],ram[65536],cram[128];
static uint32_t low[128u*80u],hi[512u*320u],hi_ex[512u*320u];
static ZTR162WallColumn ray_columns[512u];
static void init_scene(ZTR162WorldScene *s){
    memset(rom,0,sizeof rom);memset(ram,0,sizeof ram);
    memset(cram,0,sizeof cram);
    /* Exact retail-style RAM ZMAP pointers and packed-column texture format. */
    ram[0x1024]=0;ram[0x1025]=0xff;ram[0x1026]=0x7c;ram[0x1027]=0xd6;
    ram[0x7bc6+1]=1;rom[0xe23eu+1u]=1; /* solid shape */
    for(unsigned i=0;i<8;i++)ram[0x63c6+i*2+1]=1; /* metatexture 0 */
    for(unsigned i=0;i<4;i++)ram[0x73c6+8+i*2+1]=0; /* tile 1 faces */
    for(unsigned x=8;x<24;x++)ram[0x7cd6+12*32+x]=1;
    for(unsigned y=5;y<27;y++){
        ram[0x7cd6+y*32+8]=1;
        ram[0x7cd6+y*32+23]=1;
    }
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++){
        unsigned c=(x+y)%14+1;
        rom[0x12ef26+512u+x*32u+y]=(uint8_t)((c<<4u)|((c%14u)+1u));
    }
    for(unsigned i=0;i<16;i++){
        unsigned c= (i&7u)<<1u;
        cram[i*2]=(uint8_t)(c>>8);cram[i*2+1]=(uint8_t)c;
    }
    *s=(ZTR162WorldScene){ram,sizeof ram,rom,sizeof rom,cram,sizeof cram,
                          15u*256u+128u,17u*256u+128u,0,-256,0};
}
int main(void){
    ZTR162WorldScene s;ZTR162WorldStats a,b;
    unsigned mismatched=0u,wall=0u;
    init_scene(&s);
    assert(zt_r162_world_render(&s,low,128u*80u,128u,128u,80u,&a)==0);
    assert(zt_r162_world_render(&s,hi,512u*320u,512u,512u,320u,&b)==0);
    /* R163 extended hit/depth metadata must preserve EXACT R162 pixels. */
    assert(zt_r162_world_render_columns(&s,hi_ex,512u*320u,512u,512u,320u,
                                        ray_columns,512u,NULL)==0);
    assert(memcmp(hi,hi_ex,sizeof hi)==0);
    {
        unsigned hits=0;
        for(unsigned x=0;x<512u;x++)if(ray_columns[x].hit){
            hits++;
            assert(ray_columns[x].distance>0.0);
            assert(ray_columns[x].first<=ray_columns[x].last);
            assert(ray_columns[x].last<=320u);
        }
        assert(hits==b.wall_hits);
        memcpy(hi_ex,hi,sizeof hi);
        assert(zt_r162_world_render_columns(&s,hi_ex,512u*320u,512u,512u,320u,
                                             ray_columns,511u,NULL)==-1);
        assert(memcmp(hi,hi_ex,sizeof hi)==0);
    }
    assert(a.rays==128u&&b.rays==512u);
    assert(a.wall_hits>0&&b.wall_hits>0&&b.drawn_pixels>a.drawn_pixels);
    for(unsigned y=0;y<320;y++)for(unsigned x=0;x<512;x++){
        if(hi[y*512u+x] != low[(y/4u)*128u+(x/4u)])mismatched++;
        if((hi[y*512u+x]>>24u)==0xffu)wall++;
    }
    /* Independent subpixel geometry+texture samples must NOT be equivalent
     * to nearest-neighbor scaling of the original-sized ray pass. */
    assert(mismatched>200u&&wall>500u);
    {
        uint32_t saved=hi[0];
        assert(zt_r162_world_render(&s,hi,512u*320u,512u,4097u,320u,NULL)==-1);
        assert(hi[0]==saved);
        assert(zt_r162_world_render(&s,hi,512u*320u,512u,512u,320u,NULL)==0);
        s.ram_len=0;
        assert(zt_r162_world_render(&s,hi,512u*320u,512u,512u,320u,NULL)==-1);
    }
    printf("PASS R162 independent rays %u -> %u, %u non-upscaled pixel differences, %u wall pixels\n",
           a.rays,b.rays,mismatched,wall);
    return 0;
}
