#include "native_shared_ray_enum_r527.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t *load(const char *p,uint32_t *n){FILE *f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long len=ftell(f);assert(len>0);*n=(uint32_t)len;rewind(f);uint8_t *b=malloc(*n);assert(b&&fread(b,1,*n,f)==*n);fclose(f);return b;}
static unsigned word(const uint8_t *r,unsigned o){return (unsigned)r[o]*256+r[o+1];}
static void put(uint8_t *r,unsigned o,unsigned v){r[o]=(uint8_t)(v>>8);r[o+1]=(uint8_t)v;}
static unsigned rng=0x527u;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng;}
static void init(ZTCpu *c,uint8_t *ram,const uint8_t *rom,uint32_t n){memset(c,0,sizeof *c);c->ram=ram;c->rom=rom;c->rom_len=n;c->a[6]=0xff8000;c->step_limit=100;c->d[0]=next();c->x=next()&1;}
int main(int argc,char **argv){assert(argc==3);uint32_t nr,nb;uint8_t *ret=load(argv[1],&nr),*bzt=load(argv[2],&nb);assert(!memcmp(ret+0x9124,bzt+0x8a4e,258));
 static uint8_t ram[65536];unsigned count=0,advance=0;
 const ZTRayEnumLayout layouts[]={{0xbb00,0x9124,-29068,-29180},{0xbb28,0x9124,-29068,-29180},{0xc23e,0x8a4e,-29026,-29166}};
 for(unsigned i=0;i<3;i++){ZTRayEnumLayout l=layouts[i];const uint8_t *rom=i==2?bzt:ret;uint32_t n=i==2?nb:nr;unsigned co=0x8000+l.counter,ho=0x8000+l.heading;
  for(unsigned ray=0;ray<=128;ray++)for(unsigned head=0;head<512;head++){
   ZTCpu c;init(&c,ram,rom,n);unsigned upper=c.d[0]&0xffff0000u;unsigned h=head|((next()&127u)<<9);put(ram,co,ray);put(ram,ho,h);unsigned angle=word(rom,l.table+2*ray),sum=angle+h,expected=sum&511u;
   int split=i==1&&(head&1u);if(split){c.d[0]=upper|ray;c.a[0]=l.table;}
   zt_ray_enum_prepare(&c,l,split);assert(!c.fault);assert(c.d[0]==(upper|expected)&&c.a[0]==l.table+2*ray);assert(c.x==(sum>65535u)&&!c.n&&c.z==(expected==0)&&!c.v&&!c.cf);assert(c.steps==(split?5u:7u)&&c.cycles==(split?44:64)&&c.last_pc==l.pc+18);assert(word(ram,co)==ray&&word(ram,ho)==h);count++;
  }
  for(unsigned raw=0;raw<=65535;raw++){ZTCpu c;init(&c,ram,rom,n);unsigned stride=i==0?2:i==1?1:1+(raw%128);put(ram,co,raw);unsigned sum=raw+stride,result=sum&65535;uint32_t pc=i==2?0xc25c:l.pc+26;zt_ray_enum_advance(&c,pc,l.counter,stride);assert(!c.fault&&word(ram,co)==result);assert(c.x==(sum>65535u)&&c.cf==c.x&&c.n==!!(result&32768u)&&c.z==!result);assert(c.v==!!((~(raw^stride)&(raw^result))&32768u));zt_ray_enum_compare(&c,i==2?0xc260:l.pc+30,l.counter);assert(!c.fault&&CC_LE(&c)==((int16_t)result<=128)&&c.x==(sum>65535u)&&c.steps==2&&c.cycles==32);advance++;}
 }
 printf("ray angle preparation: %u; counter/compare: %u; three layouts, split retail entry and relocated BZT data\n",count,advance);free(ret);free(bzt);return 0;
}
