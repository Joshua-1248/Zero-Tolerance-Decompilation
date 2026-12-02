/* Reuse the unchanged original starting-state harness without repeating its
 * historical guard tests. The impact record is created on detached RAM. */
#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_actor_pool_r552.h"
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 for(unsigned ch=0;ch<3;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned j=0;j<32;j++)complete(f,0);
  uint8_t *ram=malloc(65536);assert(ram);memcpy(ram,f->ram,65536);
  ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;
  ZTMapCollisionR11 map={ram+0xa5fa,1024,ram+0xa4ea,f->rom+0xec6c};BZTImpactTrace552 t;
  assert(bzt_r552_trace(&map,(int16_t)RD16(&c,0xff0dfa),(int16_t)RD16(&c,0xff0dfc),(int16_t)RD16(&c,0xff0e0e),(int16_t)RD16(&c,0xff0e10),&t)==1);
  uint32_t a=0;assert(bzt_r552_impact_record(&c,t.x,t.y,&a)==1&&RD16(&c,a+0x24)==(unsigned)t.x&&RD16(&c,a+0x26)==(unsigned)t.y);
  unsigned old_h=RD16(&c,a+0x28);for(unsigned j=0;j<4;j++)assert(bzt_r552_impact_update(&c,a)==(j<3));
  assert(RD16(&c,a+0x28)==((old_h+6)&65535u)&&!RD16(&c,BZT_R552_COUNT)&&!RD32(&c,BZT_R552_HEAD));
  assert(!w(f->ram+0x283a)&&w(f->ram+0x1062)==0x600);
  printf("PASS original-map char=%u trace step=%u last-clear=(%04x,%04x) hit=(%04x,%04x), detached impact lifecycle\n",ch,t.step,t.x,t.y,t.hit_x,t.hit_y);
  free(ram);close_f(f);
 }
 return 0;
}
