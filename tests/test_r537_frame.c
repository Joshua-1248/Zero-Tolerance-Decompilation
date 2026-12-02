#include "native_shared_frame_r537.h"
#include "../verification/r537/retail_frame_reference.inc"
#include "../verification/r537/retail_anim_reference.inc"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t rng=0x537537u;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t *load(const char*p,size_t n){FILE*f=fopen(p,"rb");assert(f);uint8_t*r=malloc(n);assert(r&&fread(r,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return r;}
static void fresh(ZTCpu*c,uint8_t*r){memset(c,0,sizeof *c);c->ram=r;c->a[6]=0xff8000u;c->a[7]=0xfffff0u;c->step_limit=4096;for(unsigned i=0;i<8;i++)c->d[i]=rnd();SR_SET(c,rnd());}
static void same(ZTCpu*a,ZTCpu*b){assert(!a->fault&&!b->fault);assert(!memcmp(a->d,b->d,sizeof a->d)&&!memcmp(a->a,b->a,sizeof a->a));assert(SR_GET(a)==SR_GET(b)&&a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);assert(!memcmp(a->ram,b->ram,65536));}
static void verify_rom(const uint8_t*z,const uint8_t*b){assert(!memcmp(z+0x1634,b+0x16a4,14));assert(!memcmp(z+0x23d2,b+0x22b6,48));assert(!memcmp(z+0x7a0,b+0x7a0,94));for(unsigned i=0;i<18;i++)if(i!=3&&i!=9)assert(z[0x15f8+i]==b[0x1672+i]);assert(z[0x15fb]==0x28&&b[0x1675]==0x52&&z[0x1601]==0x6e&&b[0x167b]==0xb4);}
int main(int argc,char**argv){assert(argc==3);uint8_t*z=load(argv[1],2097152),*b=load(argv[2],3145728);verify_rom(z,b);uint8_t*ra=calloc(1,65536),*rb=calloc(1,65536),*rc=calloc(1,65536);assert(ra&&rb&&rc);ZTCpu a,t,u;
 for(unsigned i=0;i<65536;i++){
  fresh(&a,ra);unsigned base=i,height=rnd()&65535;WR16(&a,0xff1028,base);WR16(&a,0xff116e,height);memcpy(rb,ra,65536);t=a;t.ram=rb;u=a;u.ram=rc;WR16(&u,0xff1052,base);WR16(&u,0xff11b4,height);
  ref_scroll(&a);zt_shared_frame_scroll(&t,0x15f8,-28632,-28306);same(&a,&t);zt_shared_frame_scroll(&u,0x1672,-28590,-28236);assert(!u.fault&&!memcmp(a.d,u.d,sizeof a.d)&&SR_GET(&a)==SR_GET(&u)&&a.steps==u.steps&&a.cycles==u.cycles&&u.last_pc-a.last_pc==0x7au);int h=(int16_t)height;int q=h>=0?h/32:-((-h+31)/32);assert((a.d[2]&65535u)==((base*4u+(unsigned)q-32u)&65535u));
 }
 for(unsigned i=0;i<4096;i++){
  fresh(&a,ra);memcpy(rb,ra,65536);t=a;t.ram=rb;ref_reset(&a);zt_shared_frame_sprite_reset(&t,0x1634);same(&a,&t);assert(RD16(&a,0xff0042)==1&&RD32(&a,0xff003e)==0xff0044);
  fresh(&a,ra);unsigned tick=rnd()&65535,count=rnd()&65535;WR16(&a,0xff0eb6,tick);WR16(&a,0xffbcd6,count);memcpy(rb,ra,65536);t=a;t.ram=rb;u=a;u.ram=rc;WR16(&u,0xff0ee0,tick);WR16(&u,0xffa9fc,count);ref_tick(&a);zt_shared_frame_tick_prefix(&t,0x23c2,-29002,15574,-7226);same(&a,&t);zt_shared_frame_tick_prefix(&u,0x22a6,-28960,10748,3306);assert(!u.fault&&!memcmp(a.d,u.d,sizeof a.d)&&SR_GET(&a)==SR_GET(&u)&&a.steps==u.steps&&a.cycles==u.cycles);assert(u.a[0]==0xffa9fc&&u.a[1]==0xff8cea&&RD16(&u,0xff0ee0)==(uint16_t)(tick+1));
 }
 for(unsigned i=0;i<8192;i++){
  memset(ra,0,65536);memset(rc,0,65536);fresh(&a,ra);a.a[0]=0xff4000;a.a[1]=0xff6000;unsigned records=1+i%12;
  /* Original animation record length, timer, reload, data pointer, two
   * writes and terminal signed word. Vary expired and nonexpired timers. */
  for(unsigned j=0;j<records;j++){unsigned ad=0xff4000+20*j;WR16(&a,ad,20);WR8(&a,ad+2,1+rnd()%4);WR8(&a,ad+3,1+rnd()%255);WR16(&a,ad+4,6);WR16(&a,ad+6,4*j);WR16(&a,ad+8,rnd());WR16(&a,ad+10,4*j+2);WR16(&a,ad+12,rnd());WR16(&a,ad+14,0xffff);WR16(&a,ad+16,6);}
  a.d[3]=(a.d[3]&0xffff0000u)|20u;memcpy(rb,ra,65536);memcpy(rc,ra,65536);t=a;t.ram=rb;u=a;u.ram=rc;
  f_0023D8(&a);zt_shared_frame_anim_loop(&t,0x23d2,6,1);same(&a,&t);zt_shared_frame_anim_loop(&u,0x22b6,6,0);assert(!u.fault&&!memcmp(a.d,u.d,sizeof a.d)&&!memcmp(ra,rc,65536)&&SR_GET(&a)==SR_GET(&u));assert(a.a[7]==u.a[7]+4&&a.steps==u.steps+1&&a.cycles==u.cycles+16);for(unsigned j=0;j<7;j++)assert(a.a[j]==u.a[j]);
 }
 puts("PASS 65536 exact retail + 65536 relocated BZT scroll states; 4096 queue resets; 4096 retail + 4096 BZT tick prefixes; 8192 retail + 8192 BZT animation lists; original ROM bytes verified");free(ra);free(rb);free(rc);free(z);free(b);return 0;}
