#include "../src/bzt/bzt_map.h"
#include "../src/bzt/bzt_startup.h"
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned be16(const uint8_t*p){return (unsigned)p[0]*256u+p[1];}
static uint32_t be32(const uint8_t*p){return (uint32_t)be16(p)*65536u+be16(p+2);}
static void w16(uint8_t*p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static void w32(uint8_t*p,uint32_t v){w16(p,v>>16);w16(p+2,v);}
static unsigned ea(const uint8_t*r,size_t off){return (unsigned)(0x8000+(int16_t)be16(r+off));}
static uint8_t*load(const char*path,size_t size){uint8_t*r=malloc(size);FILE*f=fopen(path,"rb");assert(r&&f&&fread(r,1,size,f)==size&&fgetc(f)==EOF);fclose(f);return r;}
/* Map oracle derives the actual immediate displacements from the original
 * ROM instruction operands. It does not use the C map layout table. */
static void map_reference(const BZTProfile*p,const uint8_t*r,unsigned index,uint8_t*ram,unsigned*floor_count,unsigned*cell_count){
 unsigned entry=p->revision==BZT_PROTOTYPE_3M?0x971a8u:0xb94a4u;
 unsigned e=entry;assert(be16(r+e)==0x3d40&&be16(r+e+4)==0xe548&&be16(r+e+6)==0x41fa);
 unsigned table=(unsigned)((int)e+8+(int16_t)be16(r+e+8));uint32_t base=be32(r+table+4*index);unsigned hdr=be16(r+e+18);
 assert(!memcmp(r+base+hdr-4,"ZMAP",4));w16(ram+ea(r,e+2),index);
 unsigned src=base+hdr;
 for(unsigned i=0;i<3;i++){unsigned ins=e+20+i*14;assert(be16(r+ins)==0x43ee&&be16(r+ins+4)==0x3e3c&&be16(r+ins+8)==0x22d8);unsigned n=(be16(r+ins+6)+1u)*4u;memcpy(ram+ea(r,ins+2),r+src,n);src+=n;}
 assert(be16(r+e+62)==0xd0fc);src+=be16(r+e+64);
 /* Loader's loop copies each length word plus its length-2 payload, including sentinel. */
 unsigned aux=ea(r,e+68);unsigned cursor=aux;
 do{unsigned len=be16(r+src);w16(ram+cursor,len);cursor+=2;src+=2;if(!len)break;for(unsigned i=2;i<len;i++)ram[cursor++]=r[src++];}while(1);
 unsigned rev=ea(r,e+88),prop=ea(r,e+98);
 for(int i=255;i>=0;i--){unsigned t=0;while(t<256&&ram[prop+t]!=(uint8_t)i)t++;ram[rev+(unsigned)i]=(uint8_t)t;}
 unsigned clear=ea(r,e+118);memset(ram+clear,0,4*(be16(r+e+122)+1u));
 /* Both variants share prefix through descriptor copies. */
 unsigned ptr=ea(r,e+144),cnt=ea(r,e+150);w32(ram+ptr,base);unsigned count=be16(r+base);w16(ram+cnt,count);
 unsigned dims=ea(r,e+162),offs=ea(r,e+166);
 for(unsigned i=0;i<32;i++){w16(ram+dims+2*i,be16(r+base+2+i*4));w16(ram+offs+2*i,be16(r+base+4+i*4));}
 w16(ram+ea(r,e+190),be16(r+base+130));w16(ram+ea(r,e+196),be16(r+base+132));
 /* Find the pack-loop signature in the verified routine, not in arbitrary ROM. */
 unsigned pack=0;for(unsigned i=e+190;i<e+300;i+=2)if(be16(r+i)==0x47ee&&be16(r+i+4)==0x3e2e&&be16(r+i+8)==0x5347){pack=i;break;}assert(pack);
 if(p->revision==BZT_PROTOTYPE_3M){unsigned tail=be16(r+base+134);w16(ram+ea(r,e+202),tail);unsigned dest=ea(r,e+214);w16(ram+ea(r,e+218),be16(r+base+tail));memcpy(ram+dest,r+base+tail+2,120);w16(ram+ea(r,e+232),0);}
 unsigned packed=ea(r,pack+2),total=0;
 for(unsigned i=0;i<count;i++){unsigned xy=be16(ram+dims+i*2),n=(xy>>8)*(xy&255),off=be16(ram+offs+2*i);memcpy(ram+packed+total,r+base+off,n);w16(ram+offs+2*i,total);total+=n;}
 *floor_count=count;*cell_count=total;
}
/* Real native VDP data-port adapter, plus deterministic hardware samples.
 * This is a bounded bus fixture starting at the post-reset entry $690;
 * no claim of a cycle-exact whole-system boot. */
typedef struct {uint8_t ram[65536],io[16];ZTNativeMenuVDP vdp;unsigned hv,rd8_count,rd16_count,ram_writes,ctrl_writes,data_writes;uint16_t sr;int z80_busy,vdp_busy;} Fixture;
static uint8_t read8(void*o,uint32_t a){Fixture*f=o;if(a>=0xff0000u)return f->ram[a&65535];if(a==0xa11100u){f->rd8_count++;return f->z80_busy?1:0;}assert(a>=0xa10000u&&a<0xa10010u);if(a==0xa10003u)return f->io[3]==0x40?0x7fu:0x33u;return f->io[a&15];}
static uint16_t read16(void*o,uint32_t a){Fixture*f=o;if(a>=0xff0000u)return (uint16_t)be16(f->ram+(a&65535));if(a==0xc00008u){unsigned x=f->hv++;return (uint16_t)(x*1037u+0x8877u);}assert(a==0xc00004u);f->rd16_count++;return f->vdp_busy?2:0;}
static uint32_t read32(void*o,uint32_t a){Fixture*f=o;assert(a>=0xff0000u);return be32(f->ram+(a&65535));}
static void write8(void*o,uint32_t a,uint8_t v){Fixture*f=o;if(a>=0xff0000u){f->ram[a&65535]=v;return;}assert(a>=0xa10000u&&a<0xa10010u);f->io[a&15]=v;}
static void write16(void*o,uint32_t a,uint16_t v){Fixture*f=o;if(a>=0xff0000u){w16(f->ram+(a&65535),v);return;}if(a==0xc00004u){f->ctrl_writes++;zt_native_menu_vdp_control(&f->vdp,v);return;}assert(a==0xa11100u||a==0xa11200u);}
static void write32(void*o,uint32_t a,uint32_t v){Fixture*f=o;if(a>=0xff0000u){w32(f->ram+(a&65535),v);f->ram_writes++;return;}assert(a==0xc00000u||a==0xc00004u);if(a==0xc00000u)f->data_writes++;else f->ctrl_writes++;zt_native_menu_vdp_write32(&f->vdp,a,v);}
static void sr(void*o,uint16_t v){((Fixture*)o)->sr=v;}
static ZTBus bus(Fixture*f){return (ZTBus){f,read8,read16,read32,write8,write16,write32,sr};}
static void boot_tests(const BZTProfile*p,const uint8_t*r){
 Fixture*f=calloc(1,sizeof *f);assert(f);ZTBus b=bus(f);unsigned count=0;
 memset(f->ram,0x55,65536);assert(!bzt_clear_ram(&b,0xfffffffcu,&count)&&count==16377);for(unsigned i=0;i<65536;i++)assert(f->ram[i]==(i<24||i>=65532?0x55:0));assert(bzt_clear_ram(&b,0,&count)<0);
 for(unsigned cold=0;cold<2;cold++){
  memset(f,0,sizeof *f);memset(f->ram,0xa5,65536);w16(f->ram+4,cold?0:0xffff);zt_native_menu_vdp_reset(&f->vdp);BZTStartupResult s;
  assert(!bzt_startup_stage2(p,r,p->size,&b,8,&s));assert(s.next_pc==0xa1c&&s.cold_clear==cold&&s.setup_clear_longs==16377&&f->hv==10000&&f->rd8_count==2&&f->rd16_count==1&&f->sr==0x2500);
  assert(be32(f->ram+65532)==0xa18&&be32(f->ram+65528)==s.link_entry+0x48);
  uint32_t seed=0x82647359u;for(unsigned i=0;i<10000;i++)seed+=(uint32_t)(int32_t)(int16_t)(i*1037u+0x8877u);assert(s.rng_seed==seed&&be32(f->ram+6)==seed);
  assert(be16(f->ram+2)==0&&be16(f->ram+4)==0xffff&&f->data_writes==16420);
  if(cold){for(unsigned i=10;i<19;i++)assert(f->ram[i]==0x5f);assert(f->ram[19]==0&&be16(f->ram+20)==15&&be16(f->ram+22)==0);}else for(unsigned i=10;i<24;i++)assert(f->ram[i]==0xa5);
  unsigned link=p->revision==BZT_PROTOTYPE_3M?0x2c62:0x2bd8;assert(be16(f->ram+link)==0x8000&&be16(f->ram+link+4)==0x2500&&f->io[11]==0x20&&f->io[5]==0x20);
 }
 memset(f,0,sizeof *f);f->z80_busy=1;BZTStartupResult s;assert(bzt_startup_stage2(p,r,p->size,&b,4,&s)==-2);assert(f->rd8_count==4);
 memset(f,0,sizeof *f);f->vdp_busy=1;assert(bzt_startup_stage2(p,r,p->size,&b,4,&s)==-3);assert(f->rd16_count==4);
 unsigned clock=p->revision==BZT_PROTOTYPE_3M?0xe4a:0xe44,frame=p->revision==BZT_PROTOTYPE_3M?0x2c60:0x2bd6,down=p->revision==BZT_PROTOTYPE_3M?0x2a62:0x29d8;
 for(unsigned gate=0;gate<2;gate++)for(unsigned stage=0;stage<4;stage++)for(unsigned count0=0;count0<2;count0++){
  memset(f->ram,0,65536);w16(f->ram+0x6d6,gate);w16(f->ram+2,count0);w16(f->ram,65535);w16(f->ram+frame,65535);w16(f->ram+down,count0);for(unsigned i=0;i<4;i++)f->ram[clock+i]=(uint8_t)(i<stage?59:7);
  int enable=-1;assert(!bzt_vblank_prefix(p,&b,&enable)&&enable==(int)count0&&be16(f->ram)==0&&be16(f->ram+frame)==0&&be16(f->ram+0x8ce)==65535&&be16(f->ram+down)==0);
  for(unsigned i=0;i<4;i++)assert(f->ram[clock+i]==(gate?(i<stage?59:7):(i<stage?0:i==stage?8:7)));
 }
 free(f);
}
/* Independent camera reference: clamp desired window origin to the real
 * floor's available window span, then subtract it from world Q8.8 center. */
static unsigned origin(unsigned dim,unsigned coordinate){unsigned max=dim>32u?dim-32u:0u,want=coordinate>16u?coordinate-16u:0u;return want<max?want:max;}
static void floor_reference(const BZTProfile*p,const uint8_t*r,const BZTMap*m,unsigned i,uint8_t*ram,BZTFloorState*out){
 unsigned e=m->next_pc;assert(be16(r+e)==0xe349&&be16(r+e+2)==0x43ee&&be16(r+e+6)==0x45ee);
 unsigned dims=ea(r,e+4),offs=ea(r,e+8),selected=ea(r,e+14),packed=ea(r,e+42),prop=ea(r,e+50);
 unsigned w=ram[dims+i*2],h=ram[dims+i*2+1],offset=be16(ram+offs+i*2),num=w*h;
 unsigned found=0;for(;found<=num;found++)if(ram[prop+ram[packed+offset+found]]==0x77)break;
 unsigned idx=found<=num?found:1;unsigned x=idx%w,y=idx/w,ox=origin(w,x),oy=origin(h,y);
 unsigned stop=p->revision==BZT_PROTOTYPE_3M?0x973c4u:0xb969cu;
 assert(be16(r+stop)==0x6100);unsigned helper=(unsigned)((int)stop+2+(int16_t)be16(r+stop+2));
 unsigned oxram=ea(r,stop-14),oyram=ea(r,stop-10),px=ea(r,stop-6),py=ea(r,stop-2);
 BZTFloorState v={.floor=i,.width=w,.height=h,.packed_offset=offset,.spawn_index=idx,.window_x=ox,.window_y=oy,.local_x_q8=(x-ox)*256+128,.local_y_q8=(y-oy)*256+128,.marker_found=found<=num,.marker_outside_floor=found==num,.next_pc=stop,.window_helper=helper};
 w16(ram+selected,offset);w16(ram+selected+2,w);w16(ram+selected+4,h);w16(ram+oxram,ox);w16(ram+oyram,oy);w16(ram+px,v.local_x_q8);w16(ram+py,v.local_y_q8);
 *out=v;
}
static void window_reference(const BZTProfile*p,const uint8_t*r,const BZTFloorState*s,uint8_t*ram){
 unsigned e=s->window_helper+0x7eu;(void)p; /* map-copy suffix starts at MOVE.W width,D2 */
 assert(be16(r+e)==0x342e);unsigned width=be16(ram+ea(r,e+2));unsigned src=ea(r,e+12)+be16(ram+ea(r,e+16))+s->window_y*width+s->window_x;
 unsigned dst=ea(r,e+28);assert(be16(r+e+26)==0x43ee);
 for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)ram[dst+y*32+x]=ram[src+y*width+x];
}
int main(int argc,char**argv){assert(argc==2||argc==3);unsigned floors=0,cells=0,markers=0,outside=0,fallback=0;
 for(int ri=1;ri<argc;ri++){
  const BZTProfile*p=bzt_identify_file(argv[ri]);assert(p&&p->revision==(BZTRevision)ri);uint8_t*r=load(argv[ri],p->size);boot_tests(p,r);
  for(unsigned region=0;region<bzt_region_count(p);region++){
   uint8_t ram[65536],ref[65536];memset(ram,0xa5,sizeof ram);memcpy(ref,ram,sizeof ref);BZTMap m;unsigned n,sz;
   assert(!bzt_map_load_prefix(p,r,p->size,region,ram,&m));map_reference(p,r,region,ref,&n,&sz);if(memcmp(ram,ref,sizeof ram)){for(unsigned a=0;a<65536;a++)if(ram[a]!=ref[a]){fprintf(stderr,"RAM difference profile %d region %u @%04x %02x %02x\n",ri,region,a,ram[a],ref[a]);break;}return 1;}assert(m.floor_count==n&&m.packed_bytes==sz);floors+=n;cells+=sz;
   printf("PASS profile %d region %u: %u floors, %u cells, %u aux records, full RAM match\n",ri,region,n,sz,m.aux_records);
   for(unsigned floor=0;floor<m.floor_count;floor++){
    uint8_t actual[65536],expected[65536];memcpy(actual,ram,65536);memcpy(expected,ref,65536);BZTFloorState a,b;
    assert(!bzt_floor_select_prefix(p,&m,floor,actual,&a));floor_reference(p,r,&m,floor,expected,&b);
    assert(!memcmp(&a,&b,sizeof a));assert(!memcmp(actual,expected,65536));assert(!bzt_floor_copy_window(p,&m,&a,actual));window_reference(p,r,&b,expected);assert(!memcmp(actual,expected,65536));
    markers+=a.marker_found;outside+=a.marker_outside_floor;fallback+=!a.marker_found;
   }
   /* Failure must not mutate the RAM or result. */
   uint8_t old=r[m.base];r[m.base]=0xff;assert(bzt_map_load_prefix(p,r,p->size,region,ram,&m)<0);assert(!memcmp(ram,ref,sizeof ram));r[m.base]=old;
  }
  free(r);
 }
 printf("PASS %u floor descriptors, %u packed cells, %u full RAM images; %u boot cases, %u timeout cases, %u VBlank cases\n",floors,cells,argc==3?7:4,2*(argc-1),2*(argc-1),16*(argc-1));printf("PASS %u floor selections and 32x32 map windows; %u markers (%u outside), %u fallbacks\n",floors,markers,outside,fallback);return 0;
}
