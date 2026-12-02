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
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned ticks=0,guards=0;for(unsigned ch=0;ch<5;ch++)for(unsigned mode=0;mode<6;mode++){BZTFrontend*f=cold(argv[1],ch);assert(complete(f,0));for(unsigned i=0;i<350;i++){unsigned b=mode==0?4:mode==1?8:mode==2?(i<25?1:4):mode==3?(i<25?1:8):mode==4?(i%60<30?5:8):(i%60<30?9:4);if(!complete(f,b)){unsigned cell=l(f->ram+0xe20);unsigned prop=cell>=0xff0000&&cell<0x1000000?f->ram[0xa4ea+f->ram[cell&65535]]:255;printf("GUARD ch=%u mode=%u i=%u heading=%u x=%u y=%u ray=%u tile_prop=%u\n",ch,mode,i,w(f->ram+0xe12),w(f->ram+0xdfa),w(f->ram+0xdfc),f->rays_returned,prop);assert(mode>=4&&f->next_pc==0xed9e);guards++;break;}ticks++;if(i==349)printf("PASS ch=%u mode=%u 350 ticks\n",ch,mode);}bzt_frontend_close(f);free(f);}assert(guards==10);printf("PASS %u completed stress ticks, %u explicit later item-event guards\n",ticks,guards);return 0;}
