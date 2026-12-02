/* ROM-backed native game pacing comparison. Private input capture is never
 * included in release archives. The default mode must preserve R160 timing. */
#include "native_game_r158.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t be32(const uint8_t *p){return (uint32_t)p[0]<<24|(uint32_t)p[1]<<16|(uint32_t)p[2]<<8|p[3];}
typedef struct {uint64_t ticks;uint64_t vblanks;uint32_t budget;unsigned late_passes;} Result;
static int run(const uint8_t *rom, size_t len,const uint8_t *data,int enhanced,Result *res){
    static ZTR158Game g;
    static ZTNativeMenuVDP v;
    int state;
    memset(&v,0,sizeof(v));
    zt_native_menu_vdp_reset(&v);
    memcpy(v.vram,data+65536+72,65536);
    memcpy(v.cram,data+65536+72+65536,128);
    memcpy(v.vsram,data+65536+72+65536+128,80);
    memcpy(v.reg,data+65536+72+65536+128+80,32);
    if(zt_r158_game_init(&g,rom,(uint32_t)len,data,&v,be32(data+65536+60)))return -1;
    /* Set mode before starting, same as F12's saved settings application. */
    zt_r161_frame_set(&g.stability,enhanced);
    state=zt_r158_game_start(&g);
    for(unsigned i=0;i<1200&&state==ZT_R158_AT_VBLANK;i++){
        if(!enhanced && zt_r161_frame_budget(&g.stability)!=ZT_R158_NTSC_FRAME_CYCLES){
            zt_r158_game_stop(&g);return -1;
        }
        state=zt_r158_game_vblank(&g,0,0);
        if(i==600)res->late_passes=(unsigned)g.ticks;
    }
    res->vblanks=g.vblanks;res->ticks=g.ticks;
    res->budget=zt_r161_frame_budget(&g.stability);
    if(state!=ZT_R158_AT_VBLANK || g.cpu.fault){
        fprintf(stderr,"native game fault state=%d original_pc=%06X info=%08X\n",state,g.cpu.fault_pc,g.cpu.fault_info);
        zt_r158_game_stop(&g);return -1;
    }
    zt_r158_game_stop(&g);
    return 0;
}
int main(int argc,char **argv){
    static uint8_t rom[4u<<20],state[200000];
    size_t n,l;FILE *f;Result a={0},b={0};
    if(argc!=3){fprintf(stderr,"Usage: test_r161_game_stability RETAIL_ROM PRIVATE_DOCKING_START.full\n");return 2;}
    f=fopen(argv[1],"rb");if(!f)return 2;n=fread(rom,1,sizeof(rom),f);fclose(f);
    f=fopen(argv[2],"rb");if(!f)return 2;l=fread(state,1,sizeof(state),f);fclose(f);
    if(n!=2097152u||l!=65536+72+65536+128+80+32){fprintf(stderr,"Bad reference files\n");return 2;}
    if(run(rom,n,state,0,&a)||run(rom,n,state,1,&b))return 1;
    printf("R161 1200 VBlank original=%llu ticks, enhanced=%llu ticks; enhanced budget=%u cycles/VBlank; last 599 VB original=%llu enhanced=%llu\n",
        (unsigned long long)a.ticks,(unsigned long long)b.ticks,b.budget,
        (unsigned long long)(a.ticks-a.late_passes),(unsigned long long)(b.ticks-b.late_passes));
    if(a.vblanks!=b.vblanks||a.vblanks!=1201||b.budget<=ZT_R158_NTSC_FRAME_CYCLES||
       b.ticks<=a.ticks || b.ticks>330){
        fprintf(stderr,"R161 pacing observation out of expected bounds\n");return 1;
    }
    puts("PASS R161 native original game pacing comparison");
    return 0;
}
