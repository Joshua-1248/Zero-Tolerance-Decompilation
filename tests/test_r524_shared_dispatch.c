#include "native_shared_dispatch_r524.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Test-only dispatcher stub: preserve the indirect call stack contract,
 * record actual ROM table target. Callback raster semantics have separate
 * independent cross-ROM tests. */
static void module_dispatch(ZTCpu*c,uint32_t tgt){*(uint32_t*)c->user=tgt;c->a[7]+=4;}
static void retail_reference(ZTCpu*c){goto L_00CE28;
#include "../verification/r524/retail_dispatch_reference.inc"
}
static void july_reference(ZTCpu*c){goto L_00CE28;
#include "../verification/r524/july_dispatch_reference.inc"
}
static void shared(ZTCpu*c,int july){
 unsigned path;zt_shared_dispatch_prefix_r524(c,july);if(c->fault)return;
 zt_shared_dispatch_prepare_r524(c,july,&path);if(c->fault)return;
 if(path==ZT_SPAN_NORMAL){
  STEP(c,zt_dispatch_pc_r524(0xce64,july),16);
  PUSH32(c,zt_dispatch_pc_r524(0xce66,july));module_dispatch(c,c->a[3]);if(c->fault)return;
  zt_shared_dispatch_normal_return_r524(c,july);
 }else if(path==ZT_SPAN_CULLED)zt_shared_dispatch_culled_r524(c,july);
 else zt_shared_dispatch_close_r524(c,july);
 if(!c->fault)zt_shared_dispatch_restore_r524(c,july);
}
static uint32_t rng=0x524d652;static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t*readrom(const char*name,size_t n){FILE*f=fopen(name,"rb");uint8_t*b=malloc(n);assert(f&&b&&fread(b,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return b;}
int main(int argc,char**argv){assert(argc==3);uint8_t*roms[]={readrom(argv[1],2097152),readrom(argv[2],3145728)};
 static uint8_t r[65536],e[65536];
 for(unsigned july=0;july<2;july++){
  unsigned normal=0,close=0,culled=0;
  for(unsigned i=0;i<32768;i++){
   memset(r,(int)(rnd()&255),sizeof r);ZTCpu c={0};c.ram=r;c.rom=roms[july];c.rom_len=july?3145728:2097152;c.step_limit=2048;
   uint32_t ct=0,et=0;c.user=&ct;
   for(unsigned q=0;q<8;q++)c.d[q]=rnd();
   c.x=rnd()&1;c.n=rnd()&1;c.z=rnd()&1;c.v=rnd()&1;c.cf=rnd()&1;
   unsigned h=i%3==0?rnd()%81:i%3==1?81+rnd()%32687:rnd()%512;
   unsigned prior=i%3==2?h+1:h?rnd()%(h+1):0;
   c.d[2]=(h<<8)|(rnd()&255);c.a[0]=0xff4000+(i&3);c.a[1]=0x13000+(rnd()%4096);c.a[2]=0x14000+(rnd()%4096);
   c.a[4]=0xffa000;c.a[5]=(july?0xff8b4a:0xff6226)+(i%3)*80;c.a[6]=0xff8000;c.a[7]=0xfffffcu;
   WR16(&c,c.a[4],prior);WR32(&c,c.a[6]-29014+(july?42:0),july?0x3d60:0x4436);
   memcpy(e,r,65536);ZTCpu d=c;d.ram=e;d.user=&et;
   if(july)july_reference(&d);else retail_reference(&d);shared(&c,july);
   assert(!c.fault&&!d.fault&&c.a[7]==0xfffffcu&&d.a[7]==c.a[7]);
   assert(ct==et&&!memcmp(r,e,65536)&&!memcmp(c.d,d.d,sizeof c.d)&&!memcmp(c.a,d.a,sizeof c.a));
   assert(c.x==d.x&&c.n==d.n&&c.z==d.z&&c.v==d.v&&c.cf==d.cf&&c.steps==d.steps&&c.cycles==d.cycles&&c.last_pc==d.last_pc);
   if(h<prior)culled++;else if(h<=80)normal++;else close++;
  }
  printf("PASS %s 32768 complete dispatcher state comparisons (%u normal, %u close, %u culled)\n",july?"July":"retail",normal,close,culled);
 }
 free(roms[0]);free(roms[1]);return 0;
}
