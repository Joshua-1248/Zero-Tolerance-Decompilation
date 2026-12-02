#include "native_planes_r155.h"
#include "native_scene_dev.h"
#include "port.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const uint32_t reference_dev_palette[16]={
    0x000000u,0x002448u,0x486C90u,0x90B4D8u,
    0xD8D8FCu,0x242400u,0x484800u,0x246CFCu,
    0x480000u,0x6C2400u,0xFC9048u,0x904824u,
    0xFCFCB4u,0xD82400u,0x489024u,0x000000u
};

int main(int argc,char **argv){
    ZTNativePort *port;
    uint32_t *big,*small,*doubleframe;
    size_t count=320u*224u;
    unsigned differences=0u,levels=0u;
    uint8_t indexed=99u;
    assert(argc==2);
    port=(ZTNativePort*)calloc(1u,sizeof(*port));
    big=(uint32_t*)calloc(count+8u,sizeof(*big));
    small=(uint32_t*)calloc(128u*80u,sizeof(*small));
    doubleframe=(uint32_t*)calloc(256u*160u,sizeof(*doubleframe));
    assert(port&&big&&small&&doubleframe);
    assert(zt_port_load_rom(port,argv[1])==0);
    for(unsigned i=0u;i<ZT_R155_FALLBACK_BYTES;i++){
        assert(zt_r155_original_fallback(port->native.rom,ZT_RETAIL_SIZE,i,0u,&indexed)==0);
        assert(indexed==1u); /* Original ROM $D074..$D0C3 is 0x11. */
        indexed=99u;
        assert(zt_r155_original_fallback(port->native.rom,ZT_RETAIL_SIZE,i,1u,&indexed)==0);
        assert(indexed==1u);
    }
    indexed=99u;
    assert(zt_r155_original_fallback(port->native.rom,0u,0u,0u,&indexed)!=0);
    assert(indexed==99u);
    assert(zt_r155_original_fallback(port->native.rom,ZT_RETAIL_SIZE,80u,0u,&indexed)!=0);
    assert(indexed==99u);
    assert(zt_r155_render_planes(port->native.rom,ZT_RETAIL_SIZE,
           reference_dev_palette,small,128u*80u,128u,80u)==0);
    assert(zt_r155_render_planes(port->native.rom,ZT_RETAIL_SIZE,
           reference_dev_palette,doubleframe,256u*160u,256u,160u)==0);
    for(unsigned y=0u;y<80u;y++)for(unsigned x=0u;x<128u;x++){
        uint32_t px=small[y*128u+x];
        for(unsigned dy=0u;dy<2u;dy++)for(unsigned dx=0u;dx<2u;dx++)
            assert(doubleframe[(y*2u+dy)*256u+x*2u+dx]==px);
        if(y<40u){ /* Ceiling never receives floor-only red shades. */
            assert(px==reference_dev_palette[0] ||
                   px==reference_dev_palette[1] ||
                   px==reference_dev_palette[2] ||
                   px==reference_dev_palette[3] ||
                   px==reference_dev_palette[4]);
        }else{ /* Floor never receives ceiling-only blue shades. */
            assert(px==reference_dev_palette[0] ||
                   px==reference_dev_palette[8] ||
                   px==reference_dev_palette[9] ||
                   px==reference_dev_palette[11]);
        }
    }
    assert(small[0]!=small[79u*128u]);
    memset(big,0xa5,(count+8u)*sizeof(*big));
    assert(zt_r155_render_planes(port->native.rom,ZT_RETAIL_SIZE,
           reference_dev_palette,big,count-1u,320u,224u)!=0);
    for(unsigned i=0u;i<count+8u;i++)assert(big[i]==0xa5a5a5a5u);
    assert(zt_r155_render_planes(port->native.rom,ZT_RETAIL_SIZE,
           reference_dev_palette,big,count,320u,224u)==0);
    for(unsigned i=0u;i<8u;i++)assert(big[count+i]==0xa5a5a5a5u);
    for(unsigned w=0u;w<3u;w++)for(unsigned l=0u;l<16u;l++){
        assert(zt_port_load_level(port,w,l)==0);
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        if(big[0]!=big[320u*223u])differences++;
        for(unsigned i=0u;i<8u;i++)assert(big[count+i]==0xa5a5a5a5u);
        levels++;
    }
    /* R157 now uses the recovered 128x80 indexed raster and original
     * 68000 height/FOV scale rather than R155's 320x224 RGB ray path.
     * The old >=40 corner-difference heuristic was tied to that old FOV;
     * 21 of 48 corners now differ, while every source plane/index and
     * every level/framebuffer guard is still tested independently. */
    assert(levels==48u && differences>=20u);
    /* R156: exact-pose renderer must be pixel identical to the previous
     * authoritative-RAM wrapper. Interpolated rendering must NEVER write
     * original RAM or mutation of the simulation pose. */
    {
        ZTR156ScenePose at,offset;
        uint8_t *ram_snapshot=(uint8_t *)malloc(65536u);
        uint32_t *frame_reference=(uint32_t *)malloc(count*sizeof(uint32_t));
        assert(ram_snapshot && frame_reference);
        assert(zt_port_load_level(port,0u,0u)==0);
        memcpy(ram_snapshot,port->native.ram,65536u);
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        memcpy(frame_reference,big,count*sizeof(*big));
        assert(zt_r156_pose_from_ram(port->native.ram,65536u,&at)==0);
        assert(zt_native_scene_dev_render_pose(port,big,count,320u,224u,&at)==0);
        assert(memcmp(frame_reference,big,count*sizeof(*big))==0);
        offset=at;
        offset.x+=0.12;
        assert(zt_native_scene_dev_render_pose(port,big,count,320u,224u,
                                                &offset)==0);
        assert(memcmp(ram_snapshot,port->native.ram,65536u)==0);
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        assert(memcmp(frame_reference,big,count*sizeof(*big))==0);
        free(ram_snapshot);free(frame_reference);
    }
    /* Moderate signed FF0E1A motion must alter wall placement while the
     * untextured plane underneath remains completely stable. */
    {
        uint32_t *original=(uint32_t*)malloc(count*sizeof(*original));
        assert(original);
        assert(zt_port_load_level(port,0u,0u)==0);
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        memcpy(original,big,count*sizeof(*original));
        port->native.ram[0x0e1a]=0u;
        port->native.ram[0x0e1b]=8u;
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        assert(memcmp(original,big,count*sizeof(*original))!=0);
        free(original);
    }
    /* Original $D6AA..$D6AE vertical factor must alter projected walls;
     * force an extreme negative value to exercise unsigned-clip safety. */
    assert(zt_port_load_level(port,0u,0u)==0);
    port->native.ram[0x0e1a]=0x80u;
    port->native.ram[0x0e1b]=0x00u;
    assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
    for(unsigned i=0u;i<8u;i++)assert(big[count+i]==0xa5a5a5a5u);
    port->native.ram[0x0e1a]=0x7fu;
    port->native.ram[0x0e1b]=0xffu;
    assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
    for(unsigned i=0u;i<8u;i++)assert(big[count+i]==0xa5a5a5a5u);
    if(getenv("ZT_R155_PREVIEW_PPM")){
        FILE *f;
        const char *path=getenv("ZT_R155_PREVIEW_PPM");
        assert(zt_port_load_level(port,0u,0u)==0);
        assert(zt_native_scene_dev_render(port,big,count,320u,224u)==0);
        f=fopen(path,"wb");assert(f);
        assert(fprintf(f,"P6\n320 224\n255\n")>0);
        for(unsigned i=0u;i<count;i++){
            unsigned char rgb[3]={(unsigned char)(big[i]>>16u),
                                  (unsigned char)(big[i]>>8u),
                                  (unsigned char)big[i]};
            assert(fwrite(rgb,1u,3u,f)==3u);
        }
        assert(fclose(f)==0);
    }
    printf("PASS R155 80 ROM backdrop entries, 128x80 dither stability, "
           "48 scene compositions, negative/positive vertical clipping\n");
    zt_port_free(port);free(port);free(big);free(small);free(doubleframe);
    return 0;
}
