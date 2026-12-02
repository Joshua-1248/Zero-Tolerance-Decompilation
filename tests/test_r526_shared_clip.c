#include "native_shared_clip_r526.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void retail_clip(ZTCpu*c,unsigned*accepted){*accepted=0;goto L_00CCB6;
#include "../verification/r526/retail_clip_reference.inc"
}
static void july_clip(ZTCpu*c,unsigned*accepted){*accepted=0;goto L_00CCB6;
#include "../verification/r526/july_clip_reference.inc"
}
static void retail_mode(ZTCpu*c,unsigned*path){goto L_00CE0A;
#include "../verification/r526/retail_mode_reference.inc"
}
static void july_mode(ZTCpu*c,unsigned*path){goto L_00CE0A;
#include "../verification/r526/july_mode_reference.inc"
}
static uint32_t seed=0x5268e90u;
static uint32_t rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void equal(const ZTCpu*c,const ZTCpu*d){
 assert(!c->fault&&!d->fault&&!memcmp(c->ram,d->ram,65536));
 assert(!memcmp(c->d,d->d,sizeof c->d)&&!memcmp(c->a,d->a,sizeof c->a));
 assert(c->x==d->x&&c->n==d->n&&c->z==d->z&&c->v==d->v&&c->cf==d->cf&&c->steps==d->steps&&c->cycles==d->cycles&&c->last_pc==d->last_pc);
}
int main(void){static uint8_t r[65536],e[65536],s[65536];
 for(unsigned july=0;july<2;july++){
  unsigned yes=0,paths[4]={0};
  for(unsigned i=0;i<32768;i++){
   memset(r,(int)(rnd()&255),65536); ZTCpu c={0};c.ram=r;c.step_limit=64;c.a[2]=0xff1000;c.a[3]=0xff1020;c.a[6]=0xff8000;c.a[7]=0xfffffcu;
   for(unsigned j=0;j<8;j++)c.d[j]=rnd();
   c.x=rnd()&1;c.n=rnd()&1;c.z=rnd()&1;c.v=rnd()&1;c.cf=rnd()&1;
   unsigned z0=i%8==0?rnd():rnd()%32768,z1=i%8==1?rnd():rnd()%32768;
   unsigned x0=i%8==2?rnd():rnd()%256,x1=i%8==3?rnd():rnd()%256;
   WR16(&c,c.a[2]+12,z0);WR16(&c,c.a[3]+12,z1);WR16(&c,c.a[2]+14,x0);WR16(&c,c.a[3]+14,x1);
   memcpy(e,r,65536);memcpy(s,r,65536);ZTCpu d=c,t=c;d.ram=e;t.ram=s;unsigned a=0,b=0,k=0;
   if(july)july_clip(&d,&b);else retail_clip(&d,&b);
   zt_shared_clip_r526(&c,0xccb6,0,july,&a);assert(a==b);equal(&c,&d);yes+=a;
   zt_shared_clip_r526(&t,0xccb6,0xccbc,july,&k);assert(k);
   zt_shared_clip_r526(&t,0xccbc,0xccc0,july,&k);
   if(k){zt_shared_clip_r526(&t,0xccc0,0xccce,july,&k);if(k)zt_shared_clip_r526(&t,0xccce,0,july,&k);}
   assert(k==a);equal(&t,&d);
   /* Enumerate mode flags and preserve all arithmetic state. */
   unsigned f=i&15u;WR16(&c,c.a[6]-28302+(july?70:0),(f&1)?(rnd()|1):0);
   WR16(&c,c.a[6]-29158+(july?14:0),(f&2)?(rnd()|1):0);
   WR16(&c,c.a[6]-28578+(july?54:0),(f&4)?0x8000u:0);
   WR16(&c,c.a[6]-28576+(july?54:0),(f&8)?0x8000u:0);
   memcpy(e,r,65536);d=c;d.ram=e;
   if(july)july_mode(&d,&b);else retail_mode(&d,&b);
   zt_shared_span_mode_r526(&c,july,&a);assert(a==b);equal(&c,&d);paths[a]++;
  }
  assert(yes&&yes<32768&&paths[0]&&paths[1]&&paths[2]&&paths[3]);
  printf("PASS %s 32768 full and 32768 split-entry clips (%u accepted); 32768 mode comparisons (%u normal, %u special, %u scaled, %u masked)\n",july?"July":"retail",yes,paths[0],paths[1],paths[2],paths[3]);
 }
 return 0;
}
