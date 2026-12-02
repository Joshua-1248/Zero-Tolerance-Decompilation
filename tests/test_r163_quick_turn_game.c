/* Private-ROM original-game integration: Quick Turn must update the original
 * facing angle exactly once and leave the Genesis A/B/C button state alone.
 * This file contains no game ROM or captured state. */
#include "native_game_r158.h"
#include "native_present_r158.h"
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint32_t rdbe32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static unsigned rw(const uint8_t *p,unsigned o){return ((unsigned)p[o]<<8)|p[o+1u];}
int main(int argc,char **argv){
    static uint8_t rom[4u<<20],state[200000];
    static ZTR158Game game;
    static ZTNativeMenuVDP vdp;
    FILE *f;size_t len,fl;int st;int seen=0,exact=1;
    unsigned baseline=0,expected=0,first_tick=0;
    static uint8_t raster_before[10240],raster_scratch[10240];
    static uint32_t frame_before[320*224],frame_exact[320*224],frame_smooth[320*224];
    int vectors_ok=1,raster_changed=0,raster_matches_pose=0,exact_view_changed=0,smooth_view_changed=0;
    unsigned changed_bytes=0;
    if(argc!=3){fprintf(stderr,"Usage: quick_turn_game ROM original_start.full\n");return 2;}
    f=fopen(argv[1],"rb");if(!f)return 2;len=fread(rom,1,sizeof rom,f);fclose(f);
    f=fopen(argv[2],"rb");if(!f)return 2;fl=fread(state,1,sizeof state,f);fclose(f);
    if(fl!=65536+72+65536+128+80+32)return 2;
    zt_native_menu_vdp_reset(&vdp);
    memcpy(vdp.vram,state+65536+72,65536);
    memcpy(vdp.cram,state+65536+72+65536,128);
    memcpy(vdp.vsram,state+65536+72+65536+128,80);
    memcpy(vdp.reg,state+65536+72+65536+128+80,32);
    if(zt_r158_game_init(&game,rom,(uint32_t)len,state,&vdp,rdbe32(state+65536+60)))return 2;
    st=zt_r158_game_start(&game);
    for(unsigned v=0;v<520 && st==ZT_R158_AT_VBLANK;v++){
        ZTR160Motion m={0};m.enabled=1;
        if(v==300){
            baseline=rw(game.ram,0x0E04u)&511u;
            expected=(baseline+256u)&511u;
            first_tick=(unsigned)game.ticks;
            memcpy(raster_before,game.vdp.vram+0x20u,sizeof raster_before);
            zt_r158_present(&game,NULL,frame_before,320u,320u,224u);
        }
        /* A one-VBlank tap, shorter than the original game-loop interval. */
        if(v==301)m.quick_turn=1;
        if(zt_r158_game_modern_set(&game,&m)!=0)return 3;
        st=zt_r158_game_vblank(&game,0,0);
        if(v>301 && game.ticks>first_tick && !seen &&
           (rw(game.ram,0x0E04u)&511u)==expected)seen=1;
        if(v>=350 && (rw(game.ram,0x0E04u)&511u)!=expected)exact=0;
        /* R164: direction basis must follow the angle with zero turn input
         * (original $DC84..$DC94: ROM $8124 + 4*angle). */
        if(v>301 && seen){
            unsigned a=rw(game.ram,0x0E04u)&511u;
            if(rw(game.ram,0x0E00u)!=rw(rom,0x8124u+4u*a)||rw(game.ram,0x0E02u)!=rw(rom,0x8126u+4u*a))vectors_ok=0;
        }
        if(v==420){
            ZTR158Pose pose,sp;
            unsigned diff_e=0,diff_s=0;
            for(unsigned i=0;i<sizeof raster_before;i++)if(game.vdp.vram[0x20u+i]!=raster_before[i])changed_bytes++;
            raster_changed=changed_bytes>2000u;
            zt_r158_pose_from_ram(game.head_ram,&pose);
            if(zt_r158_render_view_scratch(&game,&pose,raster_scratch)==0)
                raster_matches_pose=!memcmp(raster_scratch,game.vdp.vram+0x20u,sizeof raster_scratch);
            zt_r158_present(&game,NULL,frame_exact,320u,320u,224u);
            if(zt_r158_smooth_pose(&game,0.5,&sp)==0)zt_r158_present(&game,&sp,frame_smooth,320u,320u,224u);
            for(unsigned y=40u;y<120u;y++)for(unsigned x=32u;x<288u;x++){
                diff_e+=frame_exact[y*320u+x]!=frame_before[y*320u+x];
                diff_s+=frame_smooth[y*320u+x]!=frame_before[y*320u+x];
            }
            exact_view_changed=diff_e>4000u; smooth_view_changed=diff_s>4000u;
            printf("Quick Turn view: raster bytes changed %u, exact viewport px changed %u, smooth %u, raster==render(pose) %d\n",
                   changed_bytes,diff_e,diff_s,raster_matches_pose);
        }
    }
    if(!vectors_ok||!raster_changed||!raster_matches_pose||!exact_view_changed||!smooth_view_changed){
        fprintf(stderr,"Quick Turn VIEW FAIL: vectors_ok=%d raster_changed=%d raster_matches_pose=%d exact=%d smooth=%d\n",
                vectors_ok,raster_changed,raster_matches_pose,exact_view_changed,smooth_view_changed);
        zt_r158_game_stop(&game);return 1;
    }
    if(st!=ZT_R158_AT_VBLANK||game.cpu.fault||!seen||!exact){
        fprintf(stderr,"Quick Turn native FAIL: state=%d fault=%X before=%u expected=%u final=%u ticks=%llu seen=%d exact=%d\n",
                st,game.cpu.fault_pc,baseline,expected,rw(game.ram,0x0E04u)&511u,
                (unsigned long long)game.ticks,seen,exact);
        zt_r158_game_stop(&game);return 1;
    }
    printf("PASS native Quick Turn: facing %u -> %u once, direction vectors = ROM $8124 table, 3D view redrawn with no turn input (exact + smooth), %llu game passes\n",
           baseline,expected,(unsigned long long)game.ticks);
    zt_r158_game_stop(&game);return 0;
}
