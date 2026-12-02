#define main r506_test_main
#include "test_r506_beyond.c"
#undef main
#include "../src/bzt/bzt_frontend_menu.h"
#include "../src/bzt/bzt_frontend_graphics.h"
static void gwrite(void*o,uint32_t a,uint16_t v){if(a==0xc00000){zt_native_menu_vdp_data_write(&((Fixture*)o)->vdp,v);return;}write16(o,a,v);}
static void fade_tests(const BZTProfile*p,const uint8_t*r){
 int big=p->revision==BZT_PROTOTYPE_3M;unsigned e=big?0x22010:0x1c5c4;
 assert(be16(r+e)==0x7000&&be16(r+e+2)==0x7a3f&&be16(r+e+18)==0x48e7);
 unsigned black=be32(r+e+28),stage=ea(r,e+38);assert(stage==0x6f8);for(unsigned k=0;k<32;k++)assert(!r[black+k]);
 Fixture*f=calloc(1,sizeof *f);assert(f);ZTBus b=bus(f);b.write16=gwrite;unsigned cases=0,frames=0,words=0;
 for(unsigned out=0;out<2;out++)for(unsigned count=16;count<=64;count+=48)for(unsigned delay=1;delay<=4;delay++)for(unsigned seed=0;seed<32;seed++){
  memset(f,0,sizeof *f);zt_native_menu_vdp_reset(&f->vdp);b.write16(b.context,0xc00004,0x8f02);memset(f->vdp.cram,0xaa,128);
  uint16_t target[64],work[64],cram[64];unsigned max=0;
  for(unsigned i=0;i<64;i++){unsigned a=seed?((i+seed)&7):0,b0=seed?((i*3+seed*2)&7):0,c=seed?((i*5+seed*3)&7):0;target[i]=(uint16_t)(a*512+b0*32+c*2);w16(f->ram+0x778+2*i,target[i]);work[i]=out?target[i]:0;cram[i]=i<16?work[i]:0xaaaa;if(i<count){if(a>max)max=a;if(b0>max)max=b0;if(c>max)max=c;}}
  BZTFade s;assert(!bzt_fade_begin(p,r,p->size,&b,0xff0778,count,delay,out,&s));unsigned ticks=max?max:1,updates=0;
  for(unsigned t=1;t<=ticks*delay;t++){
   if(t%delay==0){unsigned k=t/delay;for(unsigned i=0;i<count;i++){unsigned a=(target[i]>>9)&7,b0=(target[i]>>5)&7,c=(target[i]>>1)&7;unsigned vals[3]={a,b0,c};for(unsigned j=0;j<3;j++)vals[j]=out?(vals[j]>k?vals[j]-k:0):(vals[j]<k?vals[j]:k);work[i]=(uint16_t)(vals[0]*512+vals[1]*32+vals[2]*2);}if(k<ticks){memcpy(cram,work,count*2);updates++;}else if(out)memset(cram,0,sizeof cram);}
   assert(bzt_fade_vblank(&b,&s)==(t==ticks*delay));assert(s.frames==t&&s.updates==updates);
   for(unsigned i=0;i<64;i++){assert(be16(f->ram+stage+2*i)==work[i]);assert(be16(f->vdp.cram+2*i)==cram[i]);words+=2;}frames++;
  }assert(bzt_fade_vblank(&b,&s)==1);cases++;
 }
 memset(f,0,sizeof *f);zt_native_menu_vdp_reset(&f->vdp);b.write16(b.context,0xc00004,0x8f02);BZTFade s;BZTGraphicsResult g;uint32_t next;
 assert(!bzt_frontend_menu_prepare(p,r,p->size,&b,&g,&next));assert(!bzt_fade_begin(p,r,p->size,&b,0xff0778,64,4,0,&s));int rc;do{rc=bzt_fade_vblank(&b,&s);}while(!rc);assert(rc==1);assert(!bzt_menu_after_fade(p,r,p->size,&b));unsigned src=big?0x836dc:0xaa7c4;for(unsigned i=0;i<16;i++)assert(be16(f->vdp.cram+32+2*i)==(be16(r+src+2*i)&0xeee));assert(!be16(f->ram+(big?0x2a4e:0x29c6))&&!be16(f->ram+(big?0x1056:0x1050)));
 /* Full native menu text and cursor, compare raw name table and SAT
  * to separate ROM-derived expected VRAM (not the new text routine). */
 unsigned textpc=big?0x7b552:0x64faa;unsigned glyph=textpc+8+(int16_t)be16(r+textpc+8);unsigned labelbase=big?0x23cf6:0x5578a;
 uint8_t expected[65536];memcpy(expected,f->vdp.vram,65536);
 const unsigned labeloff[]={0,15,21},dest[]={0xc5aa,0xc730,0xc830};
 for(unsigned j=0;j<3;j++)for(unsigned row=0;row<2;row++)for(unsigned c=0;r[labelbase+labeloff[j]+c];c++)w16(expected+dest[j]+128*row+2*c,be16(r+glyph+4*(r[labelbase+labeloff[j]+c]-32)+2*row));
 for(unsigned sel=0;sel<2;sel++){assert(!bzt_menu_draw_choices(p,r,p->size,&b,sel));w16(expected+0xb800,0xf4+16*sel);w16(expected+0xb802,0x400);w16(expected+0xb804,0xa4ae);w16(expected+0xb806,0x128);assert(!memcmp(expected,f->vdp.vram,65536));}
 printf("PASS profile %d: 131072 exact menu VRAM bytes including original labels and SAT cursor\n",p->revision);
 printf("PASS profile %d: %u fade cases, %u VBlanks, %u palette/staging word comparisons; actual menu fade and final group upload\n",p->revision,cases,frames,words);free(f);
}
static void input_tests(const BZTProfile*p){
 Fixture*f=calloc(1,sizeof *f);assert(f);ZTBus b=bus(f);int big=p->revision==BZT_PROTOTYPE_3M;unsigned sel=big?0x2a4c:0x29c4,rep=big?0x1058:0x1052;BZTMenuInput v;
 assert(!bzt_menu_input_begin(p,&b));assert(!be16(f->ram+sel)&&be16(f->ram+0x6d8)==900);
 unsigned cases=0;
 for(unsigned selection=0;selection<2;selection++)for(unsigned cur=0;cur<256;cur++)for(unsigned prev=0;prev<256;prev++){
  w16(f->ram+sel,selection);w16(f->ram+0x874,0x5555);w16(f->ram+0x6dc,1);w16(f->ram+0x6d8,900);f->ram[0x2e]=cur;f->ram[0x32]=prev;f->ram[rep]=f->ram[rep+1]=0;
  assert(!bzt_menu_input_tick(p,&b,&v));unsigned edge=cur&~prev,move=!!(edge&3),confirm=!move&&!!(edge&0xf0);assert(v.moved==(int)move&&v.confirmed==(int)confirm&&v.selection==(selection^move));assert(be16(f->ram+sel)==v.selection);unsigned start=p->revision==BZT_PROTOTYPE_3M?!selection:selection;assert(be16(f->ram+0x874)==(confirm?(start?1:2):0x5555));assert(be16(f->ram+0x6dc)==(confirm&&start?0:1));assert(be16(f->ram+0x6d8)==((cur&0xff)?900:899));cases++;
 }
 for(unsigned direction=0;direction<2;direction++){assert(!bzt_menu_input_begin(p,&b));f->ram[0x2e]=1u<<direction;f->ram[0x32]=0;f->ram[rep]=f->ram[rep+1]=0;assert(!bzt_menu_input_tick(p,&b,&v)&&v.moved&&v.selection==1);f->ram[0x32]=f->ram[0x2e];for(unsigned tick=1;tick<=45;tick++){assert(!bzt_menu_input_tick(p,&b,&v));assert(v.moved==(tick>=21&&(tick-21)%8==0));}f->ram[0x2e]=0;assert(!bzt_menu_input_tick(p,&b,&v)&&!f->ram[rep+direction]);}
 printf("PASS profile %d: %u menu edge combinations and 90 repeat ticks\n",p->revision,cases);free(f);
}
int main(int argc,char**argv){assert(argc==2||argc==3);for(int i=1;i<argc;i++){const BZTProfile*p=bzt_identify_file(argv[i]);assert(p);uint8_t*r=load(argv[i],p->size);fade_tests(p,r);input_tests(p);free(r);}return 0;}
