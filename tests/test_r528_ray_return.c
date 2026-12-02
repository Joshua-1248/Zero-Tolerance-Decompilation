#include "native_shared_ray_enum_r527.h"
#include "bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t*r,unsigned o){return (unsigned)r[o]*256+r[o+1];}
static void put(uint8_t*r,unsigned o,unsigned v){r[o]=v>>8;r[o+1]=v;}
static void put32(uint8_t*r,unsigned o,unsigned v){put(r,o,v>>16);put(r,o+2,v);}
static unsigned prng=528;
static unsigned rnd(void){prng=prng*1664525u+1013904223u;return prng;}
static uint8_t *load(const char*p,uint32_t*n){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long k=ftell(f);assert(k>0);rewind(f);*n=(uint32_t)k;uint8_t*b=malloc(*n);assert(b&&fread(b,1,*n,f)==*n);fclose(f);return b;}
int main(int argc,char **argv){assert(argc==3);uint32_t nr,nb;uint8_t *ret=load(argv[1],&nr),*bzt=load(argv[2],&nb);static uint8_t ram[65536],snapshot[65536];
 const unsigned pcs[]={0xbb1a,0xbb42,0xc258};unsigned count=0;
 for(unsigned mode=0;mode<3;mode++){
  unsigned co=mode==2?0xe9e:0xe74;int displacement=mode==2?-8510:0;
  for(unsigned raw=0;raw<65536;raw++){
   unsigned stride=mode==0?2:mode==1?1:rnd()&65535u;
   unsigned sum=raw+stride,result=sum&65535u,cmp=(result-128u)&65535u;
   put(ram,co,raw);put(ram,0x5ec2,stride);ZTCpu c={0};c.ram=ram;c.rom=mode==2?bzt:ret;c.rom_len=mode==2?nb:nr;c.a[6]=0xff8000;c.step_limit=8;c.d[3]=rnd();unsigned old=c.d[3];
   int more=-1;zt_ray_enum_finish(&c,pcs[mode],(int)co-32768,stride,displacement,&more);
   assert(!c.fault&&word(ram,co)==result&&word(ram,0x5ec2)==stride);
   assert(c.d[3]==(mode==2?((old&0xffff0000u)|stride):old));
   assert(c.x==(sum>65535u)&&c.cf==(result<128)&&c.z==(cmp==0)&&c.n==!!(cmp&32768u));
   assert(c.v==!!(((result^128u)&(result^cmp))&32768u));
   assert(more==((int16_t)result<=128));assert(c.last_pc==pcs[mode]+(mode==2?14:10));
   assert(c.steps==(mode==2?4u:3u)&&c.cycles==(mode==2?44:32)+(more?10:8));count++;
  }
 }
 const BZTProfile*p=bzt_profile(BZT_PROTOTYPE_3M);assert(p&&p->size==nb);unsigned guards=0,returns=0;
 const unsigned exits[]={0xc71a,0xc91e,0xcb22,0xcd26,0xd4e2,0xd4ec,0xd756};
 for(unsigned i=0;i<sizeof exits/sizeof *exits;i++){
  memset(ram,0,sizeof ram);put32(ram,0x104e,0xffa5fa);put32(ram,0xe20,0xffa5fa+33);put(ram,0xe9e,0);put(ram,0x5ec2,1);put(ram,0xe12,1);put(ram,0xe18,127);put(ram,0xe1a,127);put(ram,0xe1c,128);put(ram,0xe1e,128);
  uint32_t next=0;BZTRaySeed s;assert(word(bzt,exits[i])==0x4e75);assert(!bzt_july_ray_return(p,bzt,nb,ram,exits[i],&next,&s));assert(word(ram,0xe9e)==1&&s.angle==((word(bzt,0x8a50)+1)&511u)&&next==s.next_pc);returns++;
  put(ram,0xe9e,128);assert(bzt_july_ray_return(p,bzt,nb,ram,exits[i],&next,&s)==1&&next==0xc268&&word(ram,0xe9e)==129);returns++;
 }
 for(unsigned i=0;i<4;i++){
  memset(ram,0,sizeof ram);put(ram,0x5ec2,i==0?0:i==1?129:1);put(ram,0xe9e,i==2?129:0);memcpy(snapshot,ram,sizeof ram);uint32_t next=0;BZTRaySeed s;assert(bzt_july_ray_return(p,bzt,nb,ram,i==3?0xd754:0xd756,&next,&s)<0&&!memcmp(snapshot,ram,sizeof ram));guards++;
 }
 printf("PASS %u shared return state comparisons, %u proven RTS continuation cases, %u guard rejections\n",count,returns,guards);free(ret);free(bzt);return 0;
}
