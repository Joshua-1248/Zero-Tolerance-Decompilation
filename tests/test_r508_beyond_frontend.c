#define main r506_test_main
#include "test_r506_beyond.c"
#undef main
typedef struct {Fixture base;uint8_t zram[8192],commands[64];unsigned count,requests,releases,reset_count,delays,reads;uint16_t resets[8];int held,fail_at;unsigned writes,ymwrites,psgwrites,romreads;const uint8_t*rom;size_t size;} SoundFixture;
static uint8_t sread8(void*o,uint32_t a){SoundFixture*f=o;if(a==0xa11100){f->reads++;return f->fail_at&&f->requests>=(unsigned)f->fail_at?1:0;}if(a>=0xa00000&&a<0xa02000){assert(f->held);return f->zram[a-0xa00000];}return read8(&f->base,a);}
static uint16_t sread16(void*o,uint32_t a){return read16(&((SoundFixture*)o)->base,a);}
static uint32_t sread32(void*o,uint32_t a){return read32(&((SoundFixture*)o)->base,a);}
static void swrite8(void*o,uint32_t a,uint8_t v){SoundFixture*f=o;if(a>=0xa00000&&a<0xa02000){assert(f->held);unsigned x=a-0xa00000;f->zram[x]=v;if(f->writes++>=8192&&x>=0x1b40&&x<0x1b80){assert(f->count<sizeof f->commands);f->commands[f->count++]=v;}return;}write8(&f->base,a,v);}
static void swrite16(void*o,uint32_t a,uint16_t v){SoundFixture*f=o;if(a==0xa11100){f->held=v!=0;if(v)f->requests++;else f->releases++;return;}if(a==0xa11200){assert(f->reset_count<8);f->resets[f->reset_count++]=v;return;}write16(&f->base,a,v);}
static void swrite32(void*o,uint32_t a,uint32_t v){write32(&((SoundFixture*)o)->base,a,v);}
static void ssr(void*o,uint16_t v){sr(&((SoundFixture*)o)->base,v);}
static ZTBus sbus(SoundFixture*f){return (ZTBus){f,sread8,sread16,sread32,swrite8,swrite16,swrite32,ssr};}
static unsigned rel(const uint8_t*r,unsigned a){return (unsigned)((int)a+2+(int16_t)be16(r+a+2));}
#include "../src/bzt/bzt_sound_dispatch.h"
#include "../src/bzt/bzt_frontend_graphics.h"
/* Separate oracle: table and slot addresses from instruction operands;
 * helper opcodes from actual MOVEQ instructions, rather than C constants. */
typedef struct {unsigned pending,slot,table,flags,busy_a,busy_b, op[8];} Layout;
static Layout decode(const uint8_t*r,int big){
 unsigned e=big?0x7ace4:0x64726;Layout l={0};
 assert(be16(r+e)==0x3d40&&be16(r+e+22)==0x41fa);
 l.pending=ea(r,e+2);l.table=rel(r,e+22);
 assert(be16(r+e+78)==0x3e39);l.flags=be32(r+e+80)&65535;
 /* Class1 compares the slot and branches to channel 13. */
 unsigned c1=e+126;assert(be16(r+c1)==0x0c79);l.slot=be32(r+c1+4)&65535;
 unsigned c2=big?0x7ae12:0x64858;
 assert(be16(r+c2)==0x3e39&&be16(r+c2+14)==0x4a79&&be16(r+c2+22)==0x4a79);
 l.busy_a=be32(r+c2+16)&65535;l.busy_b=be32(r+c2+24)&65535;
 unsigned helper0=rel(r,big?0x7ad44:0x64786),helper1=rel(r,big?0x7ad4a:0x6478c),stop=rel(r,big?0x7ad7e:0x647c0),start=rel(r,big?0x7ad9a:0x647dc),commit=rel(r,big?0x7ada6:0x647e8),aux=rel(r,big?0x7ae40:0x64886),flush=rel(r,big?0x7aebe:0x64908);
 unsigned hs[]={helper0,helper1,stop,start,commit,aux,flush};for(unsigned k=0;k<7;k++){assert(r[hs[k]+4]==0x70);l.op[k]=r[hs[k]+5];}
 return l;
}
static void append(uint8_t*out,unsigned *n,unsigned *req,unsigned op,unsigned a,int second,unsigned x){out[(*n)++]=255;out[(*n)++]=(uint8_t)op;out[(*n)++]=(uint8_t)a;if(second)out[(*n)++]=(uint8_t)x;(*req)++;}
static void setup(SoundFixture*f,const Layout*l,unsigned flags,unsigned slot,unsigned busy,unsigned live,unsigned cursor){
 f->count=f->requests=f->releases=0;f->held=0;f->fail_at=0;f->writes=8192;f->base.sr=0x2500;memset(f->zram+0x1b40,0x69,64);f->zram[0x36]=(uint8_t)cursor;
 w16(f->base.ram+l->flags,flags);w16(f->base.ram+l->slot,slot);w16(f->base.ram+l->busy_a,busy&1);w16(f->base.ram+l->busy_b,busy&2);w32(f->base.ram+l->slot+2,live?0x123:0xffffffffu);w32(f->base.ram+l->slot+6,live?0x456:0x80000000u);
}
static void check(SoundFixture*f,const uint8_t*expected,unsigned n,unsigned requests,unsigned cursor,BZTSoundDispatchResult *v){assert(f->count==n&&v->queued_bytes==n&&f->requests==requests&&f->releases==requests&&v->requests==requests&&!f->held&&f->base.sr==0x2500);assert(!memcmp(f->commands,expected,n));uint8_t ring[64];memset(ring,0x69,sizeof ring);for(unsigned i=0;i<n;i++)ring[(cursor+i)&63u]=expected[i];assert(!memcmp(ring,f->zram+0x1b40,64)&&f->zram[0x36]==((cursor+n)&63u));}
static void sound_tests(const BZTProfile*p,const uint8_t*r){
 int big=p->revision==BZT_PROTOTYPE_3M;Layout l=decode(r,big);unsigned count=bzt_sound_descriptor_count(p),cases=0,total=0;SoundFixture*f=calloc(1,sizeof *f);assert(f);ZTBus b=sbus(f);BZTSoundDispatchResult v;
 for(unsigned id=0;id<count;id++){
  unsigned cls=r[l.table+id*3],a=r[l.table+id*3+1],x=r[l.table+id*3+2];
  for(unsigned flags=0;flags<16;flags++)for(unsigned slot=13;slot<=14;slot++)for(unsigned busy=0;busy<4;busy++)for(unsigned live=0;live<2;live++){
   unsigned cur=(id+flags+busy+live+slot)&63,n=0,req=0,next=slot;uint8_t expected[16];setup(f,&l,flags,slot,busy,live,cur);
   uint32_t prev13=be32(f->base.ram+l.slot+2),prev14=be32(f->base.ram+l.slot+6);
   if(cls==0&&(flags&1)){append(expected,&n,&req,l.op[0],x,0,0);append(expected,&n,&req,l.op[1],a,0,0);}
   if(cls==1&&(flags&4)){if(live)append(expected,&n,&req,l.op[2],slot,1,(slot==13?prev13:prev14));append(expected,&n,&req,l.op[3],slot,1,a);append(expected,&n,&req,l.op[4],slot,1,x);next=slot==13?14:13;if(slot==13)prev13=x;else prev14=x;}
   if((cls==2&&(flags&8)&&!busy)||(cls==3&&!(busy&2))){append(expected,&n,&req,l.op[5],15,1,x);append(expected,&n,&req,l.op[4],15,1,a);}
   uint16_t word=(uint16_t)(id|0x1200);assert(!bzt_sound_dispatch(p,r,p->size,&b,0x2500,4,word,&v));check(f,expected,n,req,cur,&v);
   assert(v.sound_class==cls&&v.first==a&&v.second==x&&be16(f->base.ram+l.pending)==word&&be16(f->base.ram+l.slot)==next&&be32(f->base.ram+l.slot+2)==prev13&&be32(f->base.ram+l.slot+6)==prev14);cases++;total+=n;
  }
  unsigned n=0,req=0;uint8_t expected[16];setup(f,&l,0,13,3,0,63);w16(f->base.ram+l.pending,id);if(cls!=1&&cls!=2)append(expected,&n,&req,l.op[6],a,0,0);assert(!bzt_sound_flush(p,r,p->size,&b,0x2500,4,&v));check(f,expected,n,req,63,&v);assert(!be16(f->base.ram+l.pending));
 }
 unsigned active=0;while(active<count&&r[l.table+3*active]!=1)active++;assert(active<count);
 for(unsigned k=1;k<=3;k++){setup(f,&l,15,13,0,1,63);f->fail_at=(int)k;assert(bzt_sound_dispatch(p,r,p->size,&b,0x2500,3,(uint16_t)active,&v)==-2&&!f->held&&f->base.sr==0x2500&&f->requests==k);}
 setup(f,&l,15,13,0,1,64);assert(bzt_sound_dispatch(p,r,p->size,&b,0x2500,3,(uint16_t)active,&v)==-4&&!f->held&&f->base.sr==0x2500);
 setup(f,&l,15,13,0,1,0);assert(bzt_sound_dispatch(p,r,p->size,&b,0x2500,3,(uint16_t)count,&v)==-3&&!f->requests);
 for(unsigned id=0;id<256;id++){setup(f,&l,15,13,0,1,1);w16(f->base.ram+l.pending,id);unsigned firstclear=ea(r,0xdc6),secondclear=ea(r,0xdca);w16(f->base.ram+firstclear,0x8888);w16(f->base.ram+secondclear,0x9999);uint32_t next=0;assert(!bzt_frontend_prefix(p,r,p->size,&b,0x2500,4,&next));assert(next==be32(r+0xdce)&&!be16(f->base.ram+firstclear)&&!be16(f->base.ram+secondclear));assert(be16(f->base.ram+l.pending)==(id<=2||id==(big?0x42:0x88)?0:id));}
 printf("PASS profile %d: %u dispatch combinations, %u queue bytes, %u flushes, 256 frontend prefixes, 5 invalid/timeout cases\n",p->revision,cases,total,count);free(f);
}
static void gwrite16(void*o,uint32_t a,uint16_t v){if(a==0xc00000){zt_native_menu_vdp_data_write(&((Fixture*)o)->vdp,v);return;}write16(o,a,v);}
static void prepare_tests(const BZTProfile*p,const uint8_t*r,const uint8_t*j){
 Fixture*f=calloc(1,sizeof *f);assert(f);ZTBus b=bus(f);b.write16=gwrite16;int big=p->revision==BZT_PROTOTYPE_3M;
 for(unsigned alternate=0;alternate<2;alternate++){
  memset(f,0,sizeof *f);zt_native_menu_vdp_reset(&f->vdp);b.write16(b.context,0xc00004,0x8f02);memset(f->vdp.vram,0x69,sizeof f->vdp.vram);memset(f->vdp.cram,0x69,sizeof f->vdp.cram);w16(f->ram+(big?0x2c66:0x2bdc),alternate?0x2100:0);
  BZTGraphicsResult out;uint32_t next=0;assert(!bzt_frontend_menu_prepare(p,r,p->size,&b,&out,&next));assert(next==(big?0x23cb8:0x55746));
  uint8_t expected[65536]={0};memcpy(expected+0x20,j+0x56068,27520);memcpy(expected+0x95c0,r+(big?0x8367c:0xaa764),64);memcpy(expected+0x9600,j+0x1544da,4800);
  for(unsigned y=0;y<28;y++)for(unsigned x=0;x<40;x++)w16(expected+0xe000+128*y+2*x,be16(j+0x557a8+2*(y*40+x))+1);
  assert(!memcmp(expected,f->vdp.vram,sizeof expected));for(unsigned k=0;k<128;k++)assert(!f->vdp.cram[k]);
  assert(f->vdp.reg[0]==4&&f->vdp.reg[1]==0x64&&f->vdp.reg[2]==0x30&&f->vdp.reg[4]==7&&f->vdp.reg[5]==0x5c&&f->vdp.reg[11]==(alternate?8:0)&&f->vdp.reg[12]==0x81&&f->vdp.reg[15]==2&&f->vdp.reg[16]==0x11);
  assert(be32(f->ram+0x6f4)==0x78000002&& !memcmp(f->ram+0x778,r+(big?0x28664:0x5cbe8),32)&&!memcmp(f->ram+0x7d8,r+(big?0x81c3c:0x6b6a0),32));
 }
 printf("PASS profile %d: two initial menu setups, 131072 exact VRAM bytes, 256 CRAM bytes, 2240 original plane-B cells, palette staging\n",p->revision);free(f);
}
static void graphics_tests(const BZTProfile*p,uint8_t*r,const uint8_t*j){
 Fixture*f=calloc(1,sizeof*f);assert(f);ZTBus b=bus(f);BZTGraphicsResult out;int big=p->revision==BZT_PROTOTYPE_3M;
 zt_native_menu_vdp_reset(&f->vdp);b.write16(b.context,0xc00004,0x8f02);
 assert(!bzt_frontend_font(p,r,p->size,&b,0,&out));assert(out.bytes==4800&&out.longwords==1200&&out.end_offset==(big?0x14d68f:0x15579a));assert(!memcmp(f->vdp.vram+(big?0x200:0x20),j+0x1544da,4800));
 memset(f->vdp.vram,0x69,sizeof f->vdp.vram);uint32_t next=0;assert(!bzt_frontend_menu_assets(p,r,p->size,&b,&out,&next));assert(out.bytes==32384&&out.longwords==8096&&next==(big?0x23c70:0x556f8));assert(out.blocks==(big?3:0));assert(!memcmp(f->vdp.vram+0x20,j+0x56068,27520));assert(!memcmp(f->vdp.vram+0x9600,j+0x1544da,4800));assert(!memcmp(f->vdp.vram+0x95c0,r+(big?0x8367c:0xaa764),64));assert(f->vdp.vram[0x1f]==0x69&&f->vdp.vram[0x6ba0]==0x69&&f->vdp.vram[0xa8c0]==0x69);
 if(big){/* malformed self-reference and truncated stream fail, not recurse forever. */unsigned at=0x14d038;uint8_t tmp[8];memcpy(tmp,r+at,8);uint8_t bad[]={1,1,1,1,0,1,1,255};memcpy(r+at,bad,sizeof bad);assert(bzt_graphics_unpack(p,r,p->size,&b,at,1,&out)==-3);memcpy(r+at,tmp,8);assert(bzt_graphics_unpack(p,r,p->size,&b,(uint32_t)p->size-1,1,&out)<0);}
 printf("PASS profile %d: 4800 font bytes, 32384 menu tile bytes, original VDP destinations and unchanged surrounding VRAM\n",p->revision);free(f);
}
int main(int argc,char**argv){assert(argc==2||argc==3);if(argc==2){const BZTProfile*p=bzt_identify_file(argv[1]);assert(p&&p->revision==BZT_PROTOTYPE_3M);uint8_t*r=load(argv[1],p->size);
 /* July start/stop helpers branch to the two-argument tail. */
 assert(be16(r+0x7a9b8)==0x202e&&be16(r+0x7a9ba)==8&&be16(r+0x7a9c0)==0x202e&&be16(r+0x7a9c2)==12);
 assert(be16(r+0x7a9d2)==0x60e0&&be16(r+0x7a9da)==0x60d8);sound_tests(p,r);free(r);return 0;}const BZTProfile*j=bzt_identify_file(argv[2]);assert(j&&j->revision==BZT_JUNE_23);uint8_t*jun=load(argv[2],j->size);for(int i=1;i<=2;i++){const BZTProfile*p=bzt_identify_file(argv[i]);assert(p&&p->revision==(BZTRevision)i);uint8_t*r=load(argv[i],p->size);sound_tests(p,r);graphics_tests(p,r,jun);prepare_tests(p,r,jun);free(r);}free(jun);return 0;}
