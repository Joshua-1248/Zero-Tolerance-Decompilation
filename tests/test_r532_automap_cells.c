#include "bzt/bzt_automap_r531.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../verification/r532/retail_automap_reference.inc"
static uint32_t rng=0x51694731u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t *load(const char*p,size_t*n){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0);rewind(f);uint8_t*r=malloc((size_t)z);assert(r&&fread(r,1,(size_t)z,f)==(size_t)z);fclose(f);*n=(size_t)z;return r;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void put32(uint8_t*r,unsigned a,uint32_t v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static ZTCpu init(uint8_t*ram,const uint8_t*rom,size_t n){ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=(uint32_t)n;c.step_limit=32;for(unsigned i=0;i<8;i++){c.d[i]=rnd();c.a[i]=rnd();}c.a[6]=0xff8000;c.a[0]=0xffa000;c.x=rnd()&1;c.n=rnd()&1;c.z=rnd()&1;c.v=rnd()&1;c.cf=rnd()&1;return c;}
static void equal(ZTCpu*a,ZTCpu*b){assert(!a->fault&&!b->fault);assert(!memcmp(a->d,b->d,sizeof a->d)&&!memcmp(a->a,b->a,sizeof a->a));assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf&&a->cycles==b->cycles&&a->steps==b->steps&&a->last_pc==b->last_pc);}
int main(int argc,char**argv){assert(argc==3);size_t nr,nb;uint8_t*r=load(argv[1],&nr),*bzt=load(argv[2],&nb);static uint8_t ram[65536],snapshot[65536];
 for(unsigned i=0;i<65536;i++){
  unsigned y=(i*31337u)&65535u;put(ram,0xdec,i);put(ram,0xdee,y);put(ram,0xdfa,i);put(ram,0xdfc,y);put(ram,0xeb6,i);put(ram,0xee0,i);put32(ram,0x3e,rnd());ram[0xa000]=(uint8_t)i;ram[0x7bc6+(i&255)]=(uint8_t)y;ram[0xa4ea+(i&255)]=(uint8_t)y;
  ZTCpu a=init(ram,r,nr),b=a;ref_local(&a);zt_automap_local_cell(&b,0xe874,-29204,-29202);equal(&a,&b);assert(b.a[0]==0xffa000+(i>>8)+32*(y>>8));
  a=init(ram,r,nr);b=a;ref_heading(&a);zt_automap_heading_marker(&b,0xe930,-29002,0xe956);equal(&a,&b);assert((b.d[5]&65535)==word(r,0xe956+2*(i&7)));
  a=init(ram,r,nr);b=a;ref_property(&a);zt_automap_cell_property(&b,0xe3c8,-1082);equal(&a,&b);assert((b.d[3]&65535)==(y&255));
  b=init(ram,bzt,nb);zt_automap_local_cell(&b,0xf3a6,-29190,-29188);assert(!b.fault&&b.a[0]==0xffa000+(i>>8)+32*(y>>8));
  b=init(ram,bzt,nb);zt_automap_heading_marker(&b,0xf362,-28960,0xf532);assert(!b.fault&&(b.d[5]&65535)==word(bzt,0xf532+2*(i&7)));
  b=init(ram,bzt,nb);zt_automap_cell_property(&b,0xed70,9450);assert(!b.fault&&(b.d[3]&65535)==(y&255));
 }
 puts("PASS 196608 retail register/flag/PC/step/cycle comparisons; 196608 relocated July fixtures");
 memset(ram,0,sizeof ram);put(ram,0x5eb6,0xffff);put(ram,0x3c7c,42);put(ram,0x3c7e,43);put(ram,0xdfa,0x680);put(ram,0xdfc,0xa80);put(ram,0x3c72,10);uint32_t pc=0xf35a;assert(!bzt_automap_cold_cells(ram,bzt,nb,&pc)&&pc==0xf3dc);assert(RD32((&(ZTCpu){.ram=ram}),0xff0e20)==0xffb9fc+10*42+16);
 /* Invalid window and alternative nonnegative path leave RAM unchanged. */
 put(ram,0x3c7c,1);memcpy(snapshot,ram,sizeof ram);pc=0xf35a;assert(bzt_automap_cold_cells(ram,bzt,nb,&pc)==-2&&pc==0xf35a&&!memcmp(snapshot,ram,sizeof ram));put(ram,0x5eb6,0);memcpy(snapshot,ram,sizeof ram);assert(bzt_automap_cold_cells(ram,bzt,nb,&pc)==-2&&!memcmp(snapshot,ram,sizeof ram));
 puts("PASS cold-cell setup and two unsupported state rejections");free(r);free(bzt);return 0;}
