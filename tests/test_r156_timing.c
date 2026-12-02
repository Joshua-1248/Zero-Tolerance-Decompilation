#include "native_host_timing_r156.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void){
    ZTR156VideoOptions video=zt_r156_video_defaults(), loaded;
    ZTR156HostClock clock;
    ZTR156ScenePose a={3.0,5.0,1.0,0.0,0.125},
                    b={3.25,4.75,0.875,0.125,0.25},output;
    unsigned count=0,player=0,presents=0;
    uint8_t ram[65536]={0};
    const char *cfg="build/test_r156_video_settings.cfg";
    assert(video.presentation_hz==60u && video.development_movement_hz==15u);
    assert(video.smooth_presentation==1);
    assert(zt_r156_presentation_valid(240u)==240u);
    assert(zt_r156_presentation_valid(123u)==60u);
    assert(zt_r156_presentation_neighbor(240u,1)==280u);
    assert(zt_r156_presentation_neighbor(24u,-1)==1000u);
    assert(zt_r156_presentation_neighbor(1000u,1)==24u);
    assert(zt_r156_movement_neighbor(15u,-1)==60u);
    assert(zt_r156_movement_neighbor(30u,1)==60u);
    assert(zt_r156_movement_valid(50u)==15u);
    video.presentation_hz=240u;
    video.development_movement_hz=20u;
    video.smooth_presentation=0;
    assert(zt_r156_video_save(cfg,&video)==0);
    assert(zt_r156_video_load(cfg,&loaded)==0);
    assert(memcmp(&video,&loaded,sizeof(video))==0);
    remove(cfg);
    assert(zt_r156_video_load(cfg,&loaded)==1);
    assert(loaded.presentation_hz==60u && loaded.development_movement_hz==15u);

    video=zt_r156_video_defaults();
    zt_r156_clock_reset(&clock,UINT64_C(123456789000),&video);
    for(unsigned i=0;i<120u;i++){
        uint64_t now=UINT64_C(123456789000)+i*ZT_R156_VBLANK_NS;
        int due=zt_r156_vblank_step(&clock,now);
        assert(due==1||due==2);
        count++;
        if(due==2)player++;
        assert(zt_r156_vblank_step(&clock,now)==0);
        (void)zt_r156_present_due(&clock,now);
    }
    assert(count==120u && player==30u);
    /* Drawing can occur at 240 Hz without accelerating movement or VBlank. */
    video.presentation_hz=240u;
    zt_r156_clock_reset(&clock,0u,&video);
    for(unsigned i=0;i<240u;i++){
        uint64_t now=(uint64_t)i*(UINT64_C(1000000000)/240u);
        while(zt_r156_vblank_step(&clock,now)!=0) {
            /* Independent VBlank / movement events cannot alter render count. */
        }
        if(zt_r156_present_due(&clock,now))presents++;
    }
    assert(presents==240u);
    assert(clock.vblank_count==60u);
    /* Late frames skip output slots; they do not fast-forward simulation. */
    zt_r156_clock_reset(&clock,0u,&video);
    assert(zt_r156_present_due(&clock,0u)==1);
    assert(zt_r156_present_due(&clock,UINT64_C(1000000000))==1);
    assert(zt_r156_present_due(&clock,UINT64_C(1000000000))==0);
    assert(zt_r156_vblank_step(&clock,UINT64_C(1000000000))==1);
    assert(clock.vblank_count==1u);
    assert(zt_r156_vblank_step(&clock,UINT64_C(1000000000))==0);

    assert(zt_r156_interpolate_pose(&a,&b,0.5,&output)==1);
    assert(output.x==3.125 && output.y==4.875);
    assert(output.dir_x==0.9375 && output.vertical==0.1875);
    assert(zt_r156_interpolate_pose(&a,&b,-1.0,&output)==1);
    assert(output.x==a.x);
    assert(zt_r156_interpolate_pose(&a,&b,2.0,&output)==1);
    assert(output.x==b.x);
    b.x=24.0;
    assert(zt_r156_interpolate_pose(&a,&b,0.5,&output)==0);
    assert(output.x==b.x); /* teleport snaps, never slides */
    b=a; b.dir_x=-1.0;
    assert(zt_r156_interpolate_pose(&a,&b,0.5,&output)==0);
    assert(output.dir_x==-1.0); /* cardinal snap */
    assert(zt_r156_interpolate_pose(NULL,&b,0.5,&output)==0);

    /* Original signed 8.8 direction, unsigned 8.8 map position and
     * signed vertical factor are read without modifying authoritative RAM. */
    ram[0x0dec]=3u;ram[0x0ded]=128u;
    ram[0x0dee]=5u;ram[0x0def]=64u;
    ram[0x0e00]=0xffu;ram[0x0e01]=0x80u;
    ram[0x0e02]=0;ram[0x0e03]=0x80u;
    ram[0x0e1a]=0xffu;ram[0x0e1b]=0xc0u;
    assert(zt_r156_pose_from_ram(ram,sizeof(ram),&output)==0);
    assert(output.x==3.5 && output.y==5.25);
    assert(output.dir_x==-0.5 && output.dir_y==0.5);
    assert(output.vertical==-1.0);
    assert(zt_r156_pose_from_ram(ram,0x0e1bu,&output)==-1);
    /* Interpolation fraction clamped and smooth-off is current-pose only. */
    video.smooth_presentation=1;
    zt_r156_clock_reset(&clock,0u,&video);
    clock.last_movement_ns=0u;
    assert(zt_r156_camera_alpha(&clock,0u)==0.0);
    assert(zt_r156_camera_alpha(&clock,ZT_R156_VBLANK_NS*2u)>0.49);
    assert(zt_r156_camera_alpha(&clock,ZT_R156_VBLANK_NS*10u)==1.0);
    video.smooth_presentation=0;
    zt_r156_clock_reset(&clock,0u,&video);
    assert(zt_r156_camera_alpha(&clock,0u)==1.0);
    puts("PASS R156 separated VBlank, development movement and host presentation; AVP pose guards, video persistence, settings and input-independent clocks");
    return 0;
}
