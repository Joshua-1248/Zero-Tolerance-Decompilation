#include "../src/bzt/bzt_render_leaves.h"
#include "r511_retail_render_reference.inc"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
/* Capture every bus write, including split longword writes. */
typedef struct {uint32_t a,v,size;} Write;
typedef struct {size_t n;Write event[66000];} Trace;
static void io(ZTCpu*c,uint32_t a,uint32_t v,unsigned size){Trace*t=c->user;assert(t->n<66000);t->event[t->n++]=(Write){a,v,size};}
static uint32_t rng=0xb511cafeu;
static uint32_t rand32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t*load(const char*path,size_t size){FILE*f=fopen(path,"rb");uint8_t*p=malloc(size);assert(f&&p&&fread(p,1,size,f)==size&&fgetc(f)==EOF);fclose(f);return p;}
static void expected(const BZTRenderLeaf*m,const ZTCpu*initial,const Trace*t){
 switch(m->retail){
 case 0x1f610:assert(t->n==66&&t->event[0].a==0xc00004&&t->event[0].v==0xc000&&t->event[1].v==0);break;
 case 0x1f62c:assert(t->n==32770&&t->event[0].a==0xc00004&&t->event[0].v==0x4000&&t->event[1].v==0);break;
 case 0x1f648:assert(t->n==18&&t->event[0].v==(0xc000u+32*(initial->d[0]&3))&&t->event[1].v==0);for(unsigned j=0;j<16;j++){unsigned a=(initial->a[0]+2*j)&65535;assert(t->event[j+2].a==0xc00000&&t->event[j+2].v==(unsigned)(initial->ram[a]*256u+initial->ram[a+1]));}break;
 case 0x1f698:case 0x1f6aa:assert(t->n==3&&t->event[0].v==(m->retail==0x1f698?0x4000u:0x4002u)&&t->event[2].v==(initial->d[0]&65535));break;
 case 0x1f750:assert(t->n==(initial->d[1]&65535));for(size_t j=0;j<t->n;j++)assert(t->event[j].a==0xc00000&&t->event[j].v==(initial->d[0]&65535));break;
 case 0x1f84e:case 0xbfe2:case 0xbffa:case 0xc1de:case 0xc1f6:case 0xc3da:case 0xc3f2:case 0xc5d6:case 0xc5ee:assert(!t->n);break;
 default:break;
 }
}
int main(int argc,char**argv){assert(argc>=2&&argc<=4);const uint8_t*retail=load(argv[1],2097152);assert(bzt_render_leaf_count()==17&&!bzt_render_leaf_at(17));Trace *t=calloc(1,sizeof* t),*u=calloc(1,sizeof*u);uint8_t *ram=malloc(65536),*a=malloc(65536),*b=malloc(65536);assert(t&&u&&ram&&a&&b);unsigned total=0,mutations=0;uint64_t writes=0,steps=0;
 for(unsigned rev=1;rev<=2;rev++){const BZTProfile*p=bzt_profile((BZTRevision)rev);int actual=argc>(int)rev+1;uint8_t*rom=actual?load(argv[rev+1],p->size):calloc(1,p->size);assert(rom);if(actual)assert(bzt_identify_file(argv[rev+1])==p);
  unsigned tests=0;for(size_t i=0;i<bzt_render_leaf_count();i++){const BZTRenderLeaf*m=bzt_render_leaf_at(i);uint32_t entry=m->beyond[rev-1];if(!actual)memcpy(rom+entry,retail+m->retail,m->bytes);else assert(!memcmp(rom+entry,retail+m->retail,m->bytes));
   for(unsigned j=0;j<(i<2?4u:256u);j++){for(unsigned k=0;k<65536;k++)ram[k]=(uint8_t)rand32();memcpy(a,ram,65536);memcpy(b,ram,65536);ZTCpu c={0};for(unsigned k=0;k<8;k++){c.d[k]=rand32();c.a[k]=rand32();}c.a[0]=0xff1000;c.a[1]=0xff3000;c.a[4]=0xff2000;c.a[7]=0xffff00;c.d[1]=(c.d[1]&0xffff0000)|(j%16+1);if(m->retail==0x1f70a){c.d[0]=(c.d[0]&0xffff0000)|(j%8+1);c.d[1]=(c.d[1]&0xffff0000)|(j%6+1);c.d[2]=64;c.a[1]=0xc000;}c.x=rand32()&1;c.n=rand32()&1;c.z=rand32()&1;c.v=rand32()&1;c.cf=rand32()&1;c.step_limit=100000;c.irq_at=INT64_MAX;c.raster_at=INT64_MAX;c.ram=ram;c.rom=retail;c.rom_len=2097152;c.io_write=io;
    ZTCpu x=c,y=c;x.ram=a;x.user=t;y.ram=b;y.user=u;y.rom=rom;y.rom_len=(uint32_t)p->size;t->n=u->n=0;references[i](&x);assert(!x.fault&&!bzt_render_leaf_run((BZTRevision)rev,entry,&y));assert(y.last_pc-entry==x.last_pc-m->retail);y.last_pc=x.last_pc;assert(t->n==u->n&&!memcmp(t->event,u->event,t->n*sizeof(Write)));assert(!memcmp(a,b,65536));expected(m,&c,t);y.ram=x.ram;y.rom=x.rom;y.rom_len=x.rom_len;y.user=x.user;assert(!memcmp(&x,&y,sizeof x));tests++;writes+=t->n;steps+=x.steps;
   }
   /* Any changed byte prevents execution and leaves all CPU state intact. */
   ZTCpu c={.ram=a,.rom=rom,.rom_len=(uint32_t)p->size,.step_limit=100000},old=c;for(unsigned k=0;k<m->bytes;k++){rom[entry+k]^=1;assert(bzt_render_leaf_run((BZTRevision)rev,entry,&c)==-3&&!memcmp(&c,&old,sizeof c));rom[entry+k]^=1;mutations++;}assert(bzt_render_leaf_run((BZTRevision)rev,0,&c)==-1&&!memcmp(&c,&old,sizeof c));
  }printf("PASS profile %u: %u CPU/RAM/bus comparisons (%s ROM)\n",rev,tests,actual?"actual prototype":"retail-span fixture");total+=tests;free(rom);
 }
 printf("PASS %u comparisons; %llu original instruction steps; %llu ordered bus writes; %u corrupted-span rejections\n",total,(unsigned long long)steps,(unsigned long long)writes,mutations);free((void*)retail);free(t);free(u);free(ram);free(a);free(b);return 0;
}
