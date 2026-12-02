#include "native_game_r158.h"
#include "native_present_r158.h"
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_0023C2(ZTCpu *c);
static uint8_t rom[2097152];
static uint32_t frame[320*224];
static uint16_t owner[320*224];
static void word(uint8_t *r,unsigned p,unsigned v){r[p]=(uint8_t)(v>>8);r[p+1]=(uint8_t)v;}
static void lng(uint8_t *r,unsigned p,unsigned v){word(r,p,v>>16);word(r,p+2,v);}
static unsigned readword(uint8_t *r,unsigned p){return 256u*r[p]+r[p+1];}
static unsigned enemy,other,dispatch;
static void actor_fixture(ZTCpu *c){
    dispatch++;c->a[0]=0xff7000u;if(!zt_r208_skip_actor(c))enemy++;
    c->a[0]=0xff7100u;if(!zt_r208_skip_actor(c))other++;
    c->a[7]+=4;
}
static ZTR158Game *game(void){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);g->cpu.ram=g->ram;g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    g->cpu.user=g;g->cpu.a[6]=0xff8000u;g->cpu.a[7]=0xfff000u;g->cpu.step_limit=1000000u;g->cpu.irq_at=INT64_MAX;g->head_valid=2;return g;
}
static void test_clocks(void){
    ZTR158Game *g=game(),*original=game();unsigned p=0xbcd6u;
    word(g->ram,p,20);g->ram[p+2]=1;g->ram[p+3]=2;word(g->ram,p+4,6);
    word(g->ram,p+6,2);word(g->ram,p+8,0x4567);word(g->ram,p+10,0xffff);word(g->ram,p+12,6);
    memcpy(original->ram,g->ram,65536u);
    for(unsigned i=0;i<5;i++){
        PUSH32(&original->cpu,0x1648u);f_0023C2(&original->cpu);assert(!original->cpu.fault);
        assert(!zt_r208_texture_step(g->ram));
        assert(!memcmp(g->ram+p,original->ram+p,22));
        assert(!memcmp(g->ram+0x63c6u,original->ram+0x63c6u,16));
    }
    assert(readword(g->ram,0x63c8u)==0x4567);
    word(g->ram,p+4,0x7fff);g->ram[p+2]=1;assert(zt_r208_texture_step(g->ram)==-1&&g->ram[p+2]==1);
    word(g->ram,p+4,6);g->smooth_enabled=1;g->cadence_armed=1;g->texture_next=4;g->ai_next=0;
    lng(rom,0xab0cu,0x18000);lng(g->ram,0x7012u,0x18000);word(g->ram,0x7036u,100);
    lng(g->ram,0x7112u,0x18002);word(g->ram,0x7136u,100);
    for(unsigned i=0;i<60;i++){
        unsigned prev=enemy;
        g->vblanks=i;g->head_seen_vblank=i;zt_r208_cadence_service(g);zt_r208_actor_call(&g->cpu,actor_fixture,0x16b6u);
        assert(enemy-prev==(i==0||i==7||i==14||i==20||i==27||i==34||i==40||i==47||i==54));
    }
    assert(enemy==9&&other==60&&dispatch==60&&g->ai_ticks==9&&g->texture_ticks==14);
    g->vblanks=60;g->head_seen_vblank=60;zt_r208_cadence_service(g);assert(g->texture_ticks==15);
    g->smooth_enabled=0;zt_r208_actor_call(&g->cpu,actor_fixture,0x16b6u);assert(enemy==10&&other==61);
    free(g);free(original);puts("PASS R208 texture list parity against original $23C2; fixed clock and selective actor gate");
}
static void test_view(void){
    ZTR158Game *g=game();ZTNativeMenuVDP *v=&g->vdp;
    zt_native_menu_vdp_reset(v);v->reg[1]=0x40;v->reg[2]=0x30;v->reg[4]=7;v->reg[5]=0x54;v->reg[12]=1;v->reg[13]=0x2f;v->reg[16]=1;
    memset(v->vram+32,0x11,10240);word(v->cram,2,0xe);
    for(unsigned x=0;x<32;x++)for(unsigned y=0;y<10;y++)word(v->vram,0xe000u+2u*((5u+y)*64u+4u+x),1u+x*10u+y);
    assert(!zt_r205_vdp_frame_owner(v,frame,owner,320,320,224));
    unsigned vx,vy,x,y,w,h;assert(!zt_r208_find_view(owner,&vx,&vy));printf("viewport=%u,%u\n",vx,vy);assert(vx==32&&vy==40);
    assert(!zt_r208_window_rect(913,639,vx,vy,&x,&y,&w,&h));assert(x==92&&y==115&&w==730&&h==228);
    g->capture_render=1;g->vblanks=10;word(g->ram,0x0dec,20);zt_r208_render_begin(&g->cpu);memset(g->ram+0x3926,0x11,10240);zt_r208_render_end(&g->cpu);
    assert(zt_r208_view_matches(g));assert(zt_r208_displayed_snapshot(g)->pose[0]==20);
    g->vblanks=14;word(g->ram,0x0dec,60);zt_r208_render_begin(&g->cpu);memset(g->ram+0x3926,0x22,10240);zt_r208_render_end(&g->cpu);
    assert(zt_r208_displayed_snapshot(g)->pose[0]==20);memset(v->vram+32,0x22,10240);assert(zt_r208_displayed_snapshot(g)->pose[0]==60);
    g->vblanks=16;ZTR158Pose pose;assert(!zt_r158_smooth_pose(g,0,&pose)&&pose.x==40);
    v->dma_fill_active=1;assert(!zt_r208_view_matches(g));v->dma_fill_active=0;
    free(g);puts("PASS R208 actual VDP tile viewport and matching render snapshots/interpolation");
}
static void test_map(void){
    ZTR208MapCache cache={0};unsigned at=136u*320u+104u;unsigned updates=0;
    for(unsigned i=0;i<60;i++){
        frame[at]=i+1;frame[at-1]=i+1;zt_r208_automap_present(&cache,frame,320,i,1,1);
        assert(frame[at]==(i/2u)*2u+1u&&frame[at-1]==i+1);if(frame[at]==i+1)updates++;
    }
    assert(updates==30);frame[at]=123;zt_r208_automap_present(&cache,frame,320,61,1,0);assert(frame[at]==123&&!cache.valid);
    puts("PASS R208 independent automap display: 30 updates per 60 VBlanks, bypassed when disabled");
}
int main(void){test_clocks();test_view();test_map();return 0;}
