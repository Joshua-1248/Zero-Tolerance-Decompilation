#include "native_game_r158.h"
#include "native_present_r158.h"
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00E816(ZTCpu *c);
static uint8_t rom[2097152];
static uint16_t owner[320*224];
static void word(uint8_t *r,unsigned p,unsigned v){r[p]=(uint8_t)(v>>8);r[p+1]=(uint8_t)v;}
static void lng(uint8_t *r,unsigned p,unsigned v){word(r,p,v>>16);word(r,p+2,v);}
static unsigned get(const uint8_t *r,unsigned p){return r[p]*256u+r[p+1];}
static ZTR158Game *game(void){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);g->cpu.ram=g->ram;g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    g->cpu.user=g;g->cpu.a[6]=0xff8000u;g->cpu.a[7]=0xfff000u;g->cpu.step_limit=1000000u;g->cpu.irq_at=INT64_MAX;g->head_valid=2;return g;
}
static unsigned count,control;static uint16_t output[100];
static void io(ZTCpu *c,uint32_t addr,uint32_t v,unsigned size){
    if(addr==0xc00004u||addr==0xc00006u){assert(size==4||size==2);if(size==2){control=(control<<16)|(v&65535u);return;}control=v;}
    if(addr==0xc00000u){assert(size==2&&count<100);if(count%10u==0)assert((((control>>16)&0x3fffu)|((control&3u)<<14))==0xc89au+(count/10u)*128u);output[count++]=(uint16_t)v;if(count==100)zt_cpu_fault(c,c->last_pc,0x209u);}
}
static void setup(ZTR158Game *g,unsigned x,unsigned y){
    lng(g->ram,0x1024u,0xff7000u);word(g->ram,0x0decu,x*256u+55u);word(g->ram,0x0deeu,y*256u+99u);
    lng(g->ram,0x0e16u,0xff7000u+y*32u+x);word(g->ram,0xeb8u,1);
    for(unsigned i=0;i<1024;i++)g->ram[0x7000u+i]=(uint8_t)(i%23u);
    for(unsigned i=0;i<256;i++){g->ram[0x7bc6u+i]=(uint8_t)(i%5u);rom[0xe23eu+i]=(uint8_t)(i*3u);}
}
static void map_test(void){
    for(unsigned mode=0;mode<2;mode++)for(unsigned pos=0;pos<3;pos++){
        unsigned x=pos==0?1:pos==1?14:31,y=pos==0?30:pos==1?15:0;
        ZTR158Game *g=game();setup(g,x,y);word(g->ram,0x1062u,mode?0x8000u:0u);
        uint16_t native[100];assert(!zt_r209_map_tiles(g->ram,rom,sizeof rom,native));
        count=control=0;g->cpu.io_write=io;PUSH32(&g->cpu,0x16dau);f_00E816(&g->cpu);
        assert(count==100&&g->cpu.fault_info==0x209u);assert(!memcmp(native,output,sizeof native));free(g);
    }
    ZTR158Game *g=game();setup(g,14,15);g->smooth_enabled=1;
    g->vdp.reg[1]=0x40;g->vdp.reg[2]=0x30;g->vdp.reg[12]=1;g->vdp.reg[16]=1;
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)word(g->vdp.vram,0xc89au+y*128u+x*2u,0xe347u);
    uint16_t last[100];for(unsigned i=0;i<60;i++){
        g->vblanks=i;g->head_seen_vblank=i;g->ram[0x0dec]=(uint8_t)(5u+i%23u);
        zt_r209_map_service(g);assert(g->map_valid);
        if(i%2u==0)memcpy(last,g->map_tiles,sizeof last);else assert(!memcmp(last,g->map_tiles,sizeof last));
    }
    assert(g->map_ticks==30);ZTNativeMenuVDP *v=malloc(sizeof *v);assert(v);*v=g->vdp;
    assert(zt_r209_map_apply(g,v)==1);assert(get(v->vram,0xc89a)==last[0]);assert(get(g->vdp.vram,0xc89a)==0xe347u);
    assert(!memcmp(v->cram,g->vdp.cram,sizeof v->cram));assert(!memcmp(v->sat_cache,g->vdp.sat_cache,sizeof v->sat_cache));
    g->smooth_enabled=0;zt_r209_map_service(g);assert(!g->map_valid&&!zt_r209_map_apply(g,v));free(v);free(g);
    puts("PASS R209 independent map tile renderer: original E816 both branches, six positions, 600 words; 30 Hz and off bypass");
}
static void owned_test(void){
    ZTR158Game *g=game();g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[4]=7;g->vdp.reg[16]=1;
    word(g->vdp.vram,0xe000u,0x2001u);g->vdp.vram[32]=0x22;g->vdp.cram[2u*18u+1u]=0x0e;
    static uint32_t raw[320*224],expected[320*224];static uint16_t own[320*224],expected_owner[320*224];static uint8_t pal[320*224],expected_pal[320*224];
    assert(!zt_r211_vdp_frame_owner(&g->vdp,expected,expected_owner,expected_pal,320,320,224));
    assert(!zt_r212_present_owned(g,NULL,NULL,raw,320,320,224,1,own,pal));
    assert(!memcmp(raw,expected,sizeof raw)&&!memcmp(own,expected_owner,sizeof own)&&!memcmp(pal,expected_pal,sizeof pal));
    assert(zt_r212_present_owned(g,NULL,NULL,raw,320,320,224,1,own,NULL)==-1);
    free(g);puts("PASS R212 shared presentation produces exact RGB, ownership and palette in one compose");
}
static void display_test(void){
    ZTR158Game *g=game();g->capture_render=1;
    g->vblanks=10;word(g->ram,0x0dec,20);g->cpu.d[3]=0x12345678;zt_r208_render_begin(&g->cpu);
    memset(g->ram+0x3926,0x11,10240);zt_r208_render_end(&g->cpu);
    g->vblanks=12;memset(g->vdp.vram+32,0x11,10240);zt_r209_observe_display(g);
    assert(zt_r208_displayed_snapshot(g)->visible_vblank==12&&zt_r208_displayed_snapshot(g)->d[3]==0x12345678);
    g->vblanks=14;word(g->ram,0x0dec,60);zt_r208_render_begin(&g->cpu);memset(g->ram+0x3926,0x22,10240);zt_r208_render_end(&g->cpu);
    g->vblanks=18;memset(g->vdp.vram+32,0x22,10240);zt_r209_observe_display(g);
    ZTR158Pose pose;assert(!zt_r158_smooth_pose(g,0,&pose)&&pose.x==20);g->vblanks=21;assert(!zt_r158_smooth_pose(g,0,&pose)&&pose.x==40);
    g->vblanks=24;assert(!zt_r158_smooth_pose(g,0,&pose)&&pose.x==60);
    free(g);puts("PASS R209 interpolation begins at first displayed VBlank, captured original CPU registers");
}
static void viewport_test(void){
    ZTR158Game *g=game();ZTNativeMenuVDP *v=&g->vdp;v->reg[1]=0x40;v->reg[12]=1;v->reg[4]=7;v->reg[16]=1;v->reg[13]=0x2f;
    memset(owner,0xff,sizeof owner);for(unsigned x=0;x<32;x++)for(unsigned y=0;y<10;y++)word(v->vram,0xe000u+2u*((5u+y)*64u+4u+x),1u+x*10u+y);
    unsigned vx,vy;assert(zt_r208_find_view(owner,&vx,&vy)==-1);assert(!zt_r209_find_view(v,owner,&vx,&vy)&&vx==32&&vy==40);
    v->vram[0xbc03u]=1;assert(zt_r209_find_view(v,owner,&vx,&vy)==-1);free(g);
    puts("PASS R209 viewport inferred from complete tile layout without opaque pixels; rejects scrolled fixture");
}
static void texture_test(void){
    ZTR158Game *g=game();unsigned p=0xbcd6u;
    word(g->ram,p,20);g->ram[p+2]=1;g->ram[p+3]=1;word(g->ram,p+4,6);
    word(g->ram,p+6,2);word(g->ram,p+8,0x1234);word(g->ram,p+10,0xffff);word(g->ram,p+12,14);
    word(g->ram,p+14,2);word(g->ram,p+16,0x4321);word(g->ram,p+18,0xffff);word(g->ram,p+20,6);
    word(g->ram,p,22); /* sentinel + offset are within this entry */
    g->capture_render=1;g->smooth_enabled=1;g->cadence_armed=1;g->cadence_generation=3;g->texture_next=4;
    zt_r208_render_begin(&g->cpu);zt_r208_render_end(&g->cpu);
    const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(g);assert(s);
    uint8_t *scratch=malloc(65536u);assert(scratch);
    for(unsigned i=0;i<16;i++){
        g->vblanks=i;memcpy(scratch,s->ram,65536u);
        assert(zt_r209_visual_texture_key(g)==i/4u);
        assert(zt_r209_replay_visual_textures(g,s,scratch)==(int)(i/4u));
        assert(get(scratch,0x63c8u)==(i<4?0u:(i/4u)%2u?0x1234u:0x4321u));
        assert(get(g->ram,0x63c8u)==0u);
    }
    g->vblanks=8;g->texture_ticks=2;g->texture_next=12;assert(zt_r209_visual_texture_key(g)==2);
    g->smooth_enabled=0;assert(!zt_r209_visual_texture_key(g));
    g->smooth_enabled=1;g->cadence_generation++;assert(!zt_r209_visual_texture_key(g));
    free(scratch);free(g);puts("PASS R209 animated texture replay at independent 15 Hz, cache epoch and live RAM isolation");
}
int main(void){map_test();display_test();owned_test();viewport_test();texture_test();return 0;}
