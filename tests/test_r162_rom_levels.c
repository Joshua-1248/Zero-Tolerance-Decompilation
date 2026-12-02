/* All 48 original ZMAP layouts, with a controlled camera and independent
 * high-resolution per-column ray traversal. ROM is supplied privately. */
#include "port.h"
#include "native_highres_world_r162.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t pixels[512u*320u+16u];
int main(int argc,char **argv){
    ZTNativePort *p=(ZTNativePort*)calloc(1,sizeof(*p));
    unsigned renders=0,hits=0,nonzero=0;
    uint8_t cram[128]={0};
    assert(argc==2&&p);
    assert(zt_port_load_rom(p,argv[1])==0);
    for(unsigned world=0;world<3;world++)for(unsigned level=0;level<16;level++){
        unsigned grid_off=0,px=0,py=0;
        ZTR162WorldScene scene;ZTR162WorldStats stats;
        assert(zt_port_load_level(p,world,level)==0);
        grid_off=p->grid.grid_address&0xffffu;
        assert(grid_off<=65536u-1024u);
        /* Find an actual empty walkable tile, not an invented blank map. */
        for(unsigned y=2;y<30&&!px;y++)for(unsigned x=2;x<30;x++){
            uint8_t tile=p->native.ram[grid_off+y*32u+x];
            uint8_t property=p->native.ram[0x7bc6u+tile];
            unsigned shape=property?p->native.rom[0xe23eu+property]:0u;
            if(shape==0){px=x*256u+128u;py=y*256u+128u;break;}
        }
        assert(px&&py);
        scene=(ZTR162WorldScene){p->native.ram,65536u,p->native.rom,
            p->native.rom_len,cram,sizeof cram,(uint16_t)px,(uint16_t)py,
            0,-256,0};
        for(unsigned i=512u*320u;i<512u*320u+16u;i++)pixels[i]=0xdeadbeefu;
        assert(zt_r162_world_render(&scene,pixels,512u*320u,512u,512u,320u,&stats)==0);
        assert(stats.rays==512u&&stats.wall_hits<=512u);
        for(unsigned i=512u*320u;i<512u*320u+16u;i++)assert(pixels[i]==0xdeadbeefu);
        hits+=stats.wall_hits;nonzero+=(stats.drawn_pixels>0);
        renders++;
    }
    assert(renders==48u&&nonzero>0);
    printf("PASS R162 ROM-backed high-resolution world traversal, %u maps, "
           "%u wall hits across 24,576 independent rays (%u maps with wall art)\n",
           renders,hits,nonzero);
    zt_port_free(p);free(p);return 0;
}
