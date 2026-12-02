#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include <unistd.h>
static void equal(const BZTFrontend*f,const BZTFrontend*s){assert(bzt_frontend_can_resume(f)&&f->gameplay_ticks==s->gameplay_ticks&&!memcmp(f->ram,s->ram,sizeof f->ram)&&!memcmp(f->zram,s->zram,sizeof f->zram)&&!memcmp(f->vdp.vram,s->vdp.vram,sizeof f->vdp.vram));assert(!f->held&&!f->reset&&!f->unknown_io&&!f->error&&!f->z80.fault&&!f->vdp.dma_68k_pending&&!f->vdp.dma_fill_active&&!f->audio.ev_n);}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);char path[128];snprintf(path,sizeof path,"/tmp/bzt-r560-%ld.dat",(long)getpid());
 for(unsigned ch=0;ch<5;ch++){
 BZTFrontend*s=cold(argv[1],ch);complete(s,0);for(unsigned i=0;i<32;i++)complete(s,0);assert(!bzt_frontend_quicksave(s,path));
 BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,argv[1],0));assert(f->phase==BZT_MENU_FADE);assert(!bzt_frontend_quickload(f,path));equal(f,s);complete(f,0);close_f(f);
 f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,argv[1],0));wait(f,BZT_MENU_READY);step(f,0);step(f,128);assert(f->phase==BZT_CHARACTER_FADE);assert(!bzt_frontend_quickload(f,path));equal(f,s);close_f(f);
 f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,argv[1],0));wait(f,BZT_MENU_READY);step(f,0);step(f,128);wait(f,BZT_CHARACTER_READY);assert(!bzt_frontend_quickload(f,path));equal(f,s);close_f(f);
 f=cold(argv[1],ch);assert(f->phase==BZT_GAME_FIRST_VBLANK_WAIT);assert(bzt_frontend_quicksave(f,path)<0);assert(!bzt_frontend_quickload(f,path));equal(f,s);
 /* Genuine gameplay reaches at least one suspended frame while turning. */
 unsigned suspended=0;for(unsigned i=0;i<64&&!suspended;i++){step(f,4);if(f->phase==BZT_GAME_FRAME_RENDER_WAIT||f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT)suspended=1;}assert(suspended);assert(bzt_frontend_quicksave(f,path)<0);assert(!bzt_frontend_quickload(f,path));equal(f,s);
 /* A discarded incomplete frame may have pending hardware transactions.
  * Detached fault-injection fixture; the saved state itself remains genuine. */
 f->phase=BZT_GAME_FRAME_RENDER_WAIT;f->vdp.dma_68k_pending=1;f->vdp.dma_fill_active=1;f->held=1;f->unknown_io=1;f->z80.fault=1;f->ram[0xdfa]^=0xff;assert(!bzt_frontend_quickload(f,path));equal(f,s);complete(f,0);
 f->phase=BZT_GAME_BOUNDARY;f->next_pc=0x14ae6;assert(!bzt_frontend_quickload(f,path));equal(f,s);complete(f,0);close_f(f);close_f(s);unlink(path);
 printf("PASS char %u: menu fade, character fade/ready, initial and live VBlank waits, pending DMA fixture, unsupported boundary; restored state and resumed gameplay\n",ch);
 }return 0;}
