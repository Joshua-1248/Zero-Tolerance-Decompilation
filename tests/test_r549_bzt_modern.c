#include "bzt/bzt_frontend_runtime.h"
#include "native_controls_r159.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return ((unsigned)p[0]<<8)|p[1];}
static int sw(const uint8_t*p){unsigned n=w(p);return n<32768?(int)n:(int)n-65536;}
static void tick(BZTFrontend*f,unsigned b,const ZTR160Motion*m){int rc=bzt_frontend_step_controls(f,(uint8_t)b,m);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d\n",f->phase,f->next_pc,f->error);assert(rc>=0);}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)tick(f,0,NULL);assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);tick(f,0,NULL);tick(f,128,NULL);wait(f,BZT_CHARACTER_READY);tick(f,0,NULL);for(unsigned i=0;i<ch;i++){tick(f,1,NULL);wait(f,BZT_CHARACTER_READY);tick(f,0,NULL);}assert(f->selection==ch);tick(f,128,NULL);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static void complete(BZTFrontend*f,unsigned b,const ZTR160Motion*m){unsigned n=f->gameplay_ticks;tick(f,b,m);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)tick(f,b,m);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1)fprintf(stderr,"STOP tick=%u PC=$%x phase=%d height=%d\n",n,f->next_pc,f->phase,sw(f->ram+0xe28));assert(f->next_pc==0x13e0&&f->gameplay_ticks==n+1&&!f->unknown_io&&!f->z80.fault);}
static void done(BZTFrontend*f){bzt_frontend_close(f);free(f);}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned total=0;for(unsigned ch=0;ch<5;ch++){
 BZTFrontend*f=cold(argv[1],ch);ZTR160Motion m={.enabled=1};complete(f,0,&m);unsigned heading=w(f->ram+0xe12),x=w(f->ram+0xdfa),y=w(f->ram+0xdfc);
 m.forward=32767;m.lateral=16384;complete(f,0,&m);assert(sw(f->ram+0xeae)==(ch==3?45:40)&&sw(f->ram+0xeb2)==30);assert(sw(f->ram+0xeac)>0&&sw(f->ram+0xeb0)>0);assert(w(f->ram+0xe12)==heading);for(unsigned i=0;i<3;i++)complete(f,0,&m);assert(x!=w(f->ram+0xdfa)||y!=w(f->ram+0xdfc));
 m.forward=m.lateral=0;m.turn=8192;m.turn_source=ZT_TURN_ANALOG;heading=w(f->ram+0xe12);complete(f,0,&m);assert(w(f->ram+0xe12)==((heading+10)&511)&&sw(f->ram+0xea8)==10);
 m.turn=-16384;heading=w(f->ram+0xe12);complete(f,0,&m);assert(w(f->ram+0xe12)==((heading-20)&511));m.turn=0;m.turn_source=ZT_TURN_NEUTRAL;heading=w(f->ram+0xe12);complete(f,0,&m);assert(w(f->ram+0xe12)==heading&&sw(f->ram+0xea8)==0);
 m.quick_turn=1;complete(f,0,&m);assert(w(f->ram+0xe12)==((heading+256)&511));unsigned h=w(f->ram+0xe12);assert(w(f->ram+0xe0e)==w(f->rom+0x7a4eu+4*h)&&w(f->ram+0xe10)==w(f->rom+0x7a50u+4*h));for(unsigned i=0;i<4;i++)complete(f,0,&m);assert(w(f->ram+0xe12)==h);m.quick_turn=0;complete(f,0,&m);
 total+=f->gameplay_ticks;done(f);
 f=cold(argv[1],ch);m=(ZTR160Motion){.enabled=1};complete(f,0,&m);for(unsigned i=0;i<32;i++)complete(f,0,&m);uint8_t order[5];memcpy(order,f->ram+0x1080,5);m.previous=1;for(unsigned i=0;i<5;i++)complete(f,0,&m);for(unsigned i=0;i<5;i++)assert(f->ram[0x1080+i]==order[(i+4)%5]);m.previous=0;for(unsigned i=0;i<32;i++)complete(f,0,&m);complete(f,0x20,&m);assert(!memcmp(f->ram+0x1080,order,5));complete(f,0,&m);for(unsigned i=0;i<32;i++)complete(f,0,&m);
 m.jump=1;complete(f,0,&m);assert(sw(f->ram+0xe28)==9);for(unsigned i=0;i<19;i++)complete(f,0,&m);assert(sw(f->ram+0xe28)==0);m.jump=0;m.crouch=1;for(unsigned i=0;i<6;i++)complete(f,0,&m);assert(sw(f->ram+0xe28)==-16);m.crouch=0;for(unsigned i=0;i<45;i++)complete(f,0,&m);assert(sw(f->ram+0xe28)==0);
 total+=f->gameplay_ticks;done(f);
 f=cold(argv[1],ch);m=(ZTR160Motion){.enabled=1};complete(f,0,&m);f->modern.responsive=1;m.forward=32767;complete(f,0,&m);assert(sw(f->ram+0xeac)>=21);m.forward=0;complete(f,0,&m);assert(sw(f->ram+0xeac)<=8);total+=f->gameplay_ticks;done(f);
 f=cold(argv[1],ch);complete(f,0,NULL);f->modern.responsive=1;complete(f,1,NULL);assert(sw(f->ram+0xeac)>=21);complete(f,0,NULL);assert(sw(f->ram+0xeac)<=8);total+=f->gameplay_ticks;done(f);
 printf("PASS char=%u combined movement, analog yaw, quick turn, previous/next, jump, crouch, responsive movement in both schemes\n",ch);
 }
 BZTModernInput s={0};ZTR160Motion m={.enabled=1,.jump=1,.quick_turn=1,.previous=1};bzt_modern_sample(&s,&m);m.jump=m.quick_turn=m.previous=0;bzt_modern_sample(&s,&m);assert(s.jump_pending&&s.turn_pending&&s.previous_pending);bzt_modern_sample(&s,NULL);assert(!s.jump_pending&&!s.turn_pending&&!s.previous_pending);
 printf("PASS %u native gameplay ticks and host edge retention\n",total);return 0;}
