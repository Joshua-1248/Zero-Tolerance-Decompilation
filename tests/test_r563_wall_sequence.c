#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_wall_enemy_init_r563.h"
int main(int argc,char**argv){assert(argc==2);BZTFrontend*f=cold(argv[1],0);complete(f,0);uint8_t *ram=malloc(65536);assert(ram);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;unsigned transitions=0,actors=0;
 for(unsigned k=0;k<8;k++)for(unsigned slot=0;slot<30;slot++){
  memcpy(ram,f->ram,65536);unsigned x=10,y=10,cell=32*y+x,packed,meta;assert(!bzt_july_window_cell(ram,cell,&packed,&meta));WR16(&c,0xff0dfa,x*256+128);WR16(&c,0xff0dfc,y*256+128);WR16(&c,0xffac5c,0);WR8(&c,0xff5da2,slot);WR8(&c,BZT_R561_WALL_MAP+cell,f->rom[0x149f0+k]);ram[packed]=f->rom[0x149f0+k];assert(bzt_r561_wall_enqueue(&c,cell)==1);
  BZTWallPlan561 p;for(unsigned t=1;t<=24;t++){assert(!bzt_r562_wall_tick_publish(&c,&p));assert(p.count==(t%8==0));transitions+=p.count;}
  assert(p.count==1&&p.change[0].spawn&&ram[packed]==f->rom[0x14a08+k]);BZTWallSpawn563 s;assert(bzt_r563_wall_spawn_pair(&c,&p.change[0].release,&s)==1);
  /* The unused role bytes can be recycled garbage. Set both to zero to
   * test an empty fresh pool; alternate fixture tests nonzero roles below. */
  WR8(&c,s.actor[0]+0x50,0);WR8(&c,s.actor[1]+0x50,0);
  for(unsigned i=0;i<2;i++){uint32_t a=s.actor[i];assert(!bzt_r563_wall_enemy_initial_update(&c,a));assert(!RD8(&c,a+0x38)&&!RD8(&c,a+0x23));if(k<4)assert(RD8(&c,a+0x50)==i+1);else assert(RD8(&c,a+0x50)==255&&RD8(&c,a+0x51)==6&&!RD16(&c,a+0x54));assert(bzt_r563_wall_enemy_initial_update(&c,a)==-1);actors++;}
 }
 /* Role 3 path: first-kind other actors with roles 1 and 2, with role 1
  * more numerous, and no role 3. */
 memcpy(ram,f->ram,65536);WR16(&c,0xff0dfa,10*256);WR16(&c,0xff0dfc,10*256);WR16(&c,0xffac5c,0);BZTWallRelease561 r=bzt_r561_wall_release(&c,0,10,10);BZTWallSpawn563 p[3];for(unsigned i=0;i<3;i++)assert(bzt_r563_wall_spawn_pair(&c,&r,&p[i])==1);
 WR8(&c,p[0].actor[0]+0x50,1);WR8(&c,p[0].actor[1]+0x50,1);WR8(&c,p[1].actor[0]+0x50,2);WR8(&c,p[1].actor[1]+0x50,0);WR8(&c,p[2].actor[0]+0x50,0);WR8(&c,p[2].actor[1]+0x50,0);assert(!bzt_r563_wall_enemy_initial_update(&c,p[2].actor[0])&&RD8(&c,p[2].actor[0]+0x50)==3);
 printf("PASS 240 detached wall-to-pair sequences, %u persistent transitions, %u first-due enemy initializations; all three role branches\n",transitions,actors);free(ram);close_f(f);return 0;}
