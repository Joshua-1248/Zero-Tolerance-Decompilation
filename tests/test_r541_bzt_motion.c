#include "bzt/bzt_frontend_runtime.h"
#include "bzt/bzt_player_r539.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return p[0]*256u+p[1];}
static int tick(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"phase=%d pc=%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);return rc;}
static void wait(BZTFrontend*f,BZTMenuPhase phase){for(unsigned i=0;i<150&&f->phase!=phase;i++)assert(!tick(f,0));assert(f->phase==phase);}
static BZTFrontend* cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);tick(f,0);tick(f,128);wait(f,BZT_CHARACTER_READY);tick(f,0);for(unsigned i=0;i<ch;i++){tick(f,1);wait(f,BZT_CHARACTER_READY);tick(f,0);}assert(f->selection==ch);tick(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static void finish(BZTFrontend*f){bzt_frontend_close(f);free(f);}
/* Independent expected speed from literal cold-start ROM values, not a
 * second production motion routine. Each input is applied on the actual
 * first gameplay VBlank, not to a disconnected test object. */
int main(int argc,char**argv){assert(argc==2);const unsigned inputs[]={0,1,2,4,8,0x44,0x48,0x41,0x42,5,9};unsigned cases=0,moved=0,turned=0;
 for(unsigned ch=0;ch<5;ch++)for(unsigned k=0;k<sizeof inputs/sizeof *inputs;k++){
  unsigned b=inputs[k];BZTFrontend*f=cold(argv[1],ch);unsigned x=w(f->ram+0xdfa),y=w(f->ram+0xdfc);assert(!w(f->ram+0xea8)&&!w(f->ram+0xeac)&&!w(f->ram+0xeb0));int rc=tick(f,b);printf("first ch=%u b=%02x rc=%d phase=%d pc=%x rays=%u stride=%u flag=%u\n",ch,b,rc,f->phase,f->next_pc,f->rays_returned,w(f->ram+0x5ec2),w(f->ram+2));if(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT){assert(!rc);rc=tick(f,0);printf("after wait rc=%d phase=%d pc=%x tiles=%u\n",rc,f->phase,f->next_pc,f->automap_draw.tiles);}assert(f->phase==BZT_GAME_BOUNDARY);if(b==0x41||b==0x42)assert(f->next_pc==0x1744);else{assert(f->next_pc==0x1750);assert(f->rays_returned==(w(f->ram+0x5ec2)==8?17:129));assert(w(f->ram+2)==0&&f->automap_draw.tiles==100);assert(f->ram[0x2e]==b);}assert(f->ram[0x5da3]==1&&!f->unknown_io&&!f->z80.fault);
  int ft=0,lt=0,tt=0,fc=0,lc=0,tc=0,v=0;
  if(b&64u){if(b&4)lt=-60;if(b&8)lt=60;if(b&1)v=9;if(b&2)v=-4;}
  else{if(b&1)ft=ch==3?45:40;if(b&2)ft=ch==3?-35:-20;if(b&4)tt=-40;if(b&8)tt=40;}
  if(v<=0){/* cold crouch changes vertical only; target halving uses previous height zero */fc=ft<0?-((-ft+15)/16):(ft+15)/16;lc=lt<0?-((-lt+15)/16):(lt+15)/16;tc=tt<0?-3:tt>0?3:0;}
  assert(w(f->ram+0xeae)==(uint16_t)ft&&w(f->ram+0xeb2)==(uint16_t)lt&&w(f->ram+0xeaa)==(uint16_t)tt);assert(w(f->ram+0xeac)==(uint16_t)fc&&w(f->ram+0xeb0)==(uint16_t)lc&&w(f->ram+0xea8)==(uint16_t)tc&&w(f->ram+0xe28)==(uint16_t)v);
  unsigned heading=(unsigned)tc&511u;assert(w(f->ram+0xe12)==heading&&w(f->ram+0xe0e)==w(f->rom+0x7a4e +4*heading)&&w(f->ram+0xe10)==w(f->rom+0x7a50+4*heading));
  unsigned nx=w(f->ram+0xdfa),ny=w(f->ram+0xdfc);if(fc||lc){assert(x!=nx||y!=ny);moved++;}else assert(x==nx&&y==ny);if(tc)turned++;
  printf("character=%u buttons=%02x x=%04x->%04x y=%04x->%04x heading=%u speed=%d/%d vertical=%d next=$%x\n",ch,b,x,nx,y,ny,heading,fc,lc,v,f->next_pc);cases++;finish(f);
 }
 printf("PASS %u ROM-backed first-frame input cases; %u displacements, %u turns\n",cases,moved,turned);
 /* Guard checks on actual cold RAM snapshots. */
 BZTFrontend*f=cold(argv[1],0);uint8_t*ram=malloc(65536);assert(ram);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;
 unsigned guards=0;
 for(unsigned i=0;i<30;i++){memcpy(ram,f->ram,65536);ram[0x5da8+8*i]=0;uint32_t pc=0x15002;assert(bzt_r539_anim_return(&c,&pc)==-2&&pc==0x15002&&ram[0x5da3]==f->ram[0x5da3]);guards++;}
 for(unsigned i=0;i<6;i++){memcpy(ram,f->ram,65536);ram[0x2e]=ram[0x32]=0;uint32_t pc=0x16b8;switch(i){case 0:ram[0x2e]=128;break;case 1:ram[0x6d7]=1;break;case 2:ram[0x283b]=1;break;case 3:ram[0x2f]=8;break;case 4:ram[0x2e]=0x20;break;case 5:ram[0x2e]=0x60;ram[0x32]=0x20;break;}assert(bzt_r539_player_prefix(&c,&pc)==-2);guards++;}
 memcpy(ram,f->ram,65536);ram[0x2e]=1;ram[0x32]=0;ram[0x2a50]=1;uint32_t pc=0x16b8;unsigned x=w(ram+0xdfa),y=w(ram+0xdfc);assert(bzt_r539_player_prefix(&c,&pc)==-2&&pc==0xe65a&&w(ram+0xdfa)==x&&w(ram+0xdfc)==y);guards++;
 memcpy(ram,f->ram,65536);ram[0xdfa]=15;assert(!bzt_r539_window_idle(&c));guards++;
 printf("PASS %u unsupported-state guards (active animations, pause, actor list, extended input, weapon edge, combo latch, slow timer and recenter)\n",guards);free(ram);finish(f);
 return 0;}
