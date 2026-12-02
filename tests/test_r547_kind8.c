#include "bzt/bzt_frontend_runtime.h"
#include "bzt/bzt_weapon_r546.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return (unsigned)p[0]*256u+p[1];}
static unsigned l(const uint8_t*p){return (w(p)<<16)|w(p+2);}
static void step(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)step(f,0);assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);step(f,0);step(f,128);wait(f,BZT_CHARACTER_READY);step(f,0);for(unsigned i=0;i<ch;i++){step(f,1);wait(f,BZT_CHARACTER_READY);step(f,0);}assert(f->selection==ch);step(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static void complete(BZTFrontend*f,unsigned b){unsigned n=f->gameplay_ticks;step(f,b);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)step(f,0);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1)fprintf(stderr,"STOP tick=%u buttons=$%x PC=$%x phase=%d kind=%u attack=%u timer=%u ammo=%u queue=%u texttimer=%u\n",n,b,f->next_pc,f->phase,f->ram[0x1086],w(f->ram+0x1090),w(f->ram+0x108e),w(f->ram+0x1062),w(f->ram+0x910),w(f->ram+0x912));assert(f->next_pc==0x13e0&&f->gameplay_ticks==n+1&&!f->unknown_io&&!f->z80.fault);}
static void close_f(BZTFrontend*f){bzt_frontend_close(f);free(f);}
static void putw(uint8_t*p,unsigned v){p[0]=v>>8;p[1]=v;}
static void putl(uint8_t*p,unsigned v){putw(p,v>>16);putw(p+2,v);}
typedef struct {unsigned sound, writes, last;} Trace;
static int sound(void*o,unsigned id){Trace*t=o;t->sound=id;return 0;}
static void write16(void*o,uint32_t a,uint16_t v){Trace*t=o;(void)a;t->writes++;t->last=v;}
static void write32(void*o,uint32_t a,uint32_t v){Trace*t=o;(void)a;t->writes++;t->last=v;}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 for(unsigned ch=0;ch<3;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);assert(f->ram[0x1086]==8);
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=f->size;uint32_t pc=0x14620;assert(bzt_r547_kind8_clear(&c,&pc)==-2&&pc==0x141ec);assert(w(f->ram+0x1062)==0x600);
  unsigned n=f->gameplay_ticks;step(f,16);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)step(f,0);assert(f->next_pc==0x141ec&&f->gameplay_ticks==n&&w(f->ram+0x1062)==0x600&&!w(f->ram+0x1090));
  printf("CHAR %u: live original starting shot guarded at impact callback $141EC, ammo intact\n",ch);close_f(f);
 }
 BZTFrontend*f=cold(argv[1],0);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
 uint8_t *ram=calloc(65536,1);assert(ram);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;
 Trace t={0};ZTBus bus={0};bus.context=&t;bus.write16=write16;bus.write32=write32;
 putl(ram+0x104e,0xffa5fa);putl(ram+0xe20,0xffa80a);putw(ram+0xdfa,0x1080);putw(ram+0xdfc,0x1080);putw(ram+0xe0e,256);putw(ram+0xe10,0);
 ram[0x1086]=8;ram[0x1087]=255;ram[0x1085]=1;putw(ram+0x1060,8);putw(ram+0x1062,0x600);ram[0x2e]=16;
 /* The fixture intentionally replaces the world with open cells. It is
  * a native leaf test with the authentic ROM tables, not a retail trace. */
 putl(ram+0x3e,0xff0044);putw(ram+0x42,1);uint32_t pc=0x12904;int immediate=0;
 assert(!bzt_r546_weapon(&c,&bus,&pc,&immediate,sound,&t)&&pc==0xf88e&&!immediate);
 assert(t.sound==0x1d&&w(ram+0x1062)==0x500&&w(ram+0x1090)==2&&w(ram+0x44)==0xd9u+f->rom[0x13f31]);
 assert(w(ram+0x4c)==w(ram+0x44)-9&&w(ram+0x50)==0xa4fb&&w(ram+0x52)==0x113);
 for(unsigned i=2;i<=4;i++){ram[0x32]=16;putl(ram+0x3e,0xff0044);putw(ram+0x42,1);pc=0x12904;assert(!bzt_r546_weapon(&c,&bus,&pc,&immediate,sound,&t));assert(w(ram+0x1090)==(i==4?0:i+1));assert(w(ram+0x1062)==0x500);}
 assert(l(ram+0xe3a)==0x100);puts("PASS kind-8 clear-world fixture: four recoil poses, flash -9, sound, debit, held fire");
 /* Guard each unsupported side effect before committing a shot. */
 ram[0x32]=0;unsigned writes=t.writes;putw(ram+0x283a,1);pc=0x12904;assert(bzt_r546_weapon(&c,&bus,&pc,&immediate,sound,&t)==-2&&pc==0x1e91e);assert(w(ram+0x1062)==0x500&&t.writes==writes&&!w(ram+0x1090));putw(ram+0x283a,0);
 ram[0xa5fa+16*32+17]=0xec;pc=0x12904;assert(bzt_r546_weapon(&c,&bus,&pc,&immediate,sound,&t)==-2&&pc==0x14a10);assert(t.writes==writes&&w(ram+0x1062)==0x500);ram[0xa5fa+16*32+17]=0;
 unsigned prop=0;while(prop<256&&f->rom[0xec6c+prop]!=1)prop++;assert(prop<256);ram[0xa4ea+1]=prop;ram[0xa5fa+16*32+18]=1;pc=0x12904;assert(bzt_r546_weapon(&c,&bus,&pc,&immediate,sound,&t)==-2&&pc==0x141ec);assert(t.writes==writes&&w(ram+0x1062)==0x500);puts("PASS actor, breakable tile and projectile impact guards leave ammo unchanged");
 /* Boundary values around the ROM's BLS: $100 clears; $101 subtracts. */
 for(unsigned kind=8;kind<=12;kind+=4){for(unsigned amount=0;amount<=0x101;amount++){
  memset(ram,0,65536);ram[0x1085]=1;putw(ram+0x1060,kind);putw(ram+0x1062,amount);assert(!bzt_r546_debit(&c,&bus));assert(w(ram+0x1060)==(amount<=0x100?0:kind));assert(w(ram+0x1062)==(amount<=0x100?0:amount-0x100));assert(l(ram+0xe3a)==(amount<=0x100?0x200:0x100));
 }}
 puts("PASS 516 exact depletion-boundary cases across kinds 8 and 12");
 free(ram);close_f(f);
 /* Genuine directional side swings on the original starting map. */
 for(unsigned dir=0;dir<2;dir++){
  f=cold(argv[1],3);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
  complete(f,16|2|(dir==0?8:0));assert(w(f->ram+0x1092)==dir&&w(f->ram+0x1090)==2);
  for(unsigned p=2;p<=5;p++){complete(f,0);assert(w(f->ram+0x1090)==(p==5?0:p+1));}
  complete(f,0);assert(!memcmp(f->vdp.vram+0x9de0,f->rom+0x15d6d8,0x2a0));printf("PASS live direction %u five-phase swing and fist DMA restoration\n",dir);close_f(f);
 }
 return 0;}
