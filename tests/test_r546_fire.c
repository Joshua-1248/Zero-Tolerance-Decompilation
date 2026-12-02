#include "bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return (unsigned)p[0]*256u+p[1];}
static unsigned l(const uint8_t*p){return (w(p)<<16)|w(p+2);}
static void step(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)step(f,0);assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);step(f,0);step(f,128);wait(f,BZT_CHARACTER_READY);step(f,0);for(unsigned i=0;i<ch;i++){step(f,1);wait(f,BZT_CHARACTER_READY);step(f,0);}assert(f->selection==ch);step(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static void complete(BZTFrontend*f,unsigned b){unsigned n=f->gameplay_ticks;step(f,b);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)step(f,0);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1)fprintf(stderr,"STOP tick=%u buttons=$%x PC=$%x phase=%d kind=%u attack=%u timer=%u ammo=%u queue=%u texttimer=%u\n",n,b,f->next_pc,f->phase,f->ram[0x1086],w(f->ram+0x1090),w(f->ram+0x108e),w(f->ram+0x1062),w(f->ram+0x910),w(f->ram+0x912));assert(f->next_pc==0x13e0&&f->gameplay_ticks==n+1&&!f->unknown_io&&!f->z80.fault);}
static void close_f(BZTFrontend*f){bzt_frontend_close(f);free(f);}
static void digit_check(BZTFrontend*f,unsigned amount){unsigned count=((((amount-1)&65535u)>>8)+1)&127u;unsigned ones=count%10,tens=count/10;unsigned a=0x164148+24*(ones/2)+2*(ones&1),t=0x164148+24*(tens/2)+2*(tens&1);for(unsigned i=0;i<6;i++){assert(w(f->vdp.vram+0x9448+4*i)==(count<10?0:w(f->rom+t+4*i)));assert(w(f->vdp.vram+0x944a+4*i)==w(f->rom+a+4*i));}}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 BZTFrontend*f=cold(argv[1],3);complete(f,0);assert(f->ram[0x1086]==0);complete(f,16);for(unsigned i=0;i<31;i++)complete(f,16);assert(!w(f->ram+0x108e)&&!w(f->ram+0x1090));complete(f,0);
 for(unsigned attack=0;attack<3;attack++){for(unsigned i=0;i<7;i++){complete(f,16);assert(w(f->ram+0x1090)==(i==6?0:i+2));assert(w(f->ram+0x1092)==3);}for(unsigned i=0;i<3;i++){complete(f,16);assert(!w(f->ram+0x1090));}complete(f,0);}printf("PASS three unarmed swings, held fire no repeat, early fire during raise ignored (%u ticks)\n",f->gameplay_ticks);close_f(f);
 f=cold(argv[1],4);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);assert(f->ram[0x1086]==12&&w(f->ram+0x1062)==0x600);unsigned statistic=l(f->ram+0xe3a);
 for(unsigned shot=0;shot<5;shot++){
  for(unsigned i=0;i<4;i++){complete(f,16);assert(w(f->ram+0x1090)==(i==3?0:i+2));assert(w(f->ram+0x1062)==0x500-0x100*shot);digit_check(f,0x500-0x100*shot);}
  if(shot==3){assert(w(f->ram+0x912)>0);unsigned first=w(f->vdp.vram+0xca04);assert(first==w(f->rom+0x20a3c+2*('A'-32)));for(unsigned i=0;i<25;i++)complete(f,16);assert(!w(f->ram+0x912)&&!w(f->ram+0x910));assert(w(f->vdp.vram+0xca04)==0xe514);}
  complete(f,16);assert(!w(f->ram+0x1090));complete(f,0);
 }
 assert(w(f->ram+0x1060)==12&&w(f->ram+0x1062)==0x100);assert(l(f->ram+0xe3a)==statistic+0x500);
 complete(f,16);assert(!w(f->ram+0x1060)&&!w(f->ram+0x1062)&&!f->ram[0x1085]&&f->ram[0x1087]==0);for(unsigned i=0;i<512;i++)assert(!f->vdp.vram[0x93e0+i]);assert(l(f->ram+0xe3a)==statistic+0x700);
 for(unsigned i=0;i<40;i++){complete(f,0);}assert(f->ram[0x1086]==0&&!w(f->ram+0x108e));printf("PASS five ammo decrements, original digit pixels, warning and clear, equality removal and switch to fists (%u ticks)\n",f->gameplay_ticks);close_f(f);return 0;}
