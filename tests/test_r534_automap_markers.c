#include "../src/bzt/bzt_automap_markers_r534.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../verification/r534/retail_marker_reference.inc"
static uint8_t a[65536],b[65536],j[65536];
static uint32_t seed=0x53401234u;
static uint32_t rng(void){seed=seed*1664525u+1013904223u;return seed;}
static void w(uint8_t*r,unsigned p,unsigned v){r[p]=(uint8_t)(v>>8);r[p+1]=(uint8_t)v;}
static void l(uint8_t*r,unsigned p,uint32_t v){w(r,p,v>>16);w(r,p+2,v);}
static unsigned r16(const uint8_t*r,unsigned p){return r[p]*256u+r[p+1];}
static uint8_t *load(const char*path,size_t*n){FILE*f=fopen(path,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0);rewind(f);uint8_t*r=malloc((size_t)z);assert(r&&fread(r,1,(size_t)z,f)==(size_t)z);fclose(f);*n=(size_t)z;return r;}
static ZTCpu init(uint8_t*ram,const uint8_t*rom,size_t n){ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=(uint32_t)n;c.a[6]=0xff8000u;c.a[2]=0xff0044u;c.a[7]=0xff7800u;c.step_limit=4096;for(unsigned i=0;i<8;i++)c.d[i]=rng();c.x=rng()&1u;c.n=rng()&1u;c.z=rng()&1u;c.v=rng()&1u;c.cf=rng()&1u;return c;}
static void equal(ZTCpu*x,ZTCpu*y){assert(!x->fault&&!y->fault);assert(!memcmp(x->d,y->d,sizeof x->d));assert(!memcmp(x->a,y->a,sizeof x->a));assert(x->x==y->x&&x->n==y->n&&x->z==y->z&&x->v==y->v&&x->cf==y->cf);assert(x->steps==y->steps&&x->cycles==y->cycles&&x->last_pc==y->last_pc);}
static void relocate_cpu(ZTCpu*x,ZTCpu*y,unsigned delta){y->last_pc-=delta;equal(x,y);}
int main(int argc,char**argv){assert(argc==3);size_t n,m;uint8_t*ret=load(argv[1],&n),*jul=load(argv[2],&m);assert(n==2097152&&m==3145728);
 unsigned optional=0,actor_records=0,empty=0;
 for(unsigned i=0;i<8192;i++){
  memset(a,0,sizeof a);memset(j,0,sizeof j);
  ZTCpu x=init(a,ret,n),y=x,z=x;y.ram=b;z.ram=j;z.rom=jul;z.rom_len=(uint32_t)m;
  unsigned px=(rng()>>8)&8191u,py=(rng()>>8)&8191u,mx=(rng()>>8)&8191u,my=(rng()>>8)&8191u,dx=rng()>>16,dy=rng()>>16,count=i%64u;
  w(a,0xdee,py);w(j,0xdfc,py);w(a,0xdea,my);w(j,0xdf8,my);w(a,0xdec,px);w(j,0xdfa,px);w(a,0xde8,mx);w(j,0xdf6,mx);
  w(a,0xe02,dy);w(j,0xe10,dy);w(a,0xe00,dx);w(j,0xe0e,dx);w(a,0x42,count);w(j,0x42,count);a[0xeb7]=j[0xee1]=(uint8_t)(i&1u);optional+=i&1u;
  memcpy(b,a,sizeof a);ref_f_00E966(&x);zt_automap_player_marker_r534(&y,0xe966,0,0);equal(&x,&y);assert(!memcmp(a,b,sizeof a));
  zt_automap_player_marker_r534(&z,0xf28c,0,1);relocate_cpu(&x,&z,0x926u);assert(r16(a,0x42)==r16(j,0x42));unsigned records=(i&1u)?4u:1u;assert(x.a[2]==0xff0044u+8u*records);
  for(unsigned k=0;k<records;k++){unsigned p=0x44+8*k;assert(r16(a,p)==r16(j,p)&&r16(a,p+2)==r16(j,p+2)&&r16(a,p+6)==r16(j,p+6));assert(r16(j,p+4)==(k?0xe2f2u:r16(a,p+4)));}
  assert(!memcmp(a+0x77fc,j+0x77fc,4));
 }
 for(unsigned i=0;i<8192;i++){
  memset(a,0,sizeof a);memset(j,0,sizeof j);ZTCpu x=init(a,ret,n),y=x,z=x;y.ram=b;z.ram=j;z.rom=jul;z.rom_len=(uint32_t)m;
  unsigned k=i%9u,fl=(i>>4)&15u;empty+=!k;w(a,0x24e8,k);w(j,0x283a,k);l(a,0x24ea,0xff3000u);l(j,0x283c,0xff3000u);
  w(a,0xde8,0x1000u);w(j,0xdf6,0x1000u);w(a,0xdea,0x1200u);w(j,0xdf8,0x1200u);w(a,0x1028,fl);w(j,0x1052,fl);w(a,0x42,5);w(j,0x42,5);
  for(unsigned h=0;h<k;h++){unsigned p=0x3000+64*h,xx=0xc00u+(rng()>>16)%3000u,yy=0xe00u+(rng()>>16)%3000u;unsigned floor=(h%3u)?fl:(fl+1u)&15u,flag=(h%4u)?16u:0u;l(a,p,0xff0000u+p+64u);l(j,p,0xff0000u+p+64u);w(a,p+4,flag);w(j,p+4,flag);w(a,p+32,xx);w(j,p+36,xx);w(a,p+34,yy);w(j,p+38,yy);a[p+50]=j[p+54]=(uint8_t)floor;}
  memcpy(b,a,sizeof a);ref_f_00EB5A(&x);zt_automap_actor_marker_r534(&y,0xeb5a,0,0);equal(&x,&y);assert(!memcmp(a,b,sizeof a));
  zt_automap_actor_marker_r534(&z,0xf6b0,0,1);relocate_cpu(&x,&z,0xb56u);assert(r16(a,0x42)==r16(j,0x42));assert(!memcmp(a+0x44,j+0x44,x.a[2]-0xff0044u));actor_records+=(x.a[2]-0xff0044u)/8u;
 }
 /* Preserve direct-entry semantics, including original split stack state. */
 unsigned split_cases=0;
 void (*player_ref[])(ZTCpu*)={ref_f_00E99E,ref_f_00E9FE,ref_f_00EA00};
 const unsigned pe[]={0x38,0x98,0x9a};
 for(unsigned entry=0;entry<3;entry++)for(unsigned i=0;i<1024;i++){
  memset(a,0,sizeof a);ZTCpu x=init(a,ret,n),y=x;y.ram=b;
  w(a,0xe02,rng()>>16);w(a,0xe00,rng()>>16);w(a,0x42,i%64u);a[0xeb7]=(uint8_t)(i&1u);
  if(entry){w(a,0x7800,rng()>>16);w(a,0x7802,rng()>>16);}
  memcpy(b,a,sizeof a);player_ref[entry](&x);zt_automap_player_marker_r534(&y,0xe966,pe[entry],0);equal(&x,&y);assert(!memcmp(a,b,sizeof a));split_cases++;
 }
 void (*actor_ref[])(ZTCpu*)={ref_f_00EB6E,ref_f_00EB84,ref_f_00EB96,ref_f_00EBA8};
 const unsigned ae[]={0x14,0x2a,0x3c,0x4e};
 for(unsigned entry=0;entry<4;entry++)for(unsigned i=0;i<1024;i++){
  memset(a,0,sizeof a);ZTCpu x=init(a,ret,n);x.a[0]=0xff3000u;x.d[2]=0;x.d[0]=0x1000u;x.d[1]=0x1000u;x.d[3]=0x1500u;x.d[4]=0x1000u;x.d[6]=0x0b00u;x.d[7]=0x0b00u;ZTCpu y=x;y.ram=b;
  w(a,0xde8,0x1000u);w(a,0xdea,0x1000u);w(a,0x42,i%64u);w(a,0x3004,(i&1u)?16u:0u);w(a,0x3020,0x1000u+(rng()>>16)%1024u);w(a,0x3022,0x1000u+(rng()>>16)%1024u);a[0x3032]=(uint8_t)(i&3u);
  memcpy(b,a,sizeof a);actor_ref[entry](&x);zt_automap_actor_marker_r534(&y,0xeb5a,ae[entry],0);equal(&x,&y);assert(!memcmp(a,b,sizeof a));split_cases++;
 }
 assert(split_cases==7168);printf("PASS %u retail split-entry comparisons\n",split_cases);
 /* Guard the live adapter, which does not own a full guest stack or actor context. */
 for(unsigned i=0;i<4;i++){memset(j,0,sizeof j);ZTCpu z=init(j,jul,m);l(j,0x36,0xff0544u);l(j,0x3e,0xff0044u);w(j,0x42,1);BZTAutomapDraw out={0xff0044u,0xe2f7u,100,0};uint32_t next=0xf520u;
  if(i==0)w(j,0x283a,1);
  if(i==1)j[0xee1]=1;
  if(i==2)out.queue_end=0xff0544u;
  if(i==3)out.tiles=99;
  memcpy(b,j,sizeof j);assert(bzt_automap_finish_cold(&z,&next,&out)==-2&&next==0xf520u&&!memcmp(b,j,sizeof j));}
 printf("PASS 8192 retail player (4096 optional), 8192 retail actor (%u empty), 16384 relocated BZT comparisons, %u actor marker records, 4 guard rejections\n",empty,actor_records);assert(optional==4096&&actor_records>0);free(ret);free(jul);return 0;
}
