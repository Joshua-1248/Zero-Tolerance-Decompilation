/* R166 ROM-independent regression: interpolation, present scheduling and
 * exact 2x TrueColor host upload. Never mutates gameplay/VDP state. */
#include "native_present_r158.h"
#include "native_host_timing_r156.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    ZTR158Pose a={0xfff0u,0x0010u,510u,0,0},b={0x0010u,0x0020u,2u,4,1},out;
    ZTR156HostClock clk;
    uint32_t src[6]={0xdead1234u,0xff00ff00u,0x77889900u,
                     0xff102030u,0xff050607u,0xffffffffu};
    uint8_t image[4*8*4];
    memset(image,0xa5,sizeof image);
    zt_r166_upscale_2x_xrgb32(src,3,image,8u*4,3u,2u);
    for(unsigned y=0;y<4;y++)for(unsigned x=0;x<6;x++){
        uint32_t pixel;
        memcpy(&pixel,image+(size_t)y*32u+(size_t)x*4u,4u);
        assert(pixel==(src[(y/2u)*3u+(x/2u)]&0xffffffu));
    }
    assert(image[24]==0xa5u && image[32+24]==0xa5u);
    assert(zt_r158_pose_lerp(&a,&b,0.5,&out)==0);
    assert(out.x==0u && out.y==0x18u && out.angle==0u && out.vertical==2);
    b.vertical=600;
    assert(zt_r158_pose_lerp(&a,&b,0.5,&out)==1);
    assert(out.x==b.x && out.angle==b.angle && out.vertical==b.vertical);
    zt_r156_clock_reset(&clk,1000000000u,NULL);
    assert(zt_r166_vblank_phase(&clk,1000000000u)==1.0); /* first VBlank due */
    assert(zt_r166_sleep_budget_ns(&clk,1000000000u,1000000u)==0u);
    assert(zt_r156_vblank_step(&clk,1000000000u)!=0);
    assert(zt_r156_present_due(&clk,1000000000u));
    assert(zt_r166_vblank_phase(&clk,1000000000u)==0.0);
    assert(zt_r166_vblank_phase(&clk,1000000000u+ZT_R156_VBLANK_NS/2u)>0.49);
    assert(zt_r166_sleep_budget_ns(&clk,1000000000u,1000000u)==1000000u);
    assert(zt_r166_sleep_budget_ns(&clk,clk.next_present_ns-12345u,1000000u)==12345u);
    assert(zt_r166_sleep_budget_ns(&clk,clk.next_present_ns,1000000u)==0u);
    puts("PASS R166: 2x XRGB copy, wrapped yaw/position, teleport snap, phase and deadline pacing");
    return 0;
}
