#include "native_shared_setup_r523.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void reference(ZTCpu*c,unsigned*empty){
#include "../verification/r523/retail_pointer_reference.inc"
}
static uint32_t rng=0x523cd06u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void eq(const ZTCpu*a,const ZTCpu*b){
 assert(!memcmp(a->d,b->d,sizeof a->d));assert(!memcmp(a->a,b->a,sizeof a->a));
 assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf);
 assert(a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);
 assert(a->fault==b->fault);assert(!memcmp(a->ram,b->ram,65536));
}
int main(void){
 uint8_t *r=malloc(65536),*s=malloc(65536),*t=malloc(65536);assert(r&&s&&t);
 unsigned empty_count=0,visible_count=0;
 for(unsigned k=0;k<32768;k++){
  memset(r,0x5a,65536);ZTCpu a={0};a.ram=r;a.step_limit=100;
  for(unsigned i=0;i<8;i++){a.a[i]=rnd();a.d[i]=rnd();}
  a.a[6]=0xff8000;a.x=rnd()&1;a.n=rnd()&1;a.z=rnd()&1;a.v=rnd()&1;a.cf=rnd()&1;
  unsigned left=k%128,right=(k/128)%128,record=0xffa100u+4u*(rnd()%128u);
  uint32_t base=0x40000u+(rnd()&0x7fffeu);
  WR16(&a,0xff0e64,left);WR16(&a,0xff0e68,right);WR32(&a,0xff0e70,record);
  WR16(&a,record,rnd());WR16(&a,record+2,rnd());
  memcpy(s,r,65536);memcpy(t,r,65536);ZTCpu b=a,j=a;b.ram=s;j.ram=t;
  WR16(&j,0xff0e8e,left);WR16(&j,0xff0e92,right);WR32(&j,0xff0e9a,record);WR32(&j,0xff3d38,base);
  memset(t+0xe64,0x5a,2);memset(t+0xe68,0x5a,2);memset(t+0xe70,0x5a,4);
  unsigned e=0,f=0,g=0;reference(&a,&e);zt_shared_span_pointers_r523(&b,0,&f);assert(!a.fault&&e==f);eq(&a,&b);
  zt_shared_span_pointers_r523(&j,1,&g);assert(!j.fault&&e==g);
  a.a[0]+=0x2924u;a.a[4]+=0x2924u;a.a[5]+=0x2924u;a.a[1]+=base-0x12ef26u;a.a[2]+=base-0x12ef26u;a.cycles+=4;
  a.last_pc=zt_pointer_pc_r523(a.last_pc,1);
  WR16(&a,0xff0e8e,left);WR16(&a,0xff0e92,right);WR32(&a,0xff0e9a,record);WR32(&a,0xff3d38,base);
  memset(r+0xe64,0x5a,2);memset(r+0xe68,0x5a,2);memset(r+0xe70,0x5a,4);eq(&a,&j);
  assert(j.a[0]==0xff624a+(left&3u)+80u*(left&~3u));assert(j.a[4]==0xff8a4a+2u*left);assert(j.a[5]==0xff8b4a+((left&1u)?0:80u));
  assert((j.d[5]&65535u)==((right-left+1u)&65535u));assert(g==(left>right));if(g)empty_count++;else visible_count++;
 }
 const uint32_t invalid[]={0,0x12ef26,0xeffffc,0xfefffe,0xff0001,0xfffffe,0xffffffffu};
 for(unsigned k=0;k<sizeof invalid/sizeof invalid[0];k++){
  memset(r,0,65536);ZTCpu j={0};j.ram=r;j.a[6]=0xff8000;j.step_limit=100;WR32(&j,0xff0e9a,invalid[k]);unsigned empty=0;
  zt_shared_span_pointers_r523(&j,1,&empty);assert(j.fault);
 }
 printf("PASS 32768 retail and 32768 relocated July complete pointer setup CPU/RAM/flag/cycle comparisons; %u empty, %u visible spans, 7 malformed record guards\n",empty_count,visible_count);
 free(r);free(s);free(t);return 0;
}
