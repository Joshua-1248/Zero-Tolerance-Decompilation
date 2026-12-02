#include "native_shared_span_r522.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static void reference(ZTCpu*c){
#include "../verification/r522/retail_tail_reference.inc"
}
static uint32_t rng=0x522cebu;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void eq(const ZTCpu*a,const ZTCpu*b){
 assert(!memcmp(a->d,b->d,sizeof a->d));assert(!memcmp(a->a,b->a,sizeof a->a));
 assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf);
 assert(a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);
 assert(a->fault==b->fault);assert(!memcmp(a->ram,b->ram,65536));
}
int main(void){
 uint8_t *r=malloc(65536),*s=malloc(65536),*t=malloc(65536);assert(r&&s&&t);
 unsigned crossings=0,split=0,july_crossings=0;
 for(unsigned k=0;k<32768;k++){
  memset(r,0x5a,65536); ZTCpu a={0};a.ram=r;a.step_limit=100;
  for(unsigned i=0;i<8;i++){a.a[i]=rnd();a.d[i]=rnd();}
  a.a[6]=0xff8000;a.a[0]=0xff6000;a.a[1]=0x130000;a.a[2]=0x140000;a.a[4]=0xff6100;
  a.d[0]=(a.d[0]&0xffff0000u)|(k%4);a.d[5]=(a.d[5]&0xffff0000u)|(1+k%128);
  a.x=rnd()&1;a.n=rnd()&1;a.z=rnd()&1;a.v=rnd()&1;a.cf=rnd()&1;
  WR16(&a,0xff0e5c,rnd());WR16(&a,0xff0e60,rnd());WR32(&a,0xff0e70,0xffa100);
  for(unsigned j=0;j<1024;j+=2)WR16(&a,0xffa100+j,rnd());
  memcpy(s,r,65536);memcpy(t,r,65536);ZTCpu b=a,c=a;b.ram=s;c.ram=t;
  reference(&a);unsigned next=0;zt_shared_span_tail_r522(&b,0xceb4,0,0,&next);assert(!next);eq(&a,&b);
  zt_shared_span_tail_r522(&c,0xceb4,0xceee,0,&next);
  if(next){assert(next==0xceee);crossings++;zt_shared_span_tail_r522(&c,0xceee,0xcf00,0,&next);assert(next==0xcf00);zt_shared_span_tail_r522(&c,0xcf00,0,0,&next);split++;}
  assert(!next);eq(&a,&c);
  /* Normalize only the three relocated fields. The BZT atlas base can
   * be different per map; signed texture indexing still uses the same
   * native instruction semantics. All other RAM must remain unchanged. */
  const uint32_t base=0x50000u+(rnd()&0x7fffeu);
  memset(t,0x5a,65536);memcpy(t+0xa100,r+0xa100,1024);
  ZTCpu j={0};j.ram=t;j.step_limit=100;
  /* Reconstruct initial state from a fresh test case independent of a/b. */
  for(unsigned i=0;i<8;i++){j.a[i]=rnd();j.d[i]=rnd();}
  j.a[6]=0xff8000;j.a[0]=0xff6000;j.a[1]=0x130000;j.a[2]=0x140000;j.a[4]=0xff6100;
  j.d[0]=(j.d[0]&0xffff0000u)|(k%4);j.d[5]=(j.d[5]&0xffff0000u)|(1+k%128);
  j.x=rnd()&1;j.n=rnd()&1;j.z=rnd()&1;j.v=rnd()&1;j.cf=rnd()&1;
  unsigned tx=rnd(),off=rnd();WR16(&j,0xff0e86,tx);WR16(&j,0xff0e8a,off);WR32(&j,0xff0e9a,0xffa100);WR32(&j,0xff3d38,base);
  memcpy(s,t,65536);ZTCpu ref=j;ref.ram=s;
  WR16(&ref,0xff0e5c,tx);WR16(&ref,0xff0e60,off);WR32(&ref,0xff0e70,0xffa100);
  reference(&ref);assert(!ref.fault);
  unsigned crossed=ref.steps>=30;if(crossed){july_crossings++;ref.a[1]+=base-0x12ef26u;ref.a[2]+=base-0x12ef26u;ref.cycles+=4;}
  ref.last_pc+=0x828u;
  WR16(&ref,0xff0e86,RD16(&ref,0xff0e5c));WR16(&ref,0xff0e8a,RD16(&ref,0xff0e60));WR32(&ref,0xff0e9a,RD32(&ref,0xff0e70));
  memset(s+0xe5c,0x5a,2);memset(s+0xe60,0x5a,2);memset(s+0xe70,0x5a,4);
  zt_shared_span_tail_r522(&j,0xceb4,0,1,&next);assert(!next&&!j.fault);eq(&ref,&j);
 }
 printf("PASS 32768 unsplit and 32768 split retail tail CPU/RAM/flag/cycle comparisons; %u texture record crossings, %u split dispatch paths\n",crossings,split);
 printf("PASS 32768 relocated July CPU/RAM/flag/cycle comparisons; %u variable-atlas record crossings\n",july_crossings);
 free(r);free(s);free(t);return 0;
}
