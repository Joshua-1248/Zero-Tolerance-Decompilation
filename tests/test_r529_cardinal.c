#include "bzt/bzt_cardinal_r529.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static void test_special(ZTCpu*c){
 /* Same bounded callback in the old and new retail scan. The real retail
  * caller retains f_009226, and the BZT adapter restricts its own callback. */
 zt_cardinal_word(c,3,(c->d[3]&255u)==6?0:1);c->a[7]+=4;
}
#include "../verification/r529/retail_cardinal_reference.inc"
static unsigned rndstate=529;
static unsigned rng(void){rndstate=rndstate*1664525u+1013904223u;return rndstate;}
static unsigned w(const uint8_t*r,unsigned p){return 256u*r[p]+r[p+1];}
static unsigned l(const uint8_t*r,unsigned p){return w(r,p)<<16|w(r,p+2);}
static void sw(uint8_t*r,unsigned p,unsigned v){r[p]=v>>8;r[p+1]=v;}
static void sl(uint8_t*r,unsigned p,unsigned v){sw(r,p,v>>16);sw(r,p+2,v);}
static void init(ZTCpu*c,uint8_t*r,const uint8_t*rom,unsigned n,unsigned a5){memset(c,0,sizeof *c);c->ram=r;c->rom=rom;c->rom_len=n;c->a[6]=0xff8000;c->a[5]=a5;c->a[7]=0xfffffc;c->step_limit=4096;c->d[3]=rng()&0xffff0000u;}
static uint8_t*load(const char*p,unsigned*n){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long k=ftell(f);assert(k>0);rewind(f);*n=(unsigned)k;uint8_t*b=malloc(*n);assert(b&&fread(b,1,*n,f)==*n);fclose(f);return b;}
int main(int argc,char**argv){assert(argc==3);unsigned nr,nb;uint8_t*rom=load(argv[1],&nr),*bzt=load(argv[2],&nb);static uint8_t a[65536],b[65536],j[65536];
 void(*refs[])(ZTCpu*,uint32_t*)={ref_0,ref_1,ref_2,ref_3};unsigned compare=0,relocated=0,draw=0,exit=0;
 const uint32_t retail_faces[4][4]={{0xc8a8,0xc910,0xc748,0xbd68},{0xc8a8,0xc97c,0xc788,0xbe8c},{0xc97c,0xc842,0xc70e,0xbdfc},{0xc842,0xc910,0xc7c4,0xbf1c}};
 const uint32_t july_faces[4][4]={{0xd016,0xd082,0xcea6,0xc48a},{0xd016,0xd0f2,0xceea,0xc5be},{0xd0f2,0xcfac,0xce68,0xc526},{0xcfac,0xd082,0xcf2a,0xc656}};
 for(unsigned d=0;d<4;d++)for(unsigned i=0;i<4096;i++){
  memset(a,0,sizeof a);memset(j,0,sizeof j);ZTCardinalLayout old=zt_cardinal_layout(d),new=bzt_cardinal_layout(d);
  unsigned x=8+(rng()>>24)%16,y=8+(rng()>>24)%16,cell=0xff5000u+x+32*y;int delta=d==0?-32:d==1?1:d==2?32:-1,sign=d==0||d==3?-1:1;
  unsigned limit=(rng()>>24)%8,which=(rng()>>24)%8,dist=(rng()>>24)%8;
  sl(a,32768+old.cell,cell);sl(j,32768+new.cell,cell);sw(a,32768+old.bound,(unsigned)(sign*(int)limit));sw(j,32768+new.bound,(unsigned)(sign*(int)limit));sw(a,32768+old.cx,x);sw(j,32768+new.cx,x);sw(a,32768+old.cy,y);sw(j,32768+new.cy,y);
  for(unsigned k=0;k<8;k++){a[0xfbc6+k]=(uint8_t)k;j[0xa4ea+k]=(uint8_t)k;}
  unsigned target=(cell+(uint32_t)(delta*(int)dist))&65535; a[target]=j[target]=(uint8_t)which;
  if((i%4)==0&&dist>1)a[(cell+delta)&65535]=j[(cell+delta)&65535]=6;
  if(i%5==0){sl(a,32768+old.hit,0xff0000+target);sl(j,32768+new.hit,0xff0000+target);}
  memcpy(b,a,sizeof a);ZTCpu ca,cb,cj;init(&ca,a,rom,nr,0xfffbc6);cb=ca;cb.ram=b;init(&cj,j,bzt,nb,0xffa4ea);memcpy(cj.d,ca.d,sizeof ca.d);
  uint32_t na=0,nn=0,nj=0;unsigned vis,steps;refs[d](&ca,&na);zt_cardinal_run(&cb,old,test_special,&nn,&vis,&steps);
  if(ca.fault||cb.fault||na!=nn||ca.steps!=cb.steps||ca.cycles!=cb.cycles||ca.last_pc!=cb.last_pc||memcmp(ca.d,cb.d,sizeof ca.d)||memcmp(ca.a,cb.a,sizeof ca.a)||ca.x!=cb.x||ca.n!=cb.n||ca.z!=cb.z||ca.v!=cb.v||ca.cf!=cb.cf||memcmp(a,b,sizeof a)){
   fprintf(stderr,"dir=%u i=%u old=%x shared=%x steps=%llu/%llu cycles=%lld/%lld last=%x/%x D0=%x/%x D1=%x/%x D3=%x/%x fault=%d/%d\n",d,i,na,nn,(unsigned long long)ca.steps,(unsigned long long)cb.steps,(long long)ca.cycles,(long long)cb.cycles,ca.last_pc,cb.last_pc,ca.d[0],cb.d[0],ca.d[1],cb.d[1],ca.d[3],cb.d[3],ca.fault,cb.fault);assert(0);
  }compare++;
  zt_cardinal_run(&cj,new,test_special,&nj,&vis,&steps);unsigned k=0;while(k<4&&retail_faces[d][k]!=na)k++;assert(k<4&&!cj.fault&&nj==july_faces[d][k]);
  assert(!memcmp(ca.d,cj.d,sizeof ca.d)&&ca.a[0]==cj.a[0]&&ca.a[7]==cj.a[7]);
  assert(l(a,32768+old.hit)==l(j,32768+new.hit));
  if(k<3){assert(cj.a[2]-ca.a[2]==(unsigned)(new.texture-old.texture));assert(l(j,32768+new.record)==cj.a[2]&&l(j,32768+new.extra)==cj.a[0]);draw++;}else exit++;
  relocated++;
 }
 printf("PASS %u exact retail RAM/register/flag/step/cycle comparisons and %u relocated July comparisons (%u face tails, %u RTS exits)\n",compare,relocated,draw,exit);free(rom);free(bzt);return 0;
}
