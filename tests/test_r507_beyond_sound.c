#define main r506_test_main
#include "test_r506_beyond.c"
#undef main
#include "../src/bzt/bzt_sound_init.h"
#include "../src/bzt/bzt_audio.h"
typedef struct {Fixture base;uint8_t zram[8192],commands[64];unsigned count,requests,releases,reset_count,delays,reads;uint16_t resets[8];int held,fail_at;unsigned writes,ymwrites,psgwrites,romreads;const uint8_t*rom;size_t size;} SoundFixture;
static uint8_t sread8(void*o,uint32_t a){SoundFixture*f=o;if(a==0xa11100){f->reads++;return f->fail_at&&f->requests>=(unsigned)f->fail_at?1:0;}if(a>=0xa00000&&a<0xa02000){assert(f->held);return f->zram[a-0xa00000];}return read8(&f->base,a);}
static uint16_t sread16(void*o,uint32_t a){return read16(&((SoundFixture*)o)->base,a);}
static uint32_t sread32(void*o,uint32_t a){return read32(&((SoundFixture*)o)->base,a);}
static void swrite8(void*o,uint32_t a,uint8_t v){SoundFixture*f=o;if(a>=0xa00000&&a<0xa02000){assert(f->held);unsigned x=a-0xa00000;f->zram[x]=v;if(f->writes++>=8192&&x>=0x1b40&&x<0x1b80){assert(f->count<sizeof f->commands);f->commands[f->count++]=v;}return;}write8(&f->base,a,v);}
static void swrite16(void*o,uint32_t a,uint16_t v){SoundFixture*f=o;if(a==0xa11100){f->held=v!=0;if(v)f->requests++;else f->releases++;return;}if(a==0xa11200){assert(f->reset_count<8);f->resets[f->reset_count++]=v;return;}write16(&f->base,a,v);}
static void swrite32(void*o,uint32_t a,uint32_t v){write32(&((SoundFixture*)o)->base,a,v);}
static void ssr(void*o,uint16_t v){sr(&((SoundFixture*)o)->base,v);}
static void wait_sound(void*o,unsigned n){SoundFixture*f=o;assert(n==15&&f->held);f->delays+=n;}
static ZTBus sbus(SoundFixture*f){return (ZTBus){f,sread8,sread16,sread32,swrite8,swrite16,swrite32,ssr};}
static unsigned rel(const uint8_t*r,unsigned a){return (unsigned)((int)a+2+(int16_t)be16(r+a+2));}
/* Decode the original operands for the independent data/queue oracle. */
static void reference(const BZTProfile*p,const uint8_t*r,uint8_t expected[8192],uint8_t seq[31],unsigned*slot){unsigned e=p->revision==BZT_PROTOTYPE_3M?0x7ac28:0x6466a;assert(be16(r+e+2)==0x4eba&&be16(r+e+6)==0x6000&&rel(r,e+6)==e+40);unsigned caller=rel(r,e+2),loadoff=0;
 unsigned body=rel(r,caller+24);assert(be16(r+body)==0x4e56);unsigned upload=rel(r,body+4);assert(be16(r+upload)==0x2f09);unsigned lea=upload+20;assert(be16(r+lea)==(p->revision==BZT_PROTOTYPE_3M?0x41f9:0x41fa));
 if(be16(r+lea)==0x41f9){loadoff=be32(r+lea+2);assert(be32(r+lea+8)-loadoff==0x188c);}else {loadoff=rel(r,lea);assert(rel(r,lea+4)-loadoff==0x188c);}memset(expected,0,8192);memcpy(expected,r+loadoff,0x188c);
 unsigned k=0;seq[k++]=255;seq[k++]=11;for(int i=3;i>=0;i--){assert(be16(r+caller+i*6)==0x2f3c);uint32_t ptr=be32(r+caller+i*6+2);for(unsigned b=0;b<3;b++)seq[k++]=(uint8_t)(ptr>>(b*8));}
 assert(be16(r+e+40)==0x2f3c&&be16(r+e+46)==0x2f3c);unsigned arg=be32(r+e+42),channel=be32(r+e+48);seq[k++]=255;seq[k++]=0x1a;seq[k++]=(uint8_t)channel;seq[k++]=(uint8_t)arg;seq[k++]=255;seq[k++]=0x1c;seq[k++]=(uint8_t)arg;
 /* $0640 is ADDI.W #imm,D0, not SUBI.W ($0440). */
 assert(be16(r+e+70)==0x303c&&be16(r+e+74)==0xe348&&be16(r+e+76)==0x0640);
 unsigned table=rel(r,e+64),index=2*be16(r+e+72)+be16(r+e+78);seq[k++]=255;seq[k++]=2;seq[k++]=(uint8_t)channel;seq[k++]=r[table+index];
 assert(be16(r+e+130)==0x33fc);*slot=be32(r+e+134);unsigned base=be16(r+e+132);for(int i=(int)be16(r+e+140);i>=0;i--){seq[k++]=255;seq[k++]=0x1c;seq[k++]=(uint8_t)(base+(unsigned)i);}assert(k==31);memcpy(expected+0x1b40,seq,k);expected[0x36]=(uint8_t)k;
}
static void ym(void*o,int64_t t,unsigned port,uint8_t val){SoundFixture*f=o;(void)t;(void)port;(void)val;f->ymwrites++;}
static uint8_t ymread(void*o,int64_t t,unsigned port){(void)o;(void)t;(void)port;return 0;}
static void psg(void*o,int64_t t,uint8_t val){SoundFixture*f=o;(void)t;(void)val;f->psgwrites++;}
static uint8_t cart(void*o,uint32_t a){SoundFixture*f=o;f->romreads++;return a<f->size?f->rom[a]:0xff;}
int main(int argc,char**argv){assert(argc==3);for(int i=1;i<=2;i++){const BZTProfile*p=bzt_identify_file(argv[i]);assert(p&&p->revision==(BZTRevision)i);uint8_t*r=load(argv[i],p->size);SoundFixture*f=calloc(1,sizeof*f);assert(f);uint8_t expected[8192],seq[31];unsigned slot;reference(p,r,expected,seq,&slot);ZTBus b=sbus(f);BZTSoundInitResult sound;
 for(unsigned warm=0;warm<2;warm++){memset(f,0,sizeof*f);memset(f->zram,0x55,8192);memset(f->base.ram,0x77,65536);if(warm)w16(f->base.ram+4,0xffff);else w16(f->base.ram+4,0);zt_native_menu_vdp_reset(&f->base.vdp);BZTStartupResult boot;
 assert(!bzt_startup_to_frontend(p,r,p->size,&b,8,wait_sound,&boot,&sound));assert(boot.next_pc==0xdae&&sound.next_pc==0xa22);assert(sound.driver_bytes==6284&&sound.zero_bytes==1908&&sound.queued_bytes==31&&sound.requests==12);assert(f->count==31&&!memcmp(seq,f->commands,31)&&!memcmp(expected,f->zram,8192));assert(be16(f->base.ram+(slot&65535))==13&&f->base.sr==0x2500&&!f->held&&f->delays==15);assert(f->reset_count==4&&f->resets[0]==256&&f->resets[1]==256&&f->resets[2]==0&&f->resets[3]==256);}
 /* Native sound driver consumes the real startup queue, with actual Beyond
  * cartridge reads. This schedule is intentionally not cycle-exact. */
 f->rom=r;f->size=p->size;ZTZ80 z={0};z.ram=f->zram;z.program=ZT_Z80_PROG_DRIVER;z.bus=(ZTZ80Bus){.user=f,.ym_write=ym,.ym_read=ymread,.psg_write=psg,.bus_read=cart};for(unsigned t=1;t<=100;t++){z.until=t*1000;assert(!bzt_z80_run(&z));}assert(f->zram[0x37]==31&&f->zram[0x36]==31&&f->psgwrites==4&&f->romreads>0);printf("profile %d native driver after 100000 T: queue read=%u write=%u YM=%u PSG=%u ROM reads=%u\n",i,f->zram[0x37],f->zram[0x36],f->ymwrites,f->psgwrites,f->romreads);
 for(int fail=1;fail<=12;fail++){memset(f,0,sizeof*f);f->fail_at=fail;assert(bzt_sound_init(p,r,p->size,&b,0x2500,3,wait_sound,&sound)==-2&&!f->held&&f->base.sr==0x2500&&sound.next_pc!=0xa22);}
 printf("PASS profile %d: two full post-reset boot paths, 8192 sound RAM bytes, 31 queue bytes, 12 bus timeout cases\n",i);free(f);free(r);}return 0;}
