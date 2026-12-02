#include "port.h"
#include "native_scene_dev.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned unique_pixels(const uint32_t *pixels,size_t n){
    unsigned distinct=0;
    for(size_t i=0;i<n;i++){
        int new_color=1;
        for(size_t j=0;j<i;j++)if(pixels[j]==pixels[i]){new_color=0;break;}
        if(new_color){distinct++;if(distinct>=3u)break;}
    }
    return distinct;
}
int main(int argc,char **argv) {
    ZTNativePort *p;
    uint32_t *fb;
    unsigned checks=0u, geometry_cases=0u;
    assert(argc==2);
    p=(ZTNativePort*)calloc(1u,sizeof(*p));
    fb=(uint32_t*)malloc((320u*224u+4u)*sizeof(*fb));
    assert(p&&fb);
    assert(zt_port_load_rom(p,argv[1])==0);
    memset(fb,0xaa,(320u*224u+4u)*sizeof(*fb));
    assert(zt_native_scene_dev_render(p,fb,320u*224u,320u,224u)==-1);
    for(unsigned world=0;world<3u;world++)for(unsigned level=0;level<16u;level++){
        int rc;
        uint8_t previous=0u;
        assert(zt_port_load_level(p,world,level)==0);
        memset(fb,0xaa,(320u*224u+4u)*sizeof(*fb));
        rc=zt_native_scene_dev_render(p,fb,320u*224u,320u,224u);
        assert(rc==0);
        if(unique_pixels(fb,320u*224u)>=3u)geometry_cases++;
        for(unsigned k=0;k<4u;k++)assert(fb[320u*224u+k]==0xaaaaaaaau);
        for(unsigned t=0u;t<12u;t++){
            uint8_t current=(uint8_t)(t<6u?1u:8u);
            assert(zt_port_step_player_slice(p,current,previous)>=0);
            previous=current;
            assert(zt_native_scene_dev_render(p,fb,320u*224u,320u,224u)==0);
        }
        checks++;
    }
    assert(geometry_cases>=20u); /* Most original maps include visible walls. */
    /* An independently sized INTERNAL viewport works without resampling. */
    {
       const size_t sz=640u*360u;
       uint32_t *larger=(uint32_t*)calloc(sz+1u,sizeof(*larger));
       assert(larger);
       larger[sz]=0x12345678u;
       assert(zt_native_scene_dev_render(p,larger,sz,640u,360u)==0);
       assert(larger[sz]==0x12345678u);
       free(larger);
    }
    assert(zt_native_scene_dev_render(p,fb,320u*224u-1u,320u,224u)==-1);
    assert(zt_native_scene_dev_render(p,fb,320u*224u,0u,224u)==-1);
    assert(zt_native_scene_dev_render(p,fb,320u*224u,320u,0u)==-1);
    printf("PASS native provisional collision-grid world projection across %u retail level layouts, 576 motion slices, buffer guards; %u maps have visible collisions\n",checks,geometry_cases);
    zt_port_free(p);free(p);free(fb);
    return 0;
}
