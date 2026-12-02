#include "native_shared_counter_r536.h"
#include "native_original_counter_1e00e.h"
#include "../verification/r536/retail_count_reference.inc"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t rng=0x536536u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t *load(const char *p,size_t n){FILE*f=fopen(p,"rb");assert(f);uint8_t*r=malloc(n);assert(r&&fread(r,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return r;}
static void fresh(ZTCpu*c,uint8_t*r){memset(c,0,sizeof *c);c->ram=r;c->a[6]=0xff8000u;c->a[7]=0xfffff0u;c->step_limit=32768;for(unsigned i=0;i<8;i++)c->d[i]=rnd();SR_SET(c,rnd());}
static void state(ZTCpu*a,ZTCpu*b,int relocated){assert(!a->fault&&!b->fault);assert(!memcmp(a->d,b->d,sizeof a->d));for(unsigned j=0;j<8;j++){uint32_t expected=a->a[j];if(relocated&&j==0)expected+=0xa5fa-0x7cd6;if(relocated&&j==1)expected+=0xa4ea-0x7bc6;assert(b->a[j]==expected);}assert(SR_GET(a)==SR_GET(b)&&a->steps==b->steps&&a->cycles==b->cycles);assert(b->last_pc==(relocated?a->last_pc-0x57e18u+0x293eau:a->last_pc));}
typedef struct {unsigned n,busy;uint32_t a[3],v[3];} BusLog;
static uint16_t busy(void*o,uint32_t a){assert(a==0xff0002);return (uint16_t)((BusLog*)o)->busy;}
static void write32(void*o,uint32_t a,uint32_t v){BusLog*l=o;assert(l->n<3);l->a[l->n]=a;l->v[l->n++]=v;}
static void write16(void*o,uint32_t a,uint16_t v){write32(o,a,v);}
int main(int argc,char**argv){assert(argc==3);uint8_t*z=load(argv[1],2097152),*b=load(argv[2],3145728);const unsigned edits[]={2,8,16,20,56,64,70};const unsigned rw[]={0xa72a,0xa4e8,0xa4ea,0x32,0xa72a,0xfcd6,0xfbc6},bw[]={0xaa74,0xa83a,0xa83c,0x36,0xaa74,0x25fa,0x24ea};
 for(unsigned i=0;i<124;i+=2){unsigned t=z[0x57e18+i]*256u+z[0x57e19+i],u=b[0x293ea+i]*256u+b[0x293eb+i];unsigned found=0;for(unsigned j=0;j<7;j++)if(i==edits[j]){assert(t==rw[j]&&u==bw[j]);found=1;}if(!found)assert(t==u);}
 for(unsigned i=0;i<60;i+=2){unsigned t=z[0x1e00e + i]*256u+z[0x1e00f+i],u=b[0x209fe + i]*256u+b[0x209ff+i];if(i==0x26||i==0x30){assert(t==0xe58e&&u==0xe52f);}else assert(t==u);}
 uint8_t*ra=calloc(1,65536),*rb=calloc(1,65536),*rc=calloc(1,65536);assert(ra&&rb&&rc);ZTCpu a,t,u;
 for(unsigned i=0;i<4096;i++){
  memset(ra,0,65536);memset(rc,0,65536);fresh(&a,ra);unsigned floor=i%5,actors=(i>>2)%48,walk=actors?1+rnd()%actors:0;unsigned expected=0;
  /* Exercise thresholds, unsigned comparisons, saturation and early chain end. */
  for(unsigned j=0;j<256;j++){unsigned prop=(i%4==0)?0:(i%4==1?41:(rnd()&255u));ra[0x7bc6+j]=rc[0xa4ea+j]=(uint8_t)prop;}
  for(unsigned j=0;j<1024;j++){unsigned tile=rnd()&255u;ra[0x7cd6+floor*1024+j]=rc[0xa5fa+floor*1024+j]=(uint8_t)tile;unsigned prop=ra[0x7bc6+tile];expected+=((prop>=41&&prop<=43)||(prop>=101&&prop<=107));}
  WR16(&a,0xff272a,floor);WR16(&a,0xff24e8,actors);WR32(&a,0xff24ea,actors?0xff4000u:0);u=a;u.ram=rc;WR16(&u,0xff2a74,floor);WR16(&u,0xff283a,actors);WR32(&u,0xff283c,actors?0xff4000u:0);
  for(unsigned j=0;j<walk;j++){unsigned ad=0xff4000u+64*j,fl=rnd()%6,flags=rnd()&31u;WR32(&a,ad,j+1<walk?ad+64:0);WR32(&u,ad,j+1<walk?ad+64:0);WR16(&a,ad+4,flags);WR16(&u,ad+4,flags);WR8(&a,ad+50,fl);WR8(&u,ad+54,fl);expected+=(fl==floor&&(flags&20)==20);}
  memcpy(rb,ra,65536);t=a;t.ram=rb;reference_count(&a);zt_shared_floor_count(&t,0x57e18u,-22742,-23320,-23318,50,-810,-1082);state(&a,&t,0);assert(!memcmp(ra,rb,65536));zt_shared_floor_count(&u,0x293eau,-21900,-22470,-22468,54,9722,9450);state(&a,&u,1);assert((a.d[6]&65535u)==(expected>99?99:expected));
 }
 for(unsigned i=0;i<100;i++)for(unsigned g=0;g<2;g++){BusLog log={0};ZTBus bus={.context=&log,.read16=busy,.write16=write16,.write32=write32};unsigned base=g?0xe52f:0xe58e;assert(!zt_native_original_counter_draw(&bus,i,base));assert(log.n==3&&log.a[0]==0xc00004&&log.v[0]==0x44820003&&log.a[1]==0xc00000&&log.v[1]==base+i/10&&log.a[2]==0xc00000&&log.v[2]==base+i%10);log.n=0;log.busy=1;assert(zt_native_original_counter_draw(&bus,i,base)==-2&&!log.n);}
 puts("PASS 4096 exact retail and 4096 relocated BZT full-state count comparisons; 200 decimal HUD bus sequences and 200 busy rejections; original ROM operands verified");free(ra);free(rb);free(rc);free(z);free(b);return 0;
}
