#include "native_raster_stage_r157.h"
#include "native_projection_r157.h"
#include "native_raster_present.h"
#include "native_scene_dev.h"
#include "port.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const uint32_t palette[16]={
    0x101010u,0x211121u,0x322232u,0x433343u,
    0x544454u,0x655565u,0x766676u,0x877787u,
    0x988898u,0xa999a9u,0xbaabaau,0xcbbbcbu,
    0xdcccdcu,0xedddedu,0xfeeeffu,0xffffffu
};
int main(int argc,char **argv){
    uint8_t stage[ZT_R157_BYTES+8u];
    uint8_t ram[65536u]={0};
    uint8_t decoded[ZT_R157_BYTES];
    uint32_t *small=(uint32_t*)malloc(128u*80u*4u);
    uint32_t *big=(uint32_t*)malloc(256u*160u*4u);
    uint32_t *frame=(uint32_t*)malloc((320u*224u+8u)*4u);
    ZTNativePort *p=(ZTNativePort*)calloc(1u,sizeof(*p));
    unsigned total=0u;
    assert(argc==2&&small&&big&&frame&&p);
    memset(stage,0x66,sizeof(stage));
    /* Exact 4-way RAM layout: compare the reconstructed R59 reader on
     * every original column/row, including each interleave bank edge. */
    for(unsigned y=0;y<ZT_R157_HEIGHT;y++)for(unsigned x=0;x<ZT_R157_WIDTH;x++){
        uint8_t index=(uint8_t)((x*3u+y*5u)&15u),got=99u;
        assert(zt_r157_stage_set(stage,ZT_R157_BYTES,x,y,index)==0);
        assert(zt_r157_stage_get(stage,ZT_R157_BYTES,x,y,&got)==0);
        assert(got==index);
        assert(zt_r157_raster_offset(x,y)==80u*(x&~3u)+(x&3u)+4u*y);
        total++;
    }
    assert(zt_r157_raster_offset(128u,0u)==SIZE_MAX);
    assert(zt_r157_raster_offset(0u,80u)==SIZE_MAX);
    for(unsigned i=ZT_R157_BYTES;i<sizeof(stage);i++)assert(stage[i]==0x66);
    memcpy(ram+0x3926u,stage,ZT_R157_BYTES);
    assert(zt_r59_unpack_debug(ram,sizeof(ram),decoded,sizeof(decoded))==0);
    for(unsigned y=0;y<80u;y++)for(unsigned x=0;x<128u;x++)
        assert(decoded[y*128u+x]==(uint8_t)((x*3u+y*5u)&15u));
    assert(zt_r157_stage_present(stage,ZT_R157_BYTES,palette,
                                  small,128u*80u,128u,80u)==0);
    assert(zt_r157_stage_present(stage,ZT_R157_BYTES,palette,
                                  big,256u*160u,256u,160u)==0);
    for(unsigned y=0;y<80u;y++)for(unsigned x=0;x<128u;x++){
        unsigned v=(unsigned)((x*3u+y*5u)&15u);
        assert(small[y*128u+x]==palette[v]);
        for(unsigned dy=0;dy<2u;dy++)for(unsigned dx=0;dx<2u;dx++)
            assert(big[(y*2u+dy)*256u+(x*2u+dx)]==palette[v]);
    }
    /* Invalid data and undersized buffers never modify the output. */
    memset(frame,0x9a,(320u*224u+8u)*4u);
    assert(zt_r157_stage_present(stage,ZT_R157_BYTES,palette,
                                  frame,320u*224u-1u,320u,224u)!=0);
    for(unsigned i=0;i<320u*224u+8u;i++)assert(frame[i]==0x9a9a9a9au);
    assert(zt_r157_stage_set(stage,ZT_R157_BYTES,0u,0u,16u)!=0);
    assert(zt_r157_stage_set(stage,ZT_R157_BYTES,128u,0u,1u)!=0);
    stage[0u]=0xffu;
    assert(zt_r157_stage_present(stage,ZT_R157_BYTES,palette,
                                  frame,320u*224u,320u,224u)==-2);
    for(unsigned i=0;i<320u*224u+8u;i++)assert(frame[i]==0x9a9a9a9au);
    stage[0u]=0;
    /* Independent machine-coordinate checks for the signed ASR.L #6,
     * DIVS.W and +64 screen center from verified original $CA70..$CAC8. */
    {
        ZTR157EndpointProjection ep={12,34,56},invalid=ep;
        assert(zt_r157_project_transformed(65536u,0u,&ep)==0);
        assert(ep.depth_word==1024 && ep.screen_x==64 && ep.pixel_height==64u);
        assert(zt_r157_project_transformed(65536u,32768u,&ep)==0);
        assert(ep.screen_x==96 && ep.pixel_height==64u);
        assert(zt_r157_project_transformed(65536u,(uint32_t)-32768,&ep)==0);
        assert(ep.screen_x==32 && ep.pixel_height==64u);
        assert(zt_r157_project_transformed(131072u,65536u,&ep)==0);
        assert(ep.screen_x==96 && ep.pixel_height==32u);
        assert(zt_r157_project_transformed(262144u,0u,&ep)==0);
        assert(ep.screen_x==64 && ep.pixel_height==16u);
        assert(zt_r157_project_transformed(0u,0u,&ep)!=0);
        assert(zt_r157_project_transformed((uint32_t)-65536,0u,&ep)!=0);
        invalid=ep;
        assert(zt_r157_project_transformed(0u,0u,&ep)!=0);
        assert(memcmp(&invalid,&ep,sizeof(ep))==0);
        assert(zt_r157_project_world(1.0,1.0,1.0,0.0,2.0,1.0,&ep)==0);
        assert(ep.screen_x==64&&ep.pixel_height==64u);
        assert(zt_r157_project_world(1.0,1.0,1.0,0.0,2.0,1.5,&ep)==0);
        assert(ep.screen_x==96&&ep.pixel_height==64u);
    }
    assert(zt_port_load_rom(p,argv[1])==0);
    for(unsigned world=0;world<3u;world++)for(unsigned level=0;level<16u;level++){
        assert(zt_port_load_level(p,world,level)==0);
        memset(frame,0x99,(320u*224u+8u)*4u);
        assert(zt_native_scene_dev_render(p,frame,320u*224u,320u,224u)==0);
        for(unsigned i=320u*224u;i<320u*224u+8u;i++)
            assert(frame[i]==0x99999999u);
        /* 128x80 staged output is invariant under exact 2x enlargement. */
        assert(zt_native_scene_dev_render(p,small,128u*80u,128u,80u)==0);
        assert(zt_native_scene_dev_render(p,big,256u*160u,256u,160u)==0);
        for(unsigned y=0;y<80u;y++)for(unsigned x=0;x<128u;x++){
            uint32_t px=small[y*128u+x];
            for(unsigned dy=0;dy<2u;dy++)for(unsigned dx=0;dx<2u;dx++)
                assert(big[(y*2u+dy)*256u+x*2u+dx]==px);
        }
    }
    {ZTR156ScenePose pose;
     uint8_t copy[65536u];
     assert(zt_r156_pose_from_ram(p->native.ram,65536u,&pose)==0);
     memcpy(copy,p->native.ram,sizeof(copy));
     pose.x+=0.1;
     assert(zt_native_scene_dev_render_pose(p,frame,320u*224u,
                                             320u,224u,&pose)==0);
     assert(memcmp(copy,p->native.ram,sizeof(copy))==0);
    }
    printf("PASS R157 original 128x80 four-way stage: %u independent layout samples; "
           "48 ROM-level render and 2x scaling checks; RAM unchanged\n",total);
    zt_port_free(p);free(p);free(frame);free(big);free(small);
    return 0;
}
