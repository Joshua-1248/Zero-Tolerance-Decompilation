#include "bzt/bzt_frontend_runtime.h"
#include "native_controls_r159.h"
#include "native_window3d_r176.h"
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
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned pixels=0;for(unsigned ch=0;ch<5;ch++){
 BZTFrontend*f=cold(argv[1],ch);ZTR160Motion m={.enabled=1};for(unsigned i=0;i<40;i++)complete(f,0,&m);
 uint8_t slots[25];memcpy(slots,f->ram+0x1060,sizeof slots);unsigned kind=f->ram[0x1086];uint8_t bank[672];memcpy(bank,f->vdp.vram+0x9de0,sizeof bank);
 unsigned vx,vy;int view=zt_r209_find_view(&f->vdp,NULL,&vx,&vy);printf("char %u view=%d %u,%u\n",ch,view,vx,vy);assert(!view);
 m.quick_kick=1;for(unsigned i=0;i<8;i++){complete(f,0,&m);assert(f->modern.kick_phase==(i<4?i+1:0));uint32_t frame[320*224];assert(!zt_native_menu_vdp_frame(&f->vdp,frame,320,320,224));unsigned n=bzt_frontend_kick_overlay(f,frame);printf("phase %u pixels %u\n",f->modern.kick_phase,n);if(i>=1&&i<=3){assert(n);pixels+=n;}else assert(!n);assert(!memcmp(bank,f->vdp.vram+0x9de0,sizeof bank));assert(f->ram[0x1086]==kind&&!memcmp(slots,f->ram+0x1060,20));}
 m.quick_kick=0;complete(f,0,&m);m.quick_kick=1;complete(f,0,&m);assert(f->modern.kick_phase==1);m.quick_kick=0;complete(f,0,&m);assert(f->modern.kick_phase==2);done(f);
 }printf("PASS all 5 characters: quick kick phases, hold/repress, %u composited boot pixels, unchanged weapon bank and inventory\n",pixels);return 0;}
