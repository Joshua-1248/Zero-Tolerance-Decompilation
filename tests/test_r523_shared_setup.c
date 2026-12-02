#include "native_shared_setup_r523.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void reference(ZTCpu*c){
#include "../verification/r523/retail_setup_reference.inc"
}
static uint32_t rng=0x523cd70u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void eq(const ZTCpu*a,const ZTCpu*b){
 assert(!memcmp(a->d,b->d,sizeof a->d));assert(!memcmp(a->a,b->a,sizeof a->a));
 assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf);
 assert(a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);
 assert(a->fault==b->fault);assert(!memcmp(a->ram,b->ram,65536));
}
int main(void){
 uint8_t *r=malloc(65536),*s=malloc(65536),*t=malloc(65536),*u=malloc(65536);assert(r&&s&&t&&u);
 unsigned cross=0,split=0;
 const unsigned fields[]={0xe68,0xe76,0xe6a,0xe66,0xe5e,0xe5c,0xe60,0xe62,0xe70,0xe72};
 for(unsigned k=0;k<32768;k++){
  memset(r,0x5a,65536);ZTCpu a={0};a.ram=r;a.step_limit=100;
  for(unsigned i=0;i<8;i++){a.a[i]=rnd();a.d[i]=rnd();}
  a.a[6]=0xff8000;a.a[0]=0xff6000;a.a[1]=0x130000;a.a[2]=0x140000;a.a[3]=0xffab00;
  a.d[5]=(a.d[5]&0xffff0000u)|(1+k%128);a.x=rnd()&1;a.n=rnd()&1;a.z=rnd()&1;a.v=rnd()&1;a.cf=rnd()&1;
  for(unsigned j=0;j<sizeof fields/sizeof fields[0];j++)WR16(&a,0xff0000u+fields[j],rnd());
  WR32(&a,0xff0e70,0xffa100);for(unsigned j=0;j<1024;j+=2)WR16(&a,0xffa100+j,rnd());
  memcpy(s,r,65536);memcpy(t,r,65536);memcpy(u,r,65536);ZTCpu b=a,c=a,j=a;b.ram=s;c.ram=t;j.ram=u;
  uint32_t base=0x40000u+(rnd()&0x7fffeu);
  for(unsigned i=0;i<sizeof fields/sizeof fields[0];i++){unsigned off=fields[i];WR16(&j,0xff0000u+off+42,RD16(&a,0xff0000u+off));memset(u+off,0x5a,2);}
  WR32(&j,0xff3d38,base);
  reference(&a);assert(!a.fault);zt_shared_span_setup_r523(&b,0xcd70,0,NULL);eq(&a,&b);
  unsigned next=0;zt_shared_span_setup_r523(&c,0xcd70,0,&next);if(next){assert(next==0xce00);split++;zt_shared_span_setup_r523(&c,next,0,NULL);}eq(&a,&c);
  zt_shared_span_setup_r523(&j,0xcd70,1,NULL);assert(!j.fault);
  /* Normalize the existing retail reference's relocated fields, atlas load and original PC. */
  if(next){cross++;a.a[1]+=base-0x12ef26u;a.a[2]+=base-0x12ef26u;a.cycles+=4;}
  a.last_pc=zt_setup_pc_r523(a.last_pc,1);
  for(unsigned i=0;i<sizeof fields/sizeof fields[0];i++){unsigned off=fields[i];WR16(&a,0xff0000u+off+42,RD16(&a,0xff0000u+off));memset(r+off,0x5a,2);}
  WR32(&a,0xff3d38,base);eq(&a,&j);
 }
 printf("PASS 32768 full retail, 32768 split retail, 32768 relocated July complete CPU/RAM/flag/cycle comparisons; %u record crossings, %u split continuations\n",cross,split);
 free(r);free(s);free(t);free(u);return 0;
}
