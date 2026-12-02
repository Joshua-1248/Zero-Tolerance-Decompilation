#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00E966(ZTCpu *c);
static uint8_t rom[2097152];
static void w(uint8_t *r,unsigned a,unsigned x){r[a]=(uint8_t)(x>>8);r[a+1]=(uint8_t)x;}
static void l(uint8_t *r,unsigned a,unsigned x){w(r,a,x>>16);w(r,a+2,x);}
static unsigned r(const uint8_t *p,unsigned a){return 256u*p[a]+p[a+1];}
static ZTR158Game *game(void){ZTR158Game *g=calloc(1,sizeof *g);assert(g);g->cpu.ram=g->ram;g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->cpu.user=g;g->cpu.a[6]=0xff8000u;g->cpu.a[7]=0xfff000u;g->cpu.step_limit=100000;g->cpu.irq_at=INT64_MAX;g->head_valid=2;return g;}
static void parity(void){
 for(unsigned mode=0;mode<2;mode++)for(unsigned dots=0;dots<2;dots++)for(unsigned pos=0;pos<5;pos++){
  ZTR158Game *g=game();unsigned x=(unsigned[]){0,8191,3600,1299,7001}[pos],y=(unsigned[]){8191,0,3999,6909,1200}[pos];
  w(g->ram,0xdec,x);w(g->ram,0xdee,y);w(g->ram,0xde8,((x>>8)<5?5:(x>>8)>27?27:x>>8)*256+(x&255));w(g->ram,0xdea,((y>>8)<5?5:(y>>8)>27?27:y>>8)*256+(y&255));
  w(g->ram,0xe00,(unsigned)((int)pos*99-200));w(g->ram,0xe02,(unsigned)(183-(int)pos*111));g->ram[0xeb7]=(uint8_t)dots;g->ram[0x1062]=(uint8_t)(mode?128:0);
  unsigned table=mode?0xe956:0xeb4a;for(unsigned j=0;j<8;j++)w(rom,table+2*j,0xe350+j);g->cpu.d[5]=0xe350+pos;g->cpu.a[2]=0xff9000;w(g->ram,66,9);
  uint16_t marker[4][3];unsigned count=(unsigned)zt_r210_map_marker(g->ram,rom,sizeof rom,pos,marker);assert(count==(dots?4u:1u));
  PUSH32(&g->cpu,0x16da);f_00E966(&g->cpu);assert(!g->cpu.fault);assert(g->cpu.a[2]==0xff9000+count*8);
  for(unsigned j=0;j<count;j++){unsigned a=0x9000+j*8;assert(marker[j][0]==r(g->ram,a));assert(marker[j][1]==r(g->ram,a+4));assert(marker[j][2]==r(g->ram,a+6));}
  free(g);
 }
 puts("PASS R210 player marker and heading dots match original E966/E99E, 20 cases");
}
static void sat(void){
 ZTR158Game *g=game();ZTNativeMenuVDP *v=&g->vdp;g->smooth_enabled=1;g->map_valid=1;g->marker_count=4;g->map_marker_mode=0;v->reg[1]=0x40;v->reg[2]=0x30;v->reg[12]=1;v->reg[16]=1;v->reg[5]=0x54;
 for(unsigned j=0;j<8;j++)w(rom,0xeb4a+j*2,0xe350+j);
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v->vram,0xc89a+y*128+x*2,0xe347);
 unsigned base=0xa800;for(unsigned j=0;j<5;j++){unsigned a=base+j*8;w(v->vram,a,302+j);w(v->vram,a+2,j==4?0:j+1);w(v->vram,a+4,j==0?0xe350:j<4?0xe34f:0xe370);w(v->vram,a+6,270+j);if(j<4){g->map_marker[j][0]=(uint16_t)(310+j);g->map_marker[j][1]=(uint16_t)(j?0xe34f:0xe353);g->map_marker[j][2]=(uint16_t)(280+j);}}
 v->sat_cache_live=1;for(unsigned j=0;j<80;j++)memcpy(v->sat_cache[j],v->vram+base+j*8,4);
 ZTNativeMenuVDP *s=malloc(sizeof *s);assert(s);*s=*v;assert(zt_r210_map_marker_apply(g,s)==1);for(unsigned j=0;j<4;j++){unsigned a=base+j*8;assert(r(s->vram,a)==310+j&&r(s->vram,a+6)==280+j&&r(s->vram,a+2)==j+1);assert(r(s->sat_cache[j],0)==310+j);}assert(!memcmp(s->vram+base+32,v->vram+base+32,8));assert(r(v->vram,base)==302);
 g->smooth_enabled=0;*s=*v;assert(!zt_r210_map_marker_apply(g,s)&&!memcmp(s,v,sizeof *s));g->smooth_enabled=1;g->marker_count=1;assert(!zt_r210_map_marker_apply(g,s));g->marker_count=4;s->sat_cache[0][3]=127;assert(!zt_r210_map_marker_apply(g,s));free(s);free(g);puts("PASS R210 scratch SAT marker replacement preserves links, unrelated sprites, live SAT and disabled mode");
}
static void cadence(void){
 ZTR158Game *g=game();ZTNativeMenuVDP *v=&g->vdp;g->smooth_enabled=1;v->reg[1]=0x40;v->reg[2]=0x30;v->reg[12]=1;v->reg[16]=1;
 l(g->ram,0x1024,0xff7000);for(unsigned j=0;j<8;j++)w(rom,0xeb4a+j*2,0xe350+j);
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v->vram,0xc89a+y*128+x*2,0xe347);
 uint16_t previous[4][3];for(unsigned i=0;i<60;i++){g->vblanks=g->head_seen_vblank=i;w(g->ram,0xdec,3600+i*32);w(g->ram,0xdee,4000);zt_r209_map_service(g);assert(g->map_valid&&g->marker_count==1);if(i%2==0){memcpy(previous,g->map_marker,sizeof previous);assert(previous[0][1]==0xe350+(i/4)%8);}else assert(!memcmp(previous,g->map_marker,sizeof previous));}
 assert(g->map_ticks==30);g->smooth_enabled=0;zt_r209_map_service(g);assert(!g->map_valid);free(g);puts("PASS R210 marker positions at 30 nominal Hz, unchanged 15 Hz blink phase, off bypass");
}
static unsigned enemy,other;
static void dispatch(ZTCpu *c){c->a[0]=0xff7000;if(!zt_r208_skip_actor(c))enemy++;c->a[0]=0xff7100;if(!zt_r208_skip_actor(c))other++;c->a[7]+=4;}
static void debt(void){ZTR158Game *g=game();g->smooth_enabled=1;g->cadence_armed=1;g->ai_next=0;l(rom,0xab0c,0x18000);l(g->ram,0x7012,0x18000);w(g->ram,0x7036,100);l(g->ram,0x7112,0x18002);w(g->ram,0x7136,100);
 g->vblanks=19;for(unsigned i=0;i<5;i++)zt_r208_actor_call(&g->cpu,dispatch,0x16b6);assert(enemy==3&&other==5&&g->ai_ticks==3&&g->ai_next==60);g->vblanks=24;zt_r208_actor_call(&g->cpu,dispatch,0x16b6);assert(enemy==4&&other==6);g->ram[0x28fc]=1;zt_r208_actor_call(&g->cpu,dispatch,0x16b6);assert(enemy==5&&other==7);free(g);puts("PASS R210 retains overdue AI deadlines and services one per safe traversal; shared dispatcher once per call");}
int main(void){parity();sat();cadence();debt();return 0;}
