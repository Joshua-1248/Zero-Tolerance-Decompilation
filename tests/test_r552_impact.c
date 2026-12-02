#include "bzt/bzt_actor_pool_r552.h"
#include "bzt/bzt_impact_trace_r552.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void test_pool(void){
 uint8_t *ram=calloc(65536,1),*before=malloc(65536);assert(ram&&before);ZTCpu c={0};c.ram=ram;
 WR8(&c,0xff1053,3);
 for(unsigned i=0;i<64;i++){
  uint32_t p=0;uint32_t expected=BZT_R552_POOL+i*BZT_R552_STRIDE;
  WR8(&c,expected+0x57,0xa5);WR8(&c,expected+0x34,0x7f);WR8(&c,expected+0x23,0x7f);
  assert(bzt_r552_actor_allocate(&c,&p)==1&&p==expected);
  assert(RD16(&c,p+4)==1&&RD8(&c,p+0x42)==i+1&&RD8(&c,p+0x36)==3&&RD8(&c,p+0x57)==0xa5);
  assert(!RD8(&c,p+0x34)&&!RD8(&c,p+0x23));
  assert(RD32(&c,p+0x0a)==0x1bebc&&RD32(&c,p+0x12)==0x1bebc&&RD32(&c,p+0x16)==0x1bebc&&RD32(&c,p+0x1a)==0x1c150&&RD32(&c,p+0x1e)==0x1bebc);
  assert(RD16(&c,BZT_R552_COUNT)==i+1&&bzt_r552_pool_valid(&c));
 }
 memcpy(before,ram,65536);uint32_t p=0xabcdef;assert(bzt_r552_actor_allocate(&c,&p)==0&&p==0xabcdef&&!memcmp(before,ram,65536));
 for(unsigned i=0;i<64;i++){
  uint32_t a=BZT_R552_POOL+i*BZT_R552_STRIDE,prev=i?a-BZT_R552_STRIDE:BZT_R552_HEAD;
  WR32(&c,prev,RD32(&c,a));WR16(&c,a+4,0);WR16(&c,BZT_R552_COUNT,63);WR32(&c,a,0xdeadbeef);
  assert(bzt_r552_pool_valid(&c));assert(bzt_r552_actor_allocate(&c,&p)==1&&p==a&&bzt_r552_pool_valid(&c));
  assert(RD32(&c,prev)==a&&RD32(&c,a)==(i==63?0:a+BZT_R552_STRIDE));
 }
 WR32(&c,BZT_R552_HEAD,BZT_R552_POOL+1);memcpy(before,ram,65536);p=0x123456;assert(bzt_r552_actor_allocate(&c,&p)==-1&&p==0x123456&&!memcmp(before,ram,65536));
 memset(ram,0,65536);WR16(&c,BZT_R552_COUNT,1);memcpy(before,ram,65536);assert(bzt_r552_actor_allocate(&c,&p)==-1&&!memcmp(before,ram,65536));
 memset(ram,0,65536);WR16(&c,0xff0e28,0x20);WR16(&c,0xff11b4,0x40);assert(bzt_r552_impact_record(&c,0x1000,0x1100,&p)==1);
 assert(p==BZT_R552_POOL&&RD16(&c,p+0x24)==0x1000&&RD16(&c,p+0x26)==0x1100&&RD16(&c,p+0x28)==0xffe0&&RD8(&c,p+0x38)==3&&RD32(&c,p+0x16)==0x1dc20&&RD32(&c,p+0x12)==0x1dc32);
 WR16(&c,0xff2c5c,1);memcpy(before,ram,65536);assert(bzt_r552_impact_record(&c,0,0,&p)==-1&&!memcmp(before,ram,65536));
 assert(bzt_r552_impact_update(&c,p)==-1&&!memcmp(before,ram,65536));WR16(&c,0xff2c5c,0);
 uint32_t second=0,third=0;assert(bzt_r552_impact_record(&c,0x1000,0x1100,&second)==1);assert(bzt_r552_impact_record(&c,0x1000,0x1100,&third)==1);
 uint32_t order[]={second,p,third};
 for(unsigned j=0;j<3;j++){
  uint32_t a=order[j];for(unsigned k=0;k<4;k++){
   WR8(&c,a+0x23,255);assert(bzt_r552_impact_update(&c,a)==(k<3));assert(bzt_r552_pool_valid(&c));
   assert(!RD8(&c,a+0x23)&&RD8(&c,a+0x38)==((2u-k)&255u));
   assert(RD16(&c,a+0x28)==(0xffe0u+2u*(k<3?k+1:3)));
  }
  assert(!RD32(&c,a)&&!RD16(&c,a+4)&&RD16(&c,BZT_R552_COUNT)==2-j);
 }
 free(before);free(ram);puts("PASS shared retail allocator: 64 sequential + 64 hole reuse, full and malformed pool, detached impact record and 12 update/removal calls");
}
static void test_trace(void){
 uint8_t grid[1024]={0},prop[256]={0},shape[256]={0};prop[1]=1;shape[1]=1;ZTMapCollisionR11 map={grid,1024,prop,shape};
 BZTImpactTrace552 t={0};assert(bzt_r552_trace(&map,0x1080,0x1080,256,0,&t)==0);
 grid[16*32+17]=1;assert(bzt_r552_trace(&map,0x1080,0x1080,256,0,&t)==1&&t.step==4&&t.x==0x10e0&&t.hit_x==0x1100&&t.y==0x1080);
 grid[16*32+17]=0;grid[16*32+15]=1;assert(bzt_r552_trace(&map,0x1080,0x1080,-255,0,&t)==1&&t.step==5&&t.x==0x1000&&t.hit_x==0xfe0);
 assert(bzt_r552_trace(&map,1,1,-256,0,&t)==-1);
 for(unsigned sh=1;sh<=7;sh++){
  memset(grid,1,sizeof grid);shape[1]=sh;
  for(unsigned fx=0;fx<256;fx+=17)for(unsigned fy=0;fy<256;fy+=17){
   unsigned x=0x1000+fx,y=0x1000+fy;int solid=sh==1||sh>=6||(sh==2&&fx>=fy)||(sh==3&&fx>=255-fy)||(sh==4&&fx<=fy)||(sh==5&&fx<=255-fy);
   int rc=bzt_r552_trace(&map,(int)x,(int)y,0,0,&t);assert(rc==solid);if(solid)assert(t.step==1&&t.x==(int)x&&t.y==(int)y);
  }
 }
 puts("PASS impact trace: 1792 shape fixtures, signed rounding, last-clear point, miss and out-of-window");
}
int main(int argc,char**argv){(void)argc;(void)argv;test_pool();test_trace();return 0;}
