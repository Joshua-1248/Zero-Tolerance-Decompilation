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
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned total=0;unsigned bytes=0,rotations=0;
 for(unsigned ch=0;ch<5;ch++){
  BZTFrontend*f=cold(argv[1],ch);assert(complete(f,0));unsigned n=1;
  for(unsigned i=1;i<64;i++){
   unsigned qend=l(f->ram+0x36)&65535u;assert(qend>0x544&&l(f->ram+qend)==0xffffffffu);
   unsigned dma=f->vdp.dma_words_68k,words=0;uint8_t raster[10240];memcpy(raster,f->ram+0x624a,sizeof raster);unsigned prior_scroll=w(f->ram+0xe30);
   uint8_t expected[65536]={0},written[65536]={0};
   uint8_t sat[1024];unsigned satbytes=(l(f->ram+0x3e)&65535u)-0x44;assert(satbytes<=sizeof sat);memcpy(sat,f->ram+0x44,satbytes);
   for(unsigned q=0x544;q<qend;q+=14){
    unsigned n=(w(f->ram+q)&255)|((w(f->ram+q+2)&255)<<8);
    unsigned src=2*((w(f->ram+q+4)&255)|((w(f->ram+q+6)&255)<<8)|((w(f->ram+q+8)&127)<<16));
    unsigned dest=(w(f->ram+q+10)&0x3fff)|((w(f->ram+q+12)&3)<<14);
    assert(dest+2*n<=65536);const uint8_t*data=src>=0xff0000?f->ram+(src&65535):f->rom+src;
    memcpy(expected+dest,data,2*n);memset(written+dest,1,2*n);words+=n;
   }
   unsigned buttons=0;
   if(i>=34&&i<39)buttons=1;else if(i>=40&&i<45)buttons=4;else if(i>=46&&i<51)buttons=8;else if(i>=52&&i<55)buttons=0x48;
   assert(complete(f,buttons));
   assert(f->vdp.dma_words_68k==dma+5120u+words);
   assert(!memcmp(sat,f->vdp.vram+0xb800,satbytes));
   assert(!memcmp(raster,f->vdp.vram+0x20,sizeof raster));bytes+=sizeof raster;
   for(unsigned j=0;j<65536;j++)if(written[j]){assert(expected[j]==f->vdp.vram[j]);bytes++;}
   if(w(f->ram+0xe30)!=prior_scroll)rotations++;
   assert(!f->unknown_io&&!f->z80.fault&&!f->held&&w(f->ram+2)==0);
   assert(w(f->ram+0x108e)==(i<32?32-i:0));
   n++;
  }
  printf("CHAR %u: %u completed ticks x=%x y=%x heading=%u original_tick=%u scroll=%u animation=%u timer=%u\n",ch,n,w(f->ram+0xdfa),w(f->ram+0xdfc),w(f->ram+0xe12),w(f->ram+0xee0),w(f->ram+0xe30),w(f->ram+0x3d0e),w(f->ram+0x108e));total+=n;bzt_frontend_close(f);free(f);
 }
 assert(total==320);printf("PASS %u recurring ticks, %u changed scroll values, %u DMA payload bytes compared\n",total,rotations,bytes);return 0;}
