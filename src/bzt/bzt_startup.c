#include "bzt_startup.h"
#include "boot_stage2.h"
#define RAM 0xff0000u
#define CTRL 0xc00004u
#define DATA 0xc00000u
static int valid(const ZTBus *b){return b&&b->read8&&b->read16&&b->read32&&b->write8&&b->write16&&b->write32&&b->set_sr;}
static int profile_ok(const BZTProfile*p){return p&&p==bzt_profile(p->revision);}
/* $BF2..$C05: MOVE.L SP,D0 / SUB.L A0,D0 / LSR.W #2,D0 /
 * SUBQ.W #1,D0 / CLR.L (A0)+ / DBF. A7 now wraps at 0, unlike retail. */
int bzt_clear_ram(const ZTBus*b,uint32_t sp,unsigned*longs){
 if(!b||!b->write32||!longs)return -1;
 uint32_t end=sp&0xffffffu;
 if(end<RAM+0x1cu||end>0xfffffcu||((end-(RAM+0x18u))&3u))return -1;
 unsigned n=(end-(RAM+0x18u))/4u;
 for(unsigned i=0;i<n;i++)b->write32(b->context,RAM+0x18u+i*4u,0);
 *longs=n;return 0;
}
static int request_z80(const ZTBus*b,unsigned limit){
 b->write16(b->context,0xa11100u,0x100u);
 for(unsigned i=0;i<limit;i++)if(!(b->read8(b->context,0xa11100u)&1u))return 0;
 return -2;
}
static void stack_call(const ZTBus*b,uint32_t ret){b->write32(b->context,0xfffffcu,ret);}
static int stack_return(const ZTBus*b,uint32_t ret){return b->read32(b->context,0xfffffcu)==ret?0:-4;}
static int vdp_init(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b){
 uint16_t w[19];uint32_t mode=p->revision==BZT_PROTOTYPE_3M?0xff2c66u:0xff2bdcu;
 if(bzt_read_vdp_table(p,r,n,b->read16(b->context,mode)==0x2100u,w))return -1;
 for(unsigned i=0;i<19;i++)b->write16(b->context,CTRL,w[i]);
 b->write32(b->context,CTRL,0x78000002u);b->write32(b->context,DATA,0);b->write32(b->context,DATA,0);
 b->write32(b->context,CTRL,0x7c000002u);b->write32(b->context,DATA,0);
 b->write32(b->context,CTRL,0x40000010u);b->write32(b->context,DATA,0);return 0;
}
/* $1FF82 / $1A2F8: linked-controller state initialization. The first call
 * requests the bus; the tail releases it. Both relocated bodies have the
 * same instructions except for the A6-relative data and call addresses. */
static int link_init(const BZTProfile*p,const ZTBus*b,unsigned limit,uint32_t entry){
 uint32_t base=p->revision==BZT_PROTOTYPE_3M?0xff2c62u:0xff2bd8u;
 b->write32(b->context,0xfffff8u,entry+6u);
 if(request_z80(b,limit))return -2;
 if(b->read32(b->context,0xfffff8u)!=entry+6u)return -4;
 for(unsigned i=6;i<=12;i+=2)b->write16(b->context,base+i,0);
 b->write16(b->context,base,0x8000u);b->write16(b->context,base+2u,0);b->write16(b->context,base+4u,0x2500u);
 b->set_sr(b->context,0x2500u);b->write16(b->context,CTRL,0x8b00u);
 b->write8(b->context,0xa1000bu,0x20u);
 b->write8(b->context,0xa10005u,(uint8_t)(b->read8(b->context,0xa10005u)|0x20u));
 b->write32(b->context,0xfffff8u,entry+0x48u);
 b->write16(b->context,0xa11100u,0);
 if(b->read32(b->context,0xfffff8u)!=entry+0x48u)return -4;
 return 0;
}
int bzt_startup_stage2(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,unsigned limit,BZTStartupResult*out){
 if(!profile_ok(p)||!r||n!=p->size||!valid(b)||!limit||!out)return -1;
 BZTStartupResult s={0};s.next_pc=0x690u;
 s.link_entry=p->revision==BZT_PROTOTYPE_3M?0x1ff82u:0x1a2f8u;
 s.sound_entry=p->revision==BZT_PROTOTYPE_3M?0x7ac28u:0x6466au;
 *out=s;b->set_sr(b->context,0x2700u);
 if(!b->read16(b->context,RAM+4u)){
  unsigned count;stack_call(b,0x6acu);if(bzt_clear_ram(b,0xfffffffcu,&count)||stack_return(b,0x6acu))return -4;
  b->write16(b->context,RAM+4u,0xffffu);b->write32(b->context,RAM+0xau,0x5f5f5f5fu);b->write32(b->context,RAM+0xeu,0x5f5f5f5fu);
  b->write8(b->context,RAM+0x12u,0x5fu);b->write8(b->context,RAM+0x13u,0);b->write16(b->context,RAM+0x14u,15u);b->write16(b->context,RAM+0x16u,0);s.cold_clear=1;
 }
 s.next_pc=0x976u;*out=s;
 b->write16(b->context,CTRL,0x8f02u);b->write16(b->context,0xa11100u,0x100u);b->write16(b->context,0xa11200u,0x100u);
 unsigned i;for(i=0;i<limit;i++)if(!(b->read8(b->context,0xa11100u)&1u))break;if(i==limit)return -2;
 b->write8(b->context,0xa10009u,0x40u);b->write8(b->context,0xa1000bu,0x40u);b->write8(b->context,0xa1000du,0x40u);
 stack_call(b,0x9c0u);if(bzt_clear_ram(b,0xfffffffcu,&s.setup_clear_longs)||stack_return(b,0x9c0u))return -4;
 /* Identical entire seed routine, retail $A3C -> BZT $A26. */
 stack_call(b,0x9c4u);s.rng_seed=zt_probe_a3c(b);if(stack_return(b,0x9c4u))return -4;
 b->write32(b->context,CTRL,0xc0000000u);for(i=0;i<32;i++)b->write32(b->context,DATA,0);
 b->write32(b->context,CTRL,0x40000000u);for(i=0;i<16384;i++)b->write32(b->context,DATA,0);
 for(i=0;i<limit;i++)if(!(b->read16(b->context,CTRL)&2u))break;
 if(i==limit)return -3;
 ZTControllerResult pad;stack_call(b,0xa0au);if(bzt_controller_probe(b,&pad)||stack_return(b,0xa0au))return -4;
 s.controller_kind=pad.decoded_nibble;
 stack_call(b,0xa0eu);if(vdp_init(p,r,n,b)||stack_return(b,0xa0eu))return -4;
 b->write16(b->context,RAM+2u,0);
 stack_call(b,0xa18u);int rc=link_init(p,b,limit,s.link_entry);if(rc)return rc;if(stack_return(b,0xa18u))return -4;
 b->set_sr(b->context,0x2500u);s.next_pc=0xa1cu;*out=s;return 0;
}
static void inc16(const ZTBus*b,uint32_t a){b->write16(b->context,a,(uint16_t)(b->read16(b->context,a)+1u));}
int bzt_vblank_prefix(const BZTProfile*p,const ZTBus*b,int*enabled){
 if(!profile_ok(p)||!b||!b->read8||!b->read16||!b->write8||!b->write16||!enabled)return -1;
 uint32_t clock=p->revision==BZT_PROTOTYPE_3M?0xff0e4au:0xff0e44u;
 uint32_t frame=p->revision==BZT_PROTOTYPE_3M?0xff2c60u:0xff2bd6u;
 uint32_t countdown=p->revision==BZT_PROTOTYPE_3M?0xff2a62u:0xff29d8u;
 if(!b->read16(b->context,0xff06d6u))for(unsigned i=0;i<4;i++){
  uint8_t v=(uint8_t)(b->read8(b->context,clock+i)+1u);b->write8(b->context,clock+i,v);
  if(i==3||v!=60u)break;
  b->write8(b->context,clock+i,0);
 }
 inc16(b,RAM);inc16(b,frame);b->write16(b->context,0xff08ceu,(uint16_t)(b->read16(b->context,0xff08ceu)-1u));
 uint16_t count=b->read16(b->context,countdown);if(count)b->write16(b->context,countdown,(uint16_t)(count-1u));
 *enabled=b->read16(b->context,RAM+2u)!=0;return 0;
}

int bzt_startup_to_frontend(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,unsigned limit,BZTSoundWait wait,BZTStartupResult*boot,BZTSoundInitResult*sound){
 if(!wait||!sound||!boot)return -1;
 int rc=bzt_startup_stage2(p,r,n,b,limit,boot);if(rc)return rc;
 rc=bzt_sound_init(p,r,n,b,0x2500u,limit,wait,sound);if(rc)return rc;
 /* $A22 BRA.W $DAE, no frontend instructions executed. */
 boot->next_pc=0xdaeu;return 0;
}
