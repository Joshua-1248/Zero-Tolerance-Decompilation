/* Live original-game Modern analog integration from a private $0E10 capture.
 * Requires user retail ROM and private start.full. Never distributes either. */
#include "native_game_r158.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint32_t rdbe32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static int16_t rdw(const uint8_t *p){return (int16_t)(((unsigned)p[0]<<8)|p[1]);}
int main(int argc,char **argv){
    static uint8_t rom[4u<<20],st[200000];
    static ZTR158Game g;
    static ZTNativeMenuVDP vdp;
    FILE *f;size_t len,fl;int result;int seen_dual=0;
    if(argc!=3){fprintf(stderr,"Usage: game ROM private_start.full\n");return 2;}
    f=fopen(argv[1],"rb");if(!f)return 2;len=fread(rom,1,sizeof rom,f);fclose(f);
    f=fopen(argv[2],"rb");if(!f)return 2;fl=fread(st,1,sizeof st,f);fclose(f);
    if(fl!=65536+72+65536+128+80+32){fprintf(stderr,"Invalid private capture\n");return 2;}
    zt_native_menu_vdp_reset(&vdp);
    memcpy(vdp.vram,st+65536+72,65536);
    memcpy(vdp.cram,st+65536+72+65536,128);
    memcpy(vdp.vsram,st+65536+72+65536+128,80);
    memcpy(vdp.reg,st+65536+72+65536+128+80,32);
    if(zt_r158_game_init(&g,rom,(uint32_t)len,st,&vdp,rdbe32(st+65536+60)))return 2;
    result=zt_r158_game_start(&g);
    for(unsigned v=0;v<650 && result==ZT_R158_AT_VBLANK;v++){
        ZTR160Motion m={0};
        m.enabled=1;m.forward=20000;m.lateral=18000;m.turn=14000;
        if(v>250&&v<360)m.jump=1;
        if(v>430&&v<540)m.crouch=1;
        if(zt_r158_game_modern_set(&g,&m)!=0){fprintf(stderr,"input not parked\n");return 1;}
        result=zt_r158_game_vblank(&g,0,0);
        if(rdw(&g.ram[0x0E84])>5 && rdw(&g.ram[0x0E88])>5)
            seen_dual=1;
    }
    if(result!=ZT_R158_AT_VBLANK || !seen_dual || g.cpu.fault){
        fprintf(stderr,"R160 Modern full-engine FAIL state=%d fault=%06X info=%08X dual=%d ticks=%llu\n",
           result,g.cpu.fault_pc,g.cpu.fault_info,seen_dual,(unsigned long long)g.ticks);
        zt_r158_game_stop(&g);return 1;
    }
    printf("PASS R160 Modern original-game direct motion: %llu ticks, independent analog targets\n",
           (unsigned long long)g.ticks);
    zt_r158_game_stop(&g);
    return 0;
}
