#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_mixed_scheduler_r566.h"
int main(int argc,char**argv){assert(argc==2);BZTFrontend*f=cold(argv[1],0);complete(f,0);uint8_t*ram=malloc(65536),*before=malloc(65536),*copy=malloc(65536);assert(ram&&before&&copy);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;unsigned cases=0,normal_ticks=0,blocked=0,expired=0;
 for(unsigned k=0;k<8;k++)for(unsigned slot=0;slot<30;slot++){
  memcpy(ram,f->ram,65536);unsigned x=10,y=10,cell=32*y+x,packed,meta;assert(!bzt_july_window_cell(ram,cell,&packed,&meta));WR16(&c,0xff0dfa,x*256+128);WR16(&c,0xff0dfc,y*256+128);WR16(&c,0xffac5c,0);WR8(&c,0xff5da2,slot);WR8(&c,BZT_R561_WALL_MAP+cell,f->rom[0x149f0+k]);ram[packed]=f->rom[0x149f0+k];assert(bzt_r561_wall_enqueue(&c,cell)==1);
  BZTWallPlan561 p;for(unsigned t=1;t<=24;t++)assert(!bzt_r562_wall_tick_publish(&c,&p));assert(p.count==1&&p.change[0].spawn);BZTWallSpawn563 s;assert(bzt_r563_wall_spawn_pair(&c,&p.change[0].release,&s)==1);
  /* Isolate movement to a clear local map fixture after verifying the real
   * persistent wall changes and spawn descriptors. */
  memset(ram+0xa5fa,0,1024);WR8(&c,0xffa4ea,0);WR16(&c,0xff0e0e,0);WR16(&c,0xff0e10,0);WR16(&c,0xff0ee0,1);WR8(&c,s.actor[0]+0x50,0);WR8(&c,s.actor[1]+0x50,0);
  uint32_t impact,pc=0;assert(bzt_r552_impact_record(&c,2700,2700,&impact)==1);assert(!bzt_r566_mixed_scheduler(&c,&pc)&&!pc);assert(RD8(&c,s.actor[0]+0x38)==0&&RD8(&c,s.actor[1]+0x38)==0&&RD8(&c,impact+0x38)==2);
  unsigned moved=0;for(unsigned tick=0;tick<40;tick++){
   memcpy(before,ram,65536);ZTCpu ref=c;ref.ram=copy;memcpy(copy,ram,65536);uint32_t rpc;int rc=bzt_r566_mixed_scheduler(&c,&pc);assert(rc==bzt_r566_mixed_scheduler(&ref,&rpc)&&pc==rpc&&!memcmp(ram,copy,65536));
   if(rc){assert(rc==-2&&pc&&!memcmp(before,ram,65536));blocked++;break;}
   assert(!pc&&bzt_r552_pool_valid(&c));normal_ticks++;for(unsigned i=0;i<2;i++){uint32_t a=s.actor[i];assert(RD16(&c,a+0x2a)==zt_sprite_r548_w(before,(a+0x24)&65535));assert(RD16(&c,a+0x2c)==zt_sprite_r548_w(before,(a+0x26)&65535));if(RD16(&c,a+0x24)!=RD16(&c,a+0x2a)||RD16(&c,a+0x26)!=RD16(&c,a+0x2c))moved++;}
  }
  assert(moved&&RD16(&c,BZT_R552_COUNT)==2&&!RD16(&c,impact+4));expired++;cases++;
 }
 assert(blocked==cases);printf("PASS %u detached wall-to-mixed-scheduler cases, %u normal post-initialization ticks, %u impact expirations, %u deterministic transactional attack/AI stops\n",cases,normal_ticks,expired,blocked);free(copy);free(before);free(ram);close_f(f);return 0;}
