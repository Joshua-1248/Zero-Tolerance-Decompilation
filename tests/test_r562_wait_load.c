#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include <unistd.h>
int main(int argc,char**argv){assert(argc==2);char path[128];snprintf(path,sizeof path,"/tmp/bzt-r562-%ld.dat",(long)getpid());unsigned spans=0,maps=0;
 for(unsigned ch=0;ch<5;ch++){BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);assert(!bzt_frontend_quicksave(f,path));uint8_t saved[65536];memcpy(saved,f->ram,sizeof saved);unsigned tick=f->gameplay_ticks;
 f->cheats.infinite_ammo=1;f->cheats.infinite_items=1;f->cheats.no_clip=1;assert(!bzt_frontend_quickload(f,path)&&!memcmp(saved,f->ram,sizeof saved)&&f->gameplay_ticks==tick&&f->cheats.infinite_ammo&&f->cheats.infinite_items&&f->cheats.no_clip);f->cheats=(ZTR165Cheats){0};
 for(unsigned i=0;i<100;i++){unsigned n=f->gameplay_ticks;step(f,i<50?4:8);if(f->phase==BZT_GAME_FRAME_RENDER_WAIT){assert(f->next_pc==0xd52e&&f->gameplay_ticks==n);spans++;step(f,0);}else if(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT){assert(f->next_pc==0xf282&&f->gameplay_ticks==n);maps++;step(f,0);}assert(bzt_frontend_can_resume(f)&&f->gameplay_ticks==n+1);}
 close_f(f);unlink(path);}
 assert(spans);printf("PASS 5 checkpoint restores across changed cheat settings, 500 turning ticks, %u $D52E and %u $F282 waits resumed to $13E0\n",spans,maps);return 0;}
