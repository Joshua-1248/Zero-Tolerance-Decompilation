#include "bzt/bzt_frontend_runtime.h"
#include "bzt/bzt_player_r539.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return (unsigned)p[0]*256u+p[1];}
static unsigned l(const uint8_t*p){return (w(p)<<16)|w(p+2);}
static void tick(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)tick(f,0);assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);tick(f,0);tick(f,128);wait(f,BZT_CHARACTER_READY);tick(f,0);for(unsigned i=0;i<ch;i++){tick(f,1);wait(f,BZT_CHARACTER_READY);tick(f,0);}assert(f->selection==ch);tick(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static void complete(BZTFrontend*f,unsigned buttons){unsigned n=f->gameplay_ticks;tick(f,buttons);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)tick(f,0);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1)fprintf(stderr,"STOP tick=%u buttons=$%x PC=$%x phase=%d vertical=%d height=%u weapon=%u requested=%u timer=%u q=$%x\n",n,buttons,f->next_pc,f->phase,(int16_t)w(f->ram+0xe28),w(f->ram+0xe2c),f->ram[0x1086],f->ram[0x1087],w(f->ram+0x108e),l(f->ram+0x36));assert(f->next_pc==0x13e0&&f->gameplay_ticks==n+1);assert(!f->unknown_io&&!f->z80.fault);}
static void close_f(BZTFrontend*f){bzt_frontend_close(f);free(f);}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned total=0,edges=0,vertical_frames=0;for(unsigned ch=0;ch<5;ch++){
 BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
 unsigned initial=f->ram[0x1086];assert(initial==f->rom[0x128f0+w(f->ram+0x1060)]);unsigned changes=0;
 for(unsigned cycle=0;cycle<5;cycle++){
  uint8_t order[5];memcpy(order,f->ram+0x1080,5);unsigned kind=f->rom[0x128f0+w(f->ram+0x1060+4u*order[1])];unsigned previous=f->ram[0x1086];
  for(unsigned i=0;i<5;i++){complete(f,0x20);assert(!memcmp(f->ram+0x1080,order+1,4)&&f->ram[0x1084]==order[0]);if(i==0){assert(!memcmp(f->ram+0x1080,order+1,4)&&f->ram[0x1084]==order[0]);edges++;}}
  assert(f->ram[0x1086]==kind&&f->ram[0x1087]==255u);if(previous!=kind)changes++;
  complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);assert(w(f->ram+0x108e)==0);
 }
 assert(f->ram[0x1086]==initial);printf("CHAR %u inventory: initial=%u switches=%u, completed ticks=%u\n",ch,initial,changes,f->gameplay_ticks);total+=f->gameplay_ticks;close_f(f);
 f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<18;i++){complete(f,i==0?0x41u:0);int h=(int16_t)w(f->ram+0xe28);assert((int16_t)w(f->ram+0xe2c)==h);if(h)vertical_frames++;if(i==0)assert(h==9);if(i==17)assert(h==0);}
 for(unsigned i=0;i<45;i++){complete(f,i<6?0x42u:0);int h=(int16_t)w(f->ram+0xe28);assert((int16_t)w(f->ram+0xe2c)==h);if(h)vertical_frames++;if(i==0)assert(h==-4);if(i==3)assert(h==-16);if(i==44)assert(h==0);}
 printf("CHAR %u stance: jump and crouch returned to zero; ticks=%u\n",ch,f->gameplay_ticks);total+=f->gameplay_ticks;close_f(f);
 }
 assert(edges==25);printf("PASS %u completed ticks, %u inventory edges, %u nonzero vertical frames\n",total,edges,vertical_frames);return 0;}
