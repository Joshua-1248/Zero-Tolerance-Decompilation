#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_player_r539.h"
static unsigned shape(BZTFrontend*f){ZTMapCollisionR11 map={f->ram+0xa5fa,1024,f->ram+0xa4ea,f->rom+0xec6c};uint8_t s=0;assert(!zt_map_probe_r11(&map,w(f->ram+0xdfa),w(f->ram+0xdfc),&s));return s;}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned solid=0;
 for(unsigned ch=0;ch<5;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);f->cheats.no_clip=1;
  unsigned count=0;for(unsigned i=0;i<120;i++){
   unsigned n=f->gameplay_ticks;step(f,1);for(unsigned j=0;j<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);j++)step(f,0);
   assert(bzt_frontend_can_resume(f)&&f->gameplay_ticks==n+1);assert(w(f->ram+0xdfa)>=0x100&&w(f->ram+0xdfa)<=0x1eff&&w(f->ram+0xdfc)>=0x100&&w(f->ram+0xdfc)<=0x1eff);
   count+=shape(f)!=0;
  }
  assert(count&&shape(f)==0);unsigned x=w(f->ram+0xdfa),y=w(f->ram+0xdfc);
  f->cheats.no_clip=0;for(unsigned i=0;i<20;i++)complete(f,0);assert(shape(f)==0);
  printf("CHAR %u 120 ticks, solid ticks %u, final position %u,%u, normal collision resumed\n",ch,count,x,y);solid+=count;close_f(f);
  f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<120;i++){complete(f,1);assert(shape(f)==0);}assert(w(f->ram+0xdfa)!=x||w(f->ram+0xdfc)!=y);close_f(f);
 }printf("solid total %u\n",solid);assert(solid);for(int x=-32768;x<=32767;x++)assert(zt_r245_bound_coordinate(x)==(x<256?256:x>7935?7935:x));puts("PASS 65536 shared coordinate bounds");return 0;}
