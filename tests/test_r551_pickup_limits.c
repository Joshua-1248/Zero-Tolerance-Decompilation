#include "bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return ((unsigned)p[0]<<8)|p[1];}
static unsigned l(const uint8_t*p){return (w(p)<<16)|w(p+2);}
static int tick(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);return rc;}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)assert(!tick(f,0));assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);tick(f,0);tick(f,128);wait(f,BZT_CHARACTER_READY);tick(f,0);for(unsigned i=0;i<ch;i++){tick(f,1);wait(f,BZT_CHARACTER_READY);tick(f,0);}assert(f->selection==ch);tick(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static unsigned complete(BZTFrontend*f,unsigned buttons){unsigned n=f->gameplay_ticks;tick(f,buttons);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)tick(f,0);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1){printf("STOP tick=%u PC=$%x phase=%d flag=%u q=$%x type=%u timer=%u\n",n,f->next_pc,f->phase,w(f->ram+2),l(f->ram+0x36),f->ram[0x1086],w(f->ram+0x108e));return 0;}return 1;}
static void check_digits(BZTFrontend*f,unsigned slot,unsigned qty){
 unsigned n=(qty+255)/256,one=n%10,ten=n/10;
 unsigned a=0x164148+24*(one/2)+2*(one&1),t=0x164148+24*(ten/2)+2*(ten&1);
 for(unsigned i=0;i<6;i++){
  assert(w(f->vdp.vram+0x9448+512*slot+4*i)==(n<10?0:w(f->rom+t+4*i)));
  assert(w(f->vdp.vram+0x944a+512*slot+4*i)==w(f->rom+a+4*i));
 }
}
static void put(uint8_t*p,unsigned n){p[0]=n>>8;p[1]=n;}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 for(unsigned scenario=0;scenario<3;scenario++){
  BZTFrontend*f=cold(argv[1],scenario==2?4:0);assert(complete(f,0));
  for(unsigned i=0;i<74;i++)assert(complete(f,i%60<30?5:8));
  assert(!w(f->ram+0xe34));
  if(scenario<2)put(f->ram+0x1062,scenario==0?0x6300:0x6200);
  else{const unsigned kinds[]={12,2,4,5,7};for(unsigned i=0;i<5;i++){put(f->ram+0x1060+4*i,kinds[i]);put(f->ram+0x1062+4*i,0x600);}f->ram[0x1085]=5;}
  assert(complete(f,5));unsigned p=l(f->ram+0xe20),x=w(f->ram+0xdfa)>>8,y=w(f->ram+0xdfc)>>8;
  assert(p==0xffbbed);unsigned cell=f->ram[p&65535];assert(cell==f->ram[0xa5fa+x+32*y]);
  if(scenario==1){assert(!cell&&w(f->ram+0xe34)==1&&w(f->ram+0x1062)==0x6300);check_digits(f,0,0x6300);assert(w(f->ram+0x910)==1);}
  else{assert(cell&&f->ram[0xa4ea+cell]==32&&!w(f->ram+0xe34)&&!w(f->ram+0x910));assert(w(f->ram+0x1062)==(scenario==0?0x6300:0x600));}
  for(unsigned i=0;i<25;i++)assert(complete(f,0));
  assert(!w(f->ram+0x910)&&!w(f->ram+0x912));assert(!f->unknown_io&&!f->z80.fault);
  printf("PASS %s\n",scenario==0?"full ammo retains pickup":scenario==1?"near-cap acquisition clamps to 99, HUD digits and message":"full inventory retains pickup");
  bzt_frontend_close(f);free(f);
 }return 0;}
