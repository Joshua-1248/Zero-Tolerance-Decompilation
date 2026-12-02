#include "native_shared_postray_r530.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../verification/r530/retail_backdrop_reference.inc"
static uint32_t seed=0x530u;
static uint32_t rng(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void putw(uint8_t*p,unsigned v){p[0]=v>>8;p[1]=v;}
static void putl(uint8_t*p,uint32_t v){putw(p,v>>16);putw(p+2,v);}
static uint8_t *load(const char*p,size_t n){FILE*f=fopen(p,"rb");assert(f);uint8_t*r=malloc(n);assert(r&&fread(r,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return r;}
static ZTCpu cpu(uint8_t*r,const uint8_t*rom,unsigned len){ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.step_limit=40000;for(unsigned i=0;i<8;i++)c.d[i]=rng();c.x=rng()&1;return c;}
static void equal(const ZTCpu*a,const ZTCpu*b){assert(!a->fault&&!b->fault);assert(!memcmp(a->d,b->d,sizeof a->d)&&!memcmp(a->a,b->a,sizeof a->a));assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf);assert(a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);assert(!memcmp(a->ram,b->ram,65536));}
int main(int argc,char**argv){assert(argc==3);uint8_t*rom=load(argv[1],2097152),*bzt=load(argv[2],3145728),*r=malloc(65536),*s=malloc(65536),*b=malloc(65536);assert(r&&s&&b);
 const ZTBackdropLayout retail={0x7f92,-18138,-7898,-7642},july={0x78bc,-7606,2634,2890};
 for(unsigned k=0;k<1024;k++){
  for(unsigned i=0;i<65536;i++)r[i]=(uint8_t)rng();
  for(unsigned i=0;i<128;i++)putw(r+0x6126+2*i,k==0?0:k==1?1:(rng()%4?0:rng()|1u));
  memcpy(s,r,65536);ZTCpu x=cpu(r,rom,2097152),y=x;y.ram=s;zt_backdrop_fill(&x,retail,0);ref_fill(&y);equal(&x,&y);
  memset(b,0x87,65536);memcpy(b+0x624a,s+0x3926,10240);memcpy(b+0x8a4a,s+0x6126,256);memcpy(b+0x8b4a,s+0x6226,160);
  /* Restore a fresh random initial raster in both layouts. For July,
     independently verify that only zero-depth columns are copied. */
  for(unsigned i=0;i<10240;i++)b[0x624a+i]=(uint8_t)rng();
  uint8_t initial[10240];memcpy(initial,b+0x624a,sizeof initial);ZTCpu z=cpu(b,bzt,3145728);zt_backdrop_fill(&z,july,0);assert(!z.fault);
  for(unsigned col=0;col<128;col++)for(unsigned row=0;row<80;row++){
   unsigned off=(col/4)*320+row*4+(col%4);int hit=b[0x8a4a+2*col]||b[0x8a4b+2*col];unsigned expected=hit?initial[off]:b[0x8b4a+(col%2?0:80)+row];assert(b[0x624a+off]==expected);
  }
  /* Split entry after second depth test, with randomized remaining groups. */
  for(unsigned i=0;i<65536;i++)r[i]=(uint8_t)rng();
  for(unsigned i=0;i<128;i++)putw(r+0x6126+2*i,rng()%2?0:1);
  memcpy(s,r,65536);x=cpu(r,rom,2097152);x.a[0]=0xff3927;x.a[4]=0xff612a;x.a[5]=0xff6226;x.d[1]=(x.d[1]&0xffff0000u)|31;x.z=(r[0x6128]==0&&r[0x6129]==0);y=x;y.ram=s;zt_backdrop_fill(&x,retail,1);ref_split(&y);equal(&x,&y);
 }
 /* Each possible tile property, varying lookup index and 16-bit restore. */
 for(unsigned k=0;k<65536;k++){
  unsigned tile=k>>8,prop=k&255;putl(r+0xe12,0xff8000);putl(b+0xe20,0xff8000);r[0x8000]=b[0x8000]=tile;r[0x7bc6+tile]=b[0xa4ea+tile]=prop;
  ZTCpu x=cpu(r,rom,2097152),y=x;y.ram=b;y.rom=bzt;y.rom_len=3145728;int a=0,j=0;zt_postray_select(&x,(ZTPostRayLayout){0xbb4e,0xbb90,-29166,-1082},&a);zt_postray_select(&y,(ZTPostRayLayout){0xc268,0xc2aa,-29152,9450},&j);assert(!x.fault&&!y.fault&&a==j&&a==(rom[0xbb90+prop]!=0)&&x.d[0]==y.d[0]&&x.cycles==y.cycles&&x.steps==y.steps&&x.z==y.z&&x.n==y.n);
  unsigned delta=rng()&65535,height=rng()&65535;putw(r+0x116e,delta);putw(b+0x11b4,delta);putw(r+0xe1a,height);putw(b+0xe28,height);zt_postray_restore(&x,0xbb6c,-28306,-29158);zt_postray_restore(&y,0xc286,-28236,-29144);assert(!x.fault&&!y.fault&&x.d[0]==y.d[0]&&x.x==y.x&&x.cf==y.cf&&x.z==y.z&&x.n==y.n&&x.v==y.v);assert(RD16(&x,0xff0e1a)==(uint16_t)(height+delta)&&RD16(&y,0xff0e28)==(uint16_t)(height+delta));
 }
 /* Signed arithmetic-shift and wrapping at the original camera wrapper. */
 for(unsigned k=0;k<65536;k++){
  unsigned t0=k,t1=rng()&65535,x0=rng()&65535,y0=rng()&65535;putw(r+0xe00,t0);putw(r+0xe02,t1);putw(r+0xdec,x0);putw(r+0xdee,y0);memcpy(s,r,65536);
  ZTCpu x=cpu(r,rom,2097152),y=x;y.ram=s;zt_render_camera_offset(&x,0xb9a6,-29184,-29204,0);ref_camera_in(&y);equal(&x,&y);
  putw(b+0xe0e,t0);putw(b+0xe10,t1);putw(b+0xdfa,x0);putw(b+0xdfc,y0);ZTCpu z=cpu(b,bzt,3145728);zt_render_camera_offset(&z,0xc0b4,-29170,-29190,0);assert(!z.fault&&RD16(&z,0xff0dfa)==RD16(&x,0xff0dec)&&RD16(&z,0xff0dfc)==RD16(&x,0xff0dee));
  zt_render_camera_offset(&x,0xb9bc,-29184,-29204,1);ref_camera_out(&y);equal(&x,&y);zt_render_camera_offset(&z,0xc0ca,-29170,-29190,1);assert(!z.fault&&RD16(&z,0xff0dfa)==x0&&RD16(&z,0xff0dfc)==y0);
 }
 puts("PASS 65536 retail camera offset/restore comparisons and 65536 July relocated camera round trips");
 puts("PASS 1024 retail full and 1024 split backdrop state comparisons, 1024 July full raster fixtures, 65536 cross-ROM property/height cases");free(rom);free(bzt);free(r);free(s);free(b);return 0;}
