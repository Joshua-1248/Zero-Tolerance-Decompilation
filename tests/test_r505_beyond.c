#include "../src/bzt/bzt_backported.h"
#include "boot_stage2.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void r505_retail_002728(ZTCpu *c);
void r505_retail_00D7C0(ZTCpu *c);
void r505_retail_01F6FE(ZTCpu *c);
static uint32_t rng=0x1234abcdu;
static uint32_t random32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t *read_rom(const char *path,size_t n){FILE*f=fopen(path,"rb");uint8_t*b=malloc(n);assert(f&&b&&fread(b,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return b;}
typedef struct {uint8_t a,b;unsigned reads,writes;uint32_t addr[6];uint8_t val[6];} BusFixture;
static uint8_t read8(void *ctx,uint32_t addr){BusFixture*f=ctx;assert(addr==0xa10003&&f->reads<2);return f->reads++?f->b:f->a;}
static void write8(void *ctx,uint32_t addr,uint8_t val){BusFixture*f=ctx;assert(f->writes<6);f->addr[f->writes]=addr;f->val[f->writes++]=val;}
int main(int argc,char**argv){
 assert(argc==3||argc==4);assert(!bzt_identify_file(argv[1]));assert(!bzt_profile(BZT_UNKNOWN));assert(!bzt_identify_file("/nonexistent"));
 uint8_t *retail=read_rom(argv[1],2097152u);
 for(unsigned r=1;r<(unsigned)argc-1;r++){
  const BZTProfile*p=bzt_identify_file(argv[r+1]);assert(p&&p->revision==(BZTRevision)r&&p==bzt_profile((BZTRevision)r));
  uint8_t*b=read_rom(argv[r+1],p->size);assert(!memcmp(b+p->controller_entry,retail+0x8f8,126));assert(!memcmp(b+p->rng_entry,retail+0xa5c,42));
  for(unsigned a=0;a<2;a++){uint16_t words[19];assert(!bzt_read_vdp_table(p,b,p->size,a,words));size_t off=a?0x2298:0x2272;for(unsigned i=0;i<19;i++)assert(words[i]==((unsigned)retail[off+2*i]<<8|retail[off+2*i+1]));}
  uint32_t entries[2][3]={{0x2612,0xdfe4,0x21eb0},{0x25e0,0xd158,0x1c464}};uint32_t old[]={0x2728,0xd7c0,0x1f6fe};size_t n[]={26,28,12};
  void(*ref[])(ZTCpu*)={r505_retail_002728,r505_retail_00D7C0,r505_retail_01F6FE};
  for(unsigned i=0;i<3;i++){uint32_t dest=entries[r-1][i];assert(!memcmp(b+dest,retail+old[i],n[i]));
   for(unsigned j=0;j<10000;j++){ZTCpu c={0};for(unsigned k=0;k<8;k++){c.d[k]=random32();c.a[k]=random32();}c.x=random32()&1;c.n=random32()&1;c.z=random32()&1;c.v=random32()&1;c.cf=random32()&1;c.step_limit=100;c.irq_at=INT64_MAX;c.raster_at=INT64_MAX;ZTCpu refc=c;
    ref[i](&refc);assert(!bzt_run_backported_leaf(p->revision,dest,&c));assert(!refc.fault&&!c.fault);assert(c.last_pc==refc.last_pc+dest-old[i]);c.last_pc=refc.last_pc;assert(!memcmp(&c,&refc,sizeof c));
   }
  }
  ZTCpu c={0};assert(bzt_run_backported_leaf(p->revision,0,&c)==-1);assert(!bzt_read_vdp_table(p,b,p->size,0,(uint16_t[19]){0}));free(b);printf("PASS profile %u: 30,000 exact register/cycle comparisons and 38 VDP words\n",r);
 }
 for(unsigned a=0;a<256;a++)for(unsigned b=0;b<256;b++){
  assert(bzt_controller_decode((uint8_t)a,(uint8_t)b)==zt_controller_decode_8f8((uint8_t)a,(uint8_t)b));
  BusFixture f={.a=(uint8_t)a,.b=(uint8_t)b},g=f;ZTBus fb={.context=&f,.read8=read8,.write8=write8},gb=fb;gb.context=&g;ZTControllerResult x,y;
  assert(!bzt_controller_probe(&fb,&x)&&!zt_controller_probe_8f8(&gb,&y));assert(!memcmp(&x,&y,sizeof x));assert(!memcmp(&f,&g,sizeof f));
 }
 for(unsigned i=0;i<100000;i++){uint32_t s=random32();assert(bzt_step_seed(s)==zt_step_seed_a5c(s));assert(bzt_step_seed(s)==(uint32_t)((uint64_t)s*0xbb40e673u+1u));}
 free(retail);puts("PASS 65,536 controller decode/bus comparisons, 100,000 RNG comparisons, leaf comparisons and VDP table words as reported above");return 0;
}
