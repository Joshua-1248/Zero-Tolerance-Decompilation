#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_wall_spawn_r563.h"
int main(int argc,char**argv){assert(argc==2);BZTFrontend*f=cold(argv[1],0);complete(f,0);uint8_t *ram=malloc(65536),*before=malloc(65536);assert(ram&&before);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;unsigned pairs=0,far=0;
 for(unsigned k=0;k<8;k++)for(unsigned y=8;y<25;y+=3)for(unsigned x=8;x<25;x+=3){
  memcpy(ram,f->ram,65536);WR16(&c,0xff0dfa,x*256+128);WR16(&c,0xff0dfc,y*256+128);WR16(&c,0xffac5c,0);BZTWallRelease561 r=bzt_r561_wall_release(&c,k,x,y);BZTWallSpawn563 p;
  assert(bzt_r563_wall_spawn_pair(&c,&r,&p)==1);assert(p.distance<2048&&p.finalize==0x293de&&RD16(&c,BZT_R552_COUNT)==2&&bzt_r552_pool_valid(&c));
  unsigned d=k<4?0xa628:0xa64e;assert(RD32(&c,0xffaa44)==d);
  for(unsigned i=0;i<2;i++){uint32_t a=p.actor[i];assert(a==BZT_R552_POOL+i*BZT_R552_STRIDE);assert(RD16(&c,a+4)==0xdd);assert(RD32(&c,a+0x16)==(k<4?0x15624u:0x16194u));assert(RD32(&c,a+0x12)==(k<4?0x15962u:0x164d8u));assert(RD32(&c,a+0x0a)==(k<4?0x15cfau:0x1686eu));assert(RD32(&c,a+0x1a)==0x1d7ce);assert(RD32(&c,a+6)==0xff11e2);assert(!RD8(&c,a+0x23)&&RD8(&c,a+0x38)==205&&RD8(&c,a+0x39)==20&&!RD8(&c,a+0x45));assert(RD16(&c,a+0x24)==(i?r.d3:r.d0)&&RD16(&c,a+0x26)==(i?r.d4:r.d1)&&RD16(&c,a+0x28)==0xffe0);assert(RD16(&c,a+0x3c)==x*256+(i?0u:256u)&&RD16(&c,a+0x3e)==y*256+(i?256u:0u));assert(RD16(&c,a+0x3a)==600&&RD32(&c,a+0x46)==(k<4?0x164820u:0x1848e2u)&&RD8(&c,a+0x4a)==(k<4?0x29:0x2a)&&RD8(&c,a+0x4b)==(k<4?0x2c:0x6c));assert(p.sound[i]==(k<4?0:0x39));}
  pairs++;
  memcpy(ram,f->ram,65536);WR16(&c,0xff0dfa,0);WR16(&c,0xff0dfc,0);memcpy(before,ram,65536);assert(!bzt_r563_wall_spawn_pair(&c,&r,&p)&&p.distance>=2048&&!memcmp(ram,before,65536));assert(p.distant_address==((0xffa5fau+(int16_t)(uint16_t)(r.d1*32u+r.d0))&0xffffffu)&&p.distant_tile==r.d2);far++;
 }
 memcpy(ram,f->ram,65536);BZTWallRelease561 r=bzt_r561_wall_release(&c,0,10,10);WR16(&c,0xff0dfa,r.d0);WR16(&c,0xff0dfc,r.d1);BZTWallSpawn563 p;WR16(&c,0xff0dfa,r.d0-2047);assert(bzt_r563_wall_spawn_plan(&c,&r,&p)==1&&p.distance==2047);WR16(&c,0xff0dfa,r.d0-2048);assert(!bzt_r563_wall_spawn_plan(&c,&r,&p)&&p.distance==2048);
 WR16(&c,0xff0dfa,r.d0);WR16(&c,0xffac5c,1);memcpy(before,ram,65536);assert(bzt_r563_wall_spawn_pair(&c,&r,&p)==-2&&!memcmp(ram,before,65536));WR16(&c,0xffac5c,0);WR16(&c,0xff2c5c,1);memcpy(before,ram,65536);assert(bzt_r563_wall_spawn_pair(&c,&r,&p)==-2&&!memcmp(ram,before,65536));WR16(&c,0xff2c5c,0);
 for(unsigned i=0;i<63;i++){uint32_t a;assert(bzt_r552_actor_allocate(&c,&a)==1);}memcpy(before,ram,65536);assert(bzt_r563_wall_spawn_pair(&c,&r,&p)==-2&&!memcmp(ram,before,65536));
 printf("PASS %u near enemy-pair fixtures (%u records), %u far branch plans, exact 2047/2048 split, linked/optional/full-pool guards\n",pairs,pairs*2,far);free(ram);free(before);close_f(f);return 0;}
