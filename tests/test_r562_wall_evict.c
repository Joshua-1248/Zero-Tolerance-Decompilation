#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_wall_queue_r561.h"
int main(int argc,char **argv){assert(argc==2);BZTFrontend*f=cold(argv[1],0);complete(f,0);uint8_t *ram=malloc(65536),*before=malloc(65536);assert(ram&&before);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;unsigned releases=0,discarded=0;
 for(unsigned slot=0;slot<30;slot++)for(unsigned k=0;k<8;k++)for(unsigned mode=0;mode<4;mode++){
  memcpy(ram,f->ram,65536);unsigned cell=32*10+8+slot%10,newcell=32*18+5,packed,meta;assert(!bzt_july_window_cell(ram,cell,&packed,&meta));uint32_t a=BZT_R561_WALL_MAP+cell,q=BZT_R561_WALL_QUEUE+8*slot;
  unsigned age=mode&1?3:0,base=(mode==0||mode==3)?0x149f8u:0x14a00u;unsigned old=f->rom[base+k];
  WR8(&c,0xff5da2,slot);WR32(&c,q,a);WR8(&c,q+4,age);WR8(&c,q+5,17);WR8(&c,q+6,cell%32);WR8(&c,q+7,cell/32);WR8(&c,a,old);ram[packed]=old;WR8(&c,BZT_R561_WALL_MAP+newcell,f->rom[0x149f0+k]);
  BZTWallPlan561 p;assert(bzt_r562_wall_enqueue_publish(&c,newcell,&p)==1);unsigned match=mode<2;assert(p.count==match);assert(RD8(&c,a)==(match?f->rom[0x14a08+k]:old)&&ram[packed]==RD8(&c,a));
  assert(RD32(&c,q)==BZT_R561_WALL_MAP+newcell&&!RD8(&c,q+4)&&!RD8(&c,q+5)&&RD8(&c,q+6)==newcell%32&&RD8(&c,q+7)==newcell/32&&RD8(&c,0xff5da2)==(slot+1)%30);
  if(match){BZTWallRelease561 r=bzt_r561_wall_release(&c,k,cell%32,cell/32);assert(p.change[0].spawn&&p.change[0].address==a&&p.change[0].old_tile==old&&p.change[0].new_tile==f->rom[0x14a08+k]&&p.change[0].release.d0==r.d0&&p.change[0].release.d1==r.d1&&p.change[0].release.d3==r.d3&&p.change[0].release.d4==r.d4&&p.change[0].release.descriptor==r.descriptor);releases++;}else discarded++;
 }
 memcpy(ram,f->ram,65536);WR8(&c,0xff5da2,0);WR8(&c,BZT_R561_WALL_QUEUE+4,1);WR32(&c,BZT_R561_WALL_QUEUE,0x123456);WR8(&c,BZT_R561_WALL_MAP+100,0xec);memcpy(before,ram,65536);BZTWallPlan561 p;assert(bzt_r562_wall_enqueue_publish(&c,100,&p)==-2&&!memcmp(before,ram,65536));
 assert(releases==480&&discarded==480);printf("PASS 960 occupied-slot fixtures: %u early releases, %u unmatched overwritten records, ordered persistent update, circular index and invalid pointer guard\n",releases,discarded);free(ram);free(before);close_f(f);return 0;}
