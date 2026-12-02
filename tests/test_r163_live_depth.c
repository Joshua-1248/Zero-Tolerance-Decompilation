/* R163 private scene-level test: R162 wall casts -> per-pixel depths ->
 * test sprite occlusion. Requires the user's own retail ROM and a work-RAM
 * capture; neither is shipped. Test sprites are synthetic colored rectangles,
 * NOT original actor artwork. This does not establish actor visual parity. */
#include "native_highres_world_r162.h"
#include "native_highres_layers_r163.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef ZT_R163_TEST_W
#define ZT_R163_TEST_W 512u
#endif
#ifndef ZT_R163_TEST_H
#define ZT_R163_TEST_H 320u
#endif
#define W ZT_R163_TEST_W
#define H ZT_R163_TEST_H
#define SW 80u
#define SH 80u
static uint8_t rom[2097152],ram[65536],orig_ram[65536],cram[128];
static uint32_t rgba[W*H], sprite[SW*SH];
static double depth[W*H];
static ZTR162WallColumn col[W];
static uint16_t rw(unsigned off) {return (uint16_t)((ram[off]<<8u)|ram[off+1u]);}
static size_t load(const char *p,uint8_t *dst,size_t size){
    FILE *f=fopen(p,"rb");size_t n;
    if(!f)return 0;
    n=fread(dst,1,size,f);
    if(fgetc(f)!=EOF)n=0;
    fclose(f);
    return n;
}
int main(int argc,char **argv){
    ZTR162WorldScene s;
    ZTR162WorldStats st;
    ZTR163SpriteStats a,b;
    unsigned nonopaque=0u, opaque=0u, metadata=0u;
    if(argc!=3){fprintf(stderr,"Usage: %s USER_ROM PRIVATE_RAM_CAPTURE\n",argv[0]);return 2;}
    if(load(argv[1],rom,sizeof rom)!=sizeof rom ||
       load(argv[2],ram,sizeof ram)!=sizeof ram){fprintf(stderr,"Invalid input files\n");return 2;}
    memcpy(orig_ram,ram,sizeof ram);
    /* Test data CRAM. Pixel depths do not depend on palette color values. */
    for(unsigned i=0;i<64;i++){
        uint16_t w=(uint16_t)((((i>>0u)&7u)<<1u)|(((i>>1u)&7u)<<5u)|(((i>>2u)&7u)<<9u));
        cram[i*2u]=(uint8_t)(w>>8u);cram[i*2u+1u]=(uint8_t)w;
    }
    s=(ZTR162WorldScene){ram,sizeof ram,rom,sizeof rom,cram,sizeof cram,
        rw(0x0decu),rw(0x0deeu),(int16_t)rw(0x0e00u),
        (int16_t)rw(0x0e02u),(int16_t)rw(0x0e1au)};
    assert(zt_r162_world_render_columns(&s,rgba,W*H,W,W,H,col,W,&st)==0);
    assert(st.rays==W);
    for(unsigned x=0;x<W;x++)metadata+=col[x].hit!=0u;
    assert(metadata==st.wall_hits);
    assert(zt_r163_depth_from_walls(rgba,W*H,W,W,H,col,W,depth,W*H,W)==0);
    for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++){
        size_t p=(size_t)y*W+x;
        if(rgba[p]>>24u){
            assert(col[x].hit && col[x].first<=y && y<col[x].last);
            assert(depth[p]==col[x].distance);
            opaque++;
        } else {assert(isinf(depth[p]));nonopaque++;}
    }
    for(unsigned i=0;i<SW*SH;i++)sprite[i]=0xffee00ccu;
    /* Distant actor pixels should lose to solid walls; transparent wall
       pixels stay open. A much nearer actor must win the depth test. */
    assert(zt_r163_sprite_composite(rgba,W*H,W,W,H,depth,W*H,W,
        sprite,SW*SH,SW,SW,SH,(int)W/2-(int)SW/2,(int)H/2-(int)SH/2,
        1000.0,&a)==0);
    assert(a.drawn+a.hidden_by_depth==SW*SH);
    assert(zt_r163_sprite_composite(rgba,W*H,W,W,H,depth,W*H,W,
        sprite,SW*SH,SW,SW,SH,(int)W/2-(int)SW/2,(int)H/2-(int)SH/2,
        0.00001,&b)==0);
    assert(b.drawn==SW*SH && b.hidden_by_depth==0);
    assert(memcmp(ram,orig_ram,sizeof ram)==0);
    printf("PASS R163 live map depth: %u hits, %u opaque, %u transparent, synthetic far actor hidden=%u, near drawn=%u\n",
           metadata,opaque,nonopaque,a.hidden_by_depth,b.drawn);
    return 0;
}
