#include "native_shared_automap_r531.h"
#include "bzt/bzt_automap_r531.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../verification/r531/retail_clamp_reference.inc"
static uint32_t rng=0x12345678u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned get(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static unsigned expected(unsigned v,unsigned limit){return v<0x500?0x500|(v&255u):v>=limit?limit|(v&255u):v;}
int main(void){
 static uint8_t ram[65536],other[65536];
 for(unsigned v=0;v<65536u;v++){
  unsigned y=(v*31337u)&65535u;put(ram,0xdec,v);put(ram,0xdee,y);put(other,0xdec,v);put(other,0xdee,y);
  ZTCpu a={0},b;for(unsigned i=0;i<8;i++){a.d[i]=rnd();a.a[i]=rnd();}a.a[6]=0xff8000;a.x=rnd()&1u;a.n=rnd()&1u;a.z=rnd()&1u;a.v=rnd()&1u;a.cf=rnd()&1u;a.step_limit=64;a.ram=ram;b=a;b.ram=other;
  retail_reference(&a);zt_automap_clamp_axis(&b,0xe816,-29204,-29208,0);zt_automap_clamp_axis(&b,0xe83c,-29202,-29206,0);
  assert(!a.fault&&!b.fault);assert(!memcmp(a.d,b.d,sizeof a.d)&&!memcmp(a.a,b.a,sizeof a.a));assert(a.x==b.x&&a.n==b.n&&a.z==b.z&&a.v==b.v&&a.cf==b.cf);assert(a.cycles==b.cycles&&a.steps==b.steps&&a.last_pc==b.last_pc);assert(!memcmp(ram,other,sizeof ram));assert(get(ram,0xde8)==expected(v,0x1b00)&&get(ram,0xdea)==expected(y,0x1b00));
 }
 puts("PASS 65536 retail clamp comparisons (both coordinates, RAM, registers, flags, steps, modeled cycles)");
 unsigned dims[]={5,6,7,15,16,19,23,30,31,32,33,42,43,64,127};
 for(unsigned i=0;i<sizeof dims/sizeof dims[0];i++)for(unsigned v=0;v<65536u;v++){
  unsigned dim=dims[i],ydim=dims[(i+7)%15],y=(v*31337u)&65535u,limit=dim<32?(dim-5)*256u:0x1b00,ylimit=ydim<32?(ydim-5)*256u:0x1b00;
  put(ram,0xdfa,v);put(ram,0xdfc,y);put(ram,0x3c7c,dim);put(ram,0x3c7e,ydim);put(ram,2,v&1u);uint32_t next=0x139a;assert(!bzt_automap_prefix(ram,&next));assert(next==(v&1u?0xf282u:0xf35au));assert(get(ram,0xdf6)==expected(v,limit)&&get(ram,0xdf8)==expected(y,ylimit));assert(get(ram,0xdfa)==v&&get(ram,0xdfc)==y);
 }
 puts("PASS 983040 July dimension/coordinate/VDP wait fixtures (two axes per case)");
 return 0;
}
