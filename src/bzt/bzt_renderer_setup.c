#include "bzt_renderer_setup.h"
#include "native_shared_projection_r520.h"
#include "native_shared_span_r522.h"
#include "native_shared_dispatch_r524.h"
#include "native_shared_clip_r526.h"
#include "native_shared_ray_enum_r527.h"
#include "bzt/bzt_cardinal_r529.h"
#include "native_shared_setup_r523.h"
#include "native_shared_postray_r530.h"
#include <string.h>
#include "screen_scale_entry_r62.h"
static unsigned w(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static uint32_t l(const uint8_t*r,unsigned a){return (uint32_t)w(r,a)<<16|w(r,a+2);}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void sl(uint8_t*r,unsigned a,uint32_t v){sw(r,a,v>>16);sw(r,a+2,v);}
static int signedw(unsigned v){return v&0x8000u?(int)v-65536:(int)v;}
static int valid(const BZTProfile*p,const uint8_t*rom,size_t n,const uint8_t*r){return p==bzt_profile(BZT_PROTOTYPE_3M)&&rom&&r&&n==p->size;}
/* Reuse retail R62 through a bounded transactional bus view. */
typedef struct {const uint8_t *source;uint8_t *output;uint16_t scale;int bad;} BZTScaleView;
static uint8_t scale_read8(void *opaque,uint32_t addr){
 BZTScaleView *v=opaque;if(addr>=160u){v->bad=1;return 0;}return v->source[addr];
}
static uint16_t scale_read16(void *opaque,uint32_t addr){
 BZTScaleView *v=opaque;if(addr==zt41_addr(-29158))return v->scale;v->bad=1;return 0;
}
static uint32_t scale_read32(void *opaque,uint32_t addr){
 BZTScaleView *v=opaque;if(addr!=zt41_addr(-29010))v->bad=1;return 0;
}
static void scale_write8(void *opaque,uint32_t addr,uint8_t byte){
 BZTScaleView *v=opaque;uint32_t offset=addr-zt41_addr(-7642);
 if(offset>=160u){v->bad=1;return;}v->output[offset]=byte;
}
static void scale_write16(void *opaque,uint32_t addr,uint16_t value){
 BZTScaleView *v=opaque;if(addr!=zt41_addr(-29154)||value!=v->scale)v->bad=1;
}
static void scale_write32(void *opaque,uint32_t addr,uint32_t value){
 BZTScaleView *v=opaque;(void)addr;(void)value;v->bad=1;
}
static int scale_bytes(const uint8_t*rom,size_t n,uint32_t src,int scale,uint8_t out[160]){
 if(src>n||n-src<160||scale< -32||scale>32)return -1;
 BZTScaleView v={rom+src,out,(uint16_t)scale,0};
 const ZTBus bus={&v,scale_read8,scale_read16,scale_read32,scale_write8,scale_write16,scale_write32,NULL};
 return zt_r62_screen_vertical_scale(&bus,true)==1&&!v.bad?0:-1;
}
int bzt_july_scale(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],int force){
 if(!valid(p,rom,n,r))return -1;
 unsigned raw=w(r,0xe28);if(!force&&raw==w(r,0xe2c))return 0;
 uint8_t out[160];if(scale_bytes(rom,n,l(r,0xed8),signedw(raw),out))return -2;
 sw(r,0xe2c,raw);memcpy(r+0x8b4a,out,sizeof out);return 0;
}
int bzt_july_mode(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint16_t requested){
 if(!valid(p,rom,n,r))return -1;
 /* $1D4E special palette dispatch intentionally not implemented. */
 if(!(w(r,0x1094)&0x8000))return -2;
 unsigned mode=requested&255u;if(mode>4)mode=0;
 int override=!(w(r,0x1096)&0x8000);
 if(mode==w(r,0xedc)){if(override)sw(r,0xede,16);return 0;}
 static const unsigned table_ptr[]={0x3d2c,0x3d24,0x3d28,0x3d30,0x3d34};
 static const unsigned limit[]={16,5,5,12,5};
 uint32_t walls=l(r,0x3d20),objects=l(r,0x3d1c),source=l(r,table_ptr[mode]);
 unsigned wall_offset=mode==2?0x800:0,object_offset=mode==2?0x600:mode?0x100:0;
 uint8_t out[160];if(scale_bytes(rom,n,source,signedw(w(r,0xe28)),out))return -3;
 if((mode&&(walls>n||n-walls<wall_offset+0x800))||objects>n||n-objects<(mode?object_offset+0x500:0x100))return -3;
 sw(r,0xedc,mode);
 if(mode)for(unsigned i=0;i<8;i++)sl(r,0xeb4+4*i,walls+wall_offset+0x100*i);
 for(unsigned i=0;i<5;i++)sl(r,0x3d48+4*i,objects+object_offset+(mode?0x100*i:0));
 sl(r,0xed4,mode?0x3cbc:0x3d60);sl(r,0xed8,source);sw(r,0xede,override?16:limit[mode]);
 sw(r,0xe2c,w(r,0xe28));memcpy(r+0x8b4a,out,sizeof out);return 0;
}
int bzt_july_render_prefix(const BZTProfile*p,uint8_t r[65536],uint32_t*next){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!next)return -1;
 unsigned x=w(r,0xdfa),y=w(r,0xdfc),cx=x>>8,cy=y>>8,limit=w(r,0xede);uint32_t base=l(r,0x104e);
 if(cx>31||cy>31||limit>32||base<0xff0000u||base>0xfffc00u)return -2;
 unsigned cell=(base&65535u)+cx+32*cy;
 /* $C108..$C15A: original scratch reset, four 64-byte blocks. */
 sw(r,0x11c6,0);sl(r,0xe76,0xffffffffu);sl(r,0xee4,0xff0fd0);sl(r,0xee8,0xff0ff8);sl(r,0x11b0,0xff10e8);memset(r+0x8a4a,0,256);sl(r,0xea2,0);
 sw(r,0xe14,cx);sw(r,0xe16,cy);
 int lo_x=-(int)cx,hi_x=31-(int)cx,lo_y=-(int)cy,hi_y=31-(int)cy;
 if(lo_x<-(int)limit)lo_x=-(int)limit;
 if(lo_y<-(int)limit)lo_y=-(int)limit;
 if(hi_x>(int)limit)hi_x=(int)limit;
 if(hi_y>(int)limit)hi_y=(int)limit;
 sw(r,0xe62,(unsigned)lo_x);sw(r,0xe60,(unsigned)hi_x);sw(r,0xe5c,(unsigned)lo_y);sw(r,0xe5e,(unsigned)hi_y);
 sw(r,0xe1c,x&255);sw(r,0xe18,255-(x&255));sw(r,0xe1e,y&255);sw(r,0xe1a,255-(y&255));
 sl(r,0xe20,0xff0000u+cell);sw(r,0xe9e,0);
 /* $C21A BCS $C23E, otherwise $C21C special tile call. */
 *next=r[0xa4ea+r[cell]]<6?0xc23e:0xc21c;return 0;
}

#include "bzt_map.h"
#include "bzt_special_wall_r548.h"
int bzt_july_first_ray(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],BZTRaySeed*out){
 if(!valid(p,rom,n,r)||!out)return -1;
 uint32_t cell=l(r,0xe20);if(cell<0xff0000||cell>0xffffff||w(r,0xe9e)!=0)return -2;
 unsigned property=r[0xa4ea+r[cell&65535u]];
 /* $C21C -> $B8E2: a supported item in the camera cell has
  * an exact RTS entry in the transition dispatch. $C23A then calls
  * $8B50 with D0=D1=0. Reuse the same projected-tile handler used
  * by the regular rays, including the original near-plane rejection. */
 if(property>=6){
  if(property>0x94||w(r,0x11b6)||w(r,0x11b4))return -2;
  if(property>=0x12&&property<=0x4f){
   if(property!=26u&&property!=32u&&property!=36u)return -2;
   if(l(rom,0xb918+4*(property-0x12))!=0x1bebcu||w(rom,0x1bebc)!=0x4e75u||l(rom,0x8b84+4*property)!=0x8dd8u)return -2;
   unsigned result;if(bzt_r548_special(rom,n,r,cell,0,0,property,&result)||result)return -2;
  }else if(l(rom,0x8b84+4*property)!=0x8dde||w(rom,0x8dde)!=0x4243||w(rom,0x8de0)!=0x4e75)return -2;
 }
 ZTCpu cpu={0};cpu.ram=r;cpu.rom=rom;cpu.rom_len=(uint32_t)n;cpu.a[6]=0xff8000u;cpu.step_limit=7;
 zt_ray_enum_prepare(&cpu,(ZTRayEnumLayout){0xc23eu,0x8a4eu,-29026,-29166},0);
 if(cpu.fault)return -2;
 unsigned angle=cpu.d[0]&511u;
 if(bzt_july_ray_seed(p,rom,n,r,angle,out))return -2;
 sl(r,0x11ba,0);sl(r,0x11be,0);sw(r,0x11b8,0);sw(r,0xea6,0);return 0;
}

/* Original dispatch $C3C0..$C3EC and seed blocks. The four angular
 * sectors differ only in direction and fractional complement selection.
 * Non-cardinal shape-specific origin paths remain bounded. */
int bzt_july_ray_seed(const BZTProfile*p,const uint8_t*rom,size_t n,const uint8_t r[65536],unsigned angle,BZTRaySeed*out){
 if(!valid(p,rom,n,r)||!out||angle>=512)return -1;
 uint32_t cell=l(r,0xe20),base=l(r,0x104e);if(base<0xff0000||base>0xfffc00||cell<base||cell>=base+1024)return -2;
 if(!(angle&127)){
  BZTRaySeed s={0};s.angle=(uint16_t)angle;s.a0=cell;s.a5=0xffa4ea;s.next_pc=bzt_cardinal_layout(angle/128).pc;*out=s;return 0;
 }
 unsigned property=r[0xa4ea+r[cell&65535u]];
 if(w(r,0xe18)>255||w(r,0xe1a)>255||w(r,0xe1c)>255||w(r,0xe1e)>255)return -2;
 unsigned q=angle/128;static const uint32_t loops[]={0xc8e0,0xc6dc,0xcce8,0xcae4};
 int sx=q<2?1:-1,sy=(q==1||q==2)?1:-1;
 uint32_t a4=0x824e + 4*angle;
 unsigned dy=((uint32_t)w(r,sx>0?0xe18:0xe1c)*w(rom,a4)>>8)+w(r,sy>0?0xe1e:0xe1a);
 unsigned dx=((uint32_t)w(r,sy>0?0xe1a:0xe1e)*w(rom,a4+2)>>8)+w(r,sx>0?0xe1c:0xe18);
 /* The original oblique entry checks a diagonal at the camera cell
  * before advancing A0/A1: unconditional, then D2<=255, then D6<=255.
  * The wrapper returns directly from this ray after the diagonal face. */
 static const unsigned origin_shapes[4][3]={{2,3,5},{3,2,4},{4,5,3},{5,4,2}};
 static const uint32_t origin_pc[6]={0,0,0xcfd8,0xd0b4,0xcf6e,0xd044};
 if(property==origin_shapes[q][0]||(dy<=255&&property==origin_shapes[q][1])||(dx<=255&&property==origin_shapes[q][2])){
  BZTRaySeed s={0};s.angle=(uint16_t)angle;s.a4=a4;s.a5=0xffa4ea;s.a0=cell;s.d[3]=(uint16_t)property;s.d[7]=255;s.next_pc=origin_pc[property];*out=s;return 0;
 }
 BZTRaySeed s={0};s.angle=(uint16_t)angle;s.a4=a4;s.a5=0xffa4ea;s.a0=cell+sx;s.a1=cell+32*sy;s.d[0]=(uint16_t)sx;s.d[5]=(uint16_t)sy;s.d[7]=255;s.d[3]=(uint16_t)property;
 if(dy>255){unsigned carry=dy>>8;dy&=255;s.d[3]=(uint16_t)(carry<<5);s.d[1]=(uint16_t)(sy*(int)carry);s.a0+=32*sy*(int)carry;}
 if(dx>255){unsigned carry=dx>>8;dx&=255;s.d[3]=(uint16_t)carry;s.d[4]=(uint16_t)(sx*(int)carry);s.a1+=sx*(int)carry;}
 s.d[2]=(uint16_t)dy;s.d[6]=(uint16_t)dx;s.next_pc=loops[q];*out=s;return 0;
}

/* Reuse the R511 exact-byte retail grid stepping leaves, preserving their
 * word arithmetic and D3 side effects. The BZT dispatch and hit records
 * are reconstructed separately. No ROM instruction interpretation. */
#include "bzt_render_leaves.h"
/* Same property dispatch for cardinal and oblique rays. */
static void july_cardinal_special(ZTCpu*c){
 unsigned prop=c->d[3]&255u,result;
 if(bzt_r548_special(c->rom,c->rom_len,c->ram,c->a[0],c->d[0],c->d[1],prop,&result)){FAULT(c,0x8b50,prop);return;}
 zt_cardinal_word(c,3,result);c->a[7]+=4;
}
static int july_cardinal_walk(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t*r,BZTRaySeed*s,BZTRayTrace*out){
 unsigned d=s->angle/128;ZTCardinalLayout layout=bzt_cardinal_layout(d);
 uint32_t base=l(r,0x104e),cell=l(r,0xe20);unsigned x=w(r,0xe14),y=w(r,0xe16);
 int bound=signedw(w(r,(unsigned)(32768+layout.bound))),limit=(d==0?-(int)y:d==1?31-(int)x:d==2?31-(int)y:-(int)x);
 if(base<0xff0000||base>0xfffc00||x>31||y>31||cell!=base+x+32*y||s->next_pc!=layout.pc||s->a5!=0xffa4ea||s->a0!=cell||((d==0||d==3)?(bound<limit||bound>0):(bound>limit||bound<0)))return -2;
 ZTCpu c={0};c.rom=rom;c.rom_len=(uint32_t)n;c.ram=r;c.a[6]=0xff8000;c.a[5]=s->a5;c.a[7]=0xfffffcu;c.step_limit=4096;
 uint8_t stack[32];memcpy(stack,r+0xffdcu,sizeof stack);
 BZTRayTrace t={0};zt_cardinal_run(&c,layout,july_cardinal_special,&t.next_pc,&t.candidates,&t.steps);
 memcpy(r+0xffdcu,stack,sizeof stack);
 if(c.fault){t.next_pc=c.fault_pc;s->next_pc=t.next_pc;*out=t;return 0;}
 if(t.next_pc!=layout.pc+((d&1)?0x96:0x9a)){
  t.hit=c.a[0];t.property=c.d[3]&255u;t.axis=(d&1)?0:1;
 }
 for(unsigned i=0;i<8;i++)s->d[i]=(uint16_t)c.d[i];
 s->a0=c.a[0];s->a2=c.a[2];s->next_pc=t.next_pc;*out=t;(void)p;return 0;
}
int bzt_july_ray_walk(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],BZTRaySeed*s,BZTRayTrace*out){
 static const uint32_t loops[]={0xc8e0,0xc6dc,0xcce8,0xcae4};
 static const uint32_t step[]={0xc920,0xc71c,0xcd28,0xcb24};
 /* BNE targets calculated from the actual branch words, rather than
  * inferred offsets: x/y handler layout varies by quadrant. */
 static const unsigned shape[][2]={{3,5},{2,4},{5,3},{4,2}};
 if(!valid(p,rom,n,r)||!s||!out||s->angle>=512)return -1;
 if(!(s->angle&127))return july_cardinal_walk(p,rom,n,r,s,out);
 unsigned q=s->angle/128;uint32_t loop=loops[q];
 /* $CF6E/$CFD8/$D044/$D0B4 origin wrappers. Each compares A0
  * against the previous ray's cell, stores the original texture record,
  * calls a diagonal face, then advances the ray counter if that span
  * covered farther than the current sample. The caller handles the
  * post-face counter update, including across DMA suspension. */
 if(s->next_pc==0xcf6eu||s->next_pc==0xcfd8u||s->next_pc==0xd044u||s->next_pc==0xd0b4u){
  uint32_t pc=s->next_pc,cell=l(r,0xe20);unsigned prop=s->d[3];
  if(cell!=s->a0||cell<0xffa5fau||cell>=0xffa9fau||prop<2||prop>5||r[0xa4ea+r[cell&65535u]]!=prop)return -2;
  BZTRayTrace t={0};t.next_pc=pc+0x3cu;
  if(cell!=l(r,0xea2)){
   t.hit=cell;t.property=prop;t.origin_return=t.next_pc;t.next_pc=pc+0x3eu;
   sl(r,0xea2,cell);s->a2=0xff9ceAu+8u*r[cell&65535u];sl(r,0xe96,s->a2);
   s->d[0]=(uint16_t)(w(r,0xe14)<<8);s->d[1]=(uint16_t)(w(r,0xe16)<<8);sw(r,0xea0,0xffffu);
  }
  s->next_pc=t.next_pc;*out=t;return 0;
 }
 if(s->next_pc!=loop||s->a4!=0x824e + 4u*s->angle||s->a5!=0xffa4ea||s->d[7]!=255||s->d[2]>255||s->d[6]>255)return -2;
 int sx=q<2?1:-1,sy=(q==1||q==2)?1:-1;
 int cx=w(r,0xe14),cy=w(r,0xe16),bx=signedw(w(r,sx>0?0xe60:0xe62)),by=signedw(w(r,sy>0?0xe5e:0xe5c));
 uint32_t base=l(r,0x104e);if(cx>31||cy>31||base<0xff0000||base>0xfffc00||bx< -31||bx>31||by< -31||by>31)return -2;
 ZTCpu c={0};c.rom=rom;c.rom_len=(uint32_t)n;c.ram=r;c.step_limit=4096;c.a[0]=s->a0;c.a[1]=s->a1;c.a[4]=s->a4;c.a[5]=s->a5;
 for(unsigned i=0;i<8;i++)c.d[i]=s->d[i];
 BZTRayTrace t={0};
 for(unsigned i=0;i<128;i++){
  int x0=signedw(c.d[0]&65535),y0=signedw(c.d[1]&65535),x1=signedw(c.d[4]&65535),y1=signedw(c.d[5]&65535);
  unsigned axis=!(sx*x0<sx*x1||(x0==x1&&sy*y0<sy*y1));
  /* axis zero = x-grid crossing, one = y-grid crossing. */
  int x=axis?x1:x0,y=axis?y1:y0;
  if(sx*x>sx*bx||sy*y>sy*by){t.next_pc=loop+0x3e;break;}
  if(cx+x<0||cx+x>31||cy+y<0||cy+y>31||c.a[axis]!=base+(uint32_t)(32*(cy+y)+cx+x))return -2;
  unsigned tile=r[c.a[axis]&65535],prop=tile?r[0xa4ea+tile]:0;
  c.d[3]=(c.d[3]&0xff00u)|tile;t.candidates++;
  if(tile){c.d[3]=prop;
   if(prop>=6){
    unsigned result;
    if(bzt_r548_special(rom,n,r,c.a[axis],c.d[axis?4:0],c.d[axis?5:1],prop,&result)){
     t.property=prop;t.axis=axis;t.hit=c.a[axis];t.next_pc=0x8b50;break;
    }
    c.d[3]=result;
   }else if(prop==shape[q][axis]){
    unsigned v=(uint16_t)(c.d[axis?6:2]+w(rom,s->a4+2*axis));
    c.d[3]=v>255?0:prop;
   }
   if(c.d[3]){
    t.property=(unsigned)c.d[3];t.axis=axis;t.hit=c.a[axis];
    /* Exact target of the original BNE.W in each grid loop. */
    uint32_t branch=loop+(axis?0x36:0x1c);t.next_pc=branch+2+signedw(w(rom,branch+2));
    break;
   }
  }
  /* The backported leaf includes RTS; a synthetic return-stack value
   * suffices because these bodies never read the stack. */
  c.a[7]=0xff7ffc;
  if(bzt_render_leaf_run(p->revision,step[q]+24*axis,&c))return -3;
  t.steps++;
 }
 if(!t.next_pc)return -3;
 for(unsigned i=0;i<8;i++)s->d[i]=(uint16_t)c.d[i];
 s->a0=c.a[0];s->a1=c.a[1];s->next_pc=t.next_pc;*out=t;return 0;
}

int bzt_july_ray_hit_prefix(const BZTProfile*p,uint8_t r[65536],BZTRaySeed*s,BZTRayTrace*t){
 static const uint32_t hit[][2]={{0xc9c6,0xca28},{0xc7c2,0xc7f2},{0xcdce,0xce30},{0xcbca,0xcbfa}};
 static const uint32_t direct[][2]={{0xceea,0xcea6},{0xceea,0xce68},{0xcf2a,0xce68},{0xcf2a,0xcea6}};
 static const uint32_t neighbor[][2]={{0xca14,0},{0,0xc848},{0xce1c,0},{0,0xcc50}};
 static const unsigned excluded[][2]={{3,0},{0,4},{5,0},{0,2}};
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!s||!t||s->angle>=512||t->axis>1)return -1;
 unsigned q=s->angle/128,axis=t->axis;uint32_t cell=t->hit,base=l(r,0x104e);
 if(t->next_pc!=hit[q][axis]||s->next_pc!=t->next_pc||!t->property||cell!=(axis?s->a1:s->a0)||base<0xff0000||base>0xfffc00||cell<base||cell>=base+1024)return -2;
 /* A duplicate cell returns without altering the hit bookkeeping. */
 if(cell==l(r,0xea2)){s->next_pc=t->next_pc=(hit[q][0]-0xa8);return 0;}
 unsigned tile=r[cell&65535],offset=(unsigned)(cell-base);unsigned d4=tile*8;
 uint32_t a2=0xff9cea+d4,next=direct[q][axis];
 if(neighbor[q][axis]){
  int delta=axis?(q==3?1:-1):(q==0?32:-32);
  int xx=(int)(offset%32)+(axis?delta:0),yy=(int)(offset/32)+(axis?0:delta/32);
  if(xx<0||xx>31||yy<0||yy>31)return -2;
  d4=r[0xa4ea+r[(cell+delta)&65535u]];
  if(d4<1||d4>5||d4==excluded[q][axis])next=neighbor[q][axis];
 }
 if(axis){s->d[0]=s->d[4];s->d[1]=s->d[5];s->d[2]=s->d[6];s->a0=s->a1;}
 sl(r,0xea2,cell);sl(r,0xe96,a2);sl(r,0x3d5e,cell);s->a2=a2;
 s->d[0]=(uint16_t)((s->d[0]+w(r,0xe14))<<8);s->d[1]=(uint16_t)((s->d[1]+w(r,0xe16))<<8);s->d[4]=(uint16_t)d4;
 /* The four exposed-corner paths call one face then tail-call the
  * second, restoring D0/D1/D3 between them. Preserve that continuation
  * across a VBlank suspension in the first span. */
 switch(next){
 case 0xca14: t->pending_face=0xcea6;next=0xceea;break;
 case 0xc848: t->pending_face=0xceea;next=0xce68;break;
 case 0xce1c: t->pending_face=0xce68;next=0xcf2a;break;
 case 0xcc50: t->pending_face=0xcf2a;next=0xcea6;break;
 default:break;
 }
 if(t->pending_face){t->face_x=s->d[0];t->face_y=s->d[1];}
 s->next_pc=t->next_pc=next;return 0;
}

#include "bzt_map.h"
/* $D1D6 and $D232: word deltas, signed products, long accumulation.
 * R158's retail renderer has the same endpoint equations; BZT's RAM
 * record offsets and the preceding visibility update are different. */
static void endpoint(uint8_t*r,unsigned x,unsigned y,int cached){
 if(!cached&&x==w(r,0xe76)&&y==w(r,0xe78)){
  r[0xe66]=255;memcpy(r+0xe6a,r+0xe7a,12);return;
 }
 int dx=signedw((uint16_t)(x-w(r,0xdfa))),dy=signedw((uint16_t)(y-w(r,0xdfc)));
 int sn=signedw(w(r,0xe0e)),cs=signedw(w(r,0xe10));
 uint32_t depth=(uint32_t)(dx*sn)+(uint32_t)(dy*cs),side=(uint32_t)(dy*sn)-(uint32_t)(dx*cs);
 if(cached){sw(r,0xe76,x);sw(r,0xe78,y);sl(r,0xe7a,depth);sl(r,0xe7e,side);}
 else{sw(r,0xe66,0);sl(r,0xe6a,depth);sl(r,0xe6e,side);}
}
int bzt_july_wall_face(const BZTProfile*p,uint8_t r[65536],BZTRaySeed*s,BZTRayTrace*t){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!s||!t||s->next_pc!=t->next_pc||(t->property<1||t->property>5))return -1;
 /* Original face entry branches on the retained D3 shape, before
  * setting normal-face shading. Cardinal rays may already target the
  * diagonal body directly. */
 unsigned pc=t->next_pc,shape=t->property;
 switch(pc){
 case 0xce68:if(shape==3)pc=0xd0f2;else if(shape==4)pc=0xcfac;break;
 case 0xcea6:if(shape==2)pc=0xd016;else if(shape==5)pc=0xd082;break;
 case 0xceea:if(shape==2)pc=0xd016;else if(shape==3)pc=0xd0f2;break;
 case 0xcf2a:if(shape==5)pc=0xd082;else if(shape==4)pc=0xcfac;break;
 }
 unsigned face,src;switch(pc){
 case 0xce68:face=0;src=0x11ba;break;
 case 0xceea:face=1;src=0x11c0;break;
 case 0xcf2a:face=2;src=0x11be;break;
 case 0xcea6:face=3;src=0x11bc;break;
 case 0xcfac:face=4;src=0;break;
 case 0xd016:face=5;src=0;break;
 case 0xd082:face=6;src=0;break;
 case 0xd0f2:face=7;src=0;break;
 default:return -2;
 }
 uint32_t meta_cell=l(r,0x3d5e),cell=t->origin_return?t->hit:meta_cell,a2=l(r,0xe96);unsigned packed=0,meta=0;
 if(cell<0xffa5fa||cell>=0xffa9fa||cell!=t->hit||cell!=l(r,0xea2)||a2<0xff9cea||a2>0xffa4e2||a2!=0xff9cea+8u*r[cell&65535u])return -2;
 unsigned shape_prop=r[0xa4ea+r[cell&65535u]];
 if((shape_prop<1||shape_prop>5) && (shape_prop<0x79||shape_prop>0x80))return -2;
 /* $D122 uses the original persistent-metadata pointer, not A0. */
 if(!w(r,0xea6)&&(meta_cell<0xffa5fau||meta_cell>=0xffa9fau))return -2;
 unsigned prop=!w(r,0xea6)?r[0xa4ea+r[meta_cell&65535u]]:0;
 int mark=!w(r,0xea6)&&prop<0x16;if(mark&&bzt_july_window_cell(r,meta_cell-0xffa5fa,&packed,&meta))return -2;
 uint32_t texture=0xff8ceau+(uint32_t)signedw((uint16_t)(w(r,(a2&65535u)+2*(face<4?face:(face==5||face==6?3:0)))<<4));
 /* $D122: OR the property nibble into the persistent metadata, not
  * the local 32x32 window. $977DC returns the byte and parity address. */
 if(mark)r[meta]|=(uint8_t)((prop&15u)<<((packed&1)?0:4));
 if(src)sw(r,0x11b8,w(r,src));
 sl(r,0xe9a,texture);
 unsigned x=s->d[0],y=s->d[1];
 switch(face){
 case 0:endpoint(r,x,y,1);x=(uint16_t)(x+256);endpoint(r,x,y,0);break;
 case 1:endpoint(r,x,y,0);y=(uint16_t)(y+256);endpoint(r,x,y,1);break;
 case 2:x=(uint16_t)(x+256);endpoint(r,x,y,1);y=(uint16_t)(y+256);endpoint(r,x,y,0);break;
 case 3:y=(uint16_t)(y+256);endpoint(r,x,y,0);x=(uint16_t)(x+256);endpoint(r,x,y,1);break;
 case 4:endpoint(r,x,y,1);x=(uint16_t)(x+256);y=(uint16_t)(y+256);endpoint(r,x,y,0);break;
 case 5:endpoint(r,x,y,0);x=(uint16_t)(x+256);y=(uint16_t)(y+256);endpoint(r,x,y,1);break;
 case 6:y=(uint16_t)(y+256);endpoint(r,x,y,0);y=(uint16_t)(y-256);x=(uint16_t)(x+256);endpoint(r,x,y,1);break;
 case 7:y=(uint16_t)(y+256);endpoint(r,x,y,1);y=(uint16_t)(y-256);x=(uint16_t)(x+256);endpoint(r,x,y,0);break;
 }
 s->d[0]=(uint16_t)x;s->d[1]=(uint16_t)y;s->a2=a2;s->next_pc=t->next_pc=0xd276;return 0;
}

/* $D276..$D4E2. The entire $D27A..$D4E3 body matches retail
 * $CA4C..$CCB5 after ten A6-relative displacement words are relocated.
 * Use explicit wrapping long arithmetic and signed word DIVS semantics. */
int bzt_july_project(const BZTProfile*p,uint8_t r[65536],uint32_t*next){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!next)return -1;
 ZTCpu cpu={0};uint32_t continuation=0;
 cpu.ram=r;cpu.a[6]=0xff8000u;cpu.a[7]=0xff7ffcu;cpu.a[5]=0xd4e4u;
 cpu.step_limit=1000;cpu.irq_at=INT64_MAX;cpu.raster_at=INT64_MAX;
 zt_shared_projection_r520(&cpu,0xca4cu,0x2a,0x82eu,&continuation);
 if(cpu.fault||(continuation&&continuation!=0xd4e4u))return -2;
 *next=continuation?0xd4e4u:0xd4e2u;return 0;
}

/* Screen-space clip and texture-column preparation, up to $D634.
 * Raster callbacks, hardware wait and drawing are deliberately excluded.
 * RAM pointers retain the original bus addresses. */
int bzt_july_span(const BZTProfile*p,uint8_t r[65536],BZTWallSpan*out){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!out)return -1;
 BZTWallSpan s={0};s.next_pc=0xd4ec;
 ZTCpu clip={0};clip.ram=r;clip.step_limit=64;clip.a[6]=0xff8000u;clip.a[2]=0xff0e66u;clip.a[3]=0xff0e76u;clip.a[7]=0xfffffcu;
 unsigned accepted;zt_shared_clip_r526(&clip,0xccb6u,0,1,&accepted);if(clip.fault)return -2;
 if(!accepted)goto done;
 /* $D520..$D532: with the second transfer pending, the left half
  * can still be drawn; a span ending at or beyond column 64 must wait. */
 if(w(r,2)&&w(r,0xe92)>=64u){s.next_pc=0xd52e;goto done;}
 return bzt_july_span_resume(p,r,out);
 done:*out=s;return 0;
}
/* Continue after clipping, either directly or after a real VBlank. */
int bzt_july_span_resume(const BZTProfile*p,uint8_t r[65536],BZTWallSpan*out){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!out||w(r,0xe8e)>127u||w(r,0xe92)>127u||(w(r,2)&&w(r,0xe92)>=64u))return -2;
 BZTWallSpan s={0};ZTCpu cpu={0};cpu.ram=r;cpu.step_limit=200;cpu.a[6]=0xff8000u;
 unsigned empty;zt_shared_span_pointers_r523(&cpu,1,&empty);if(cpu.fault)return -2;
 if(empty){s.next_pc=0xd756;goto finish_cpu;}
 zt_shared_span_setup_r523(&cpu,0xcd70u,1,NULL);if(cpu.fault)return -2;
 s.next_pc=0xd634;
 finish_cpu:memcpy(s.d,cpu.d,sizeof s.d);memcpy(s.a,cpu.a,sizeof s.a);*out=s;return 0;
}

#include "native_view_r158_gen.h"
int bzt_july_draw_column(unsigned height,const uint8_t backdrop[80],const uint8_t upper[32],const uint8_t lower[32],uint8_t*dst,size_t len){
 return zt_native_normal_wall_column(height,backdrop,upper,lower,dst,len);
}
int bzt_july_draw_span(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],BZTWallSpan*out){
 if(!valid(p,rom,n,r)||!out||out->next_pc!=0xd634)return -1;
 /* Nonzero texture modes, special palette variants, scaled and masked
  * spans remain explicitly bounded for now. */
 ZTCpu mode_cpu={0};mode_cpu.ram=r;mode_cpu.a[6]=0xff8000u;mode_cpu.step_limit=16;
 unsigned mode;zt_shared_span_mode_r526(&mode_cpu,1,&mode);
 if(mode_cpu.fault||(mode!=ZT_SPAN_MODE_NORMAL&&mode!=ZT_SPAN_MODE_SCALED)||l(r,0xed4)!=0x3d60)return -2;
 if(mode==ZT_SPAN_MODE_SCALED&&(w(r,0x1094)&0x8000u)&&!(w(r,0x1096)&0x8000u))return -2;
 unsigned left=w(r,0xe8e),right=w(r,0xe92);if(left>right||right>127||out->d[5]!=(right-left+1))return -2;
 BZTWallSpan s=*out;uint8_t tmp[65536];memcpy(tmp,r,sizeof tmp);
 if(mode==ZT_SPAN_MODE_SCALED)sw(tmp,0x11c2,0);
 for(unsigned col=left;col<=right;col++){
  if(s.a[0]!=0xff624au+(col&3u)+80u*(col&~3u)||s.a[4]!=0xff8a4au+2u*col)return -2;
  if(s.a[5]!=0xff8beau&&s.a[5]!=0xff8b4au&&s.a[5]!=0xff8b9au)return -2;
  ZTCpu cpu={0};cpu.ram=tmp;cpu.rom=rom;cpu.rom_len=(uint32_t)n;cpu.step_limit=2048;
  memcpy(cpu.d,s.d,sizeof s.d);memcpy(cpu.a,s.a,sizeof s.a);cpu.a[6]=0xff8000u;cpu.a[7]=0xfffffcu;
  /* The cold adapter has no retained guest SP. Use bounded stack scratch,
   * restoring it afterward so no unmodeled caller stack is persisted. */
  uint8_t stack[32];memcpy(stack,tmp+0xffdcu,sizeof stack);
  unsigned path;
  if(mode==ZT_SPAN_MODE_SCALED)zt_native_july_scaled_wall_dispatch(&cpu,&path);
  else zt_native_july_wall_dispatch(&cpu,&path);
  if(cpu.fault||cpu.a[7]!=0xfffffcu)return -2;
  memcpy(tmp+0xffdcu,stack,sizeof stack);
  if(path==ZT_SPAN_CULLED)s.culled++;else s.drawn++;
  s.columns++;
  unsigned next;zt_shared_span_tail_r522(&cpu,0xCEB4u,0,1,&next);if(cpu.fault)return -2;
  memcpy(s.d,cpu.d,sizeof s.d);memcpy(s.a,cpu.a,sizeof s.a);
 }
 s.next_pc=0xd756;memcpy(r,tmp,sizeof tmp);*out=s;return 0;
}

/* July ray entry is reached via BSR $C254 -> $C3AA. Ordinary face
 * projection tail-branches to $D276, which either returns early or
 * jumps into $D4E4. Its final RTS therefore resumes at $C258, as do
 * quadrant exits and duplicate-hit exits. Do not resume unknown paths. */
int bzt_july_ray_return(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint32_t pc,uint32_t*next,BZTRaySeed*out){
 if(!valid(p,rom,n,r)||!next||!out)return -1;
 switch(pc){case 0xc48a:case 0xc526:case 0xc5be:case 0xc656:case 0xc71a:case 0xc91e:case 0xcb22:case 0xcd26:case 0xd4e2:case 0xd4ec:case 0xd756:case 0xcfaa:case 0xd014:case 0xd080:case 0xd0f0:break;default:return -2;}
 if(w(rom,pc)!=0x4e75||w(r,0xe9e)>128)return -2;
 unsigned stride=w(r,0x5ec2);if(!stride||stride>128)return -2;
 ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=(uint32_t)n;c.a[6]=0xff8000;c.step_limit=32;
 int more;zt_ray_enum_finish(&c,0xc258,-29026,0,-8510,&more);
 if(c.fault)return -2;
 *next=0xc268;if(!more)return 1;
 zt_ray_enum_prepare(&c,(ZTRayEnumLayout){0xc23eu,0x8a4eu,-29026,-29166},0);
 if(c.fault)return -2;
 *next=0xc3aa;
 if(bzt_july_ray_seed(p,rom,n,r,c.d[0]&511u,out))return 1;
 sl(r,0x11ba,0);sl(r,0x11be,0);sw(r,0x11b8,0);sw(r,0xea6,0);
 *next=out->next_pc;return 0;
}

/* Post-enumeration branch order is identical to the retail renderer.
 * Only the empty special-face queue path is admitted. */
int bzt_july_postray(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint32_t*next){
 if(!valid(p,rom,n,r)||!next||*next!=0xc268)return -1;
 if(w(r,0x11c6))return -2;
 uint32_t cell=l(r,0xe20);if(cell<0xff0000u||cell>0xffffffu)return -2;
 uint8_t tmp[65536];memcpy(tmp,r,sizeof tmp);
 ZTCpu c={0};c.ram=tmp;c.rom=rom;c.rom_len=(uint32_t)n;c.a[6]=0xff8000u;c.a[7]=0xfff000u;c.step_limit=25000;
 int first;zt_postray_select(&c,(ZTPostRayLayout){0xc268,0xc2aa,-29152,9450},&first);if(c.fault)return -2;
 if(first){PUSH32(&c,0xc282);zt_backdrop_fill(&c,(ZTBackdropLayout){0x78bc,-7606,2634,2890},0);if(c.fault)return -2;}
 /* $96FC LEA queue,A3; TST.W count; BEQ $974C RTS. */
 c.a[3]=0xff11c8;FLAGS_NZ(&c,0,2);c.v=0;c.cf=0;
 zt_postray_restore(&c,first?0xc286:0xc298,-28236,-29144);if(c.fault)return -2;
 if(!first){PUSH32(&c,0xc2a4);zt_backdrop_fill(&c,(ZTBackdropLayout){0x78bc,-7606,2634,2890},0);if(c.fault)return -2;}
 /* The scratch stack is private to the adapter, not a recovered call frame. */
 memcpy(tmp+0xeff8,r+0xeff8,8);memcpy(r,tmp,sizeof tmp);*next=0x1bebe;return 0;
}

/* $C0B4/$C0CA: the common renderer's camera offset wrapper. The July
 * optional rotation path is deliberately not enabled here. */
int bzt_july_camera_offset(const BZTProfile*p,uint8_t r[65536],int restore){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||w(r,0x5ec4))return -1;
 ZTCpu c={0};c.ram=r;c.a[6]=0xff8000u;c.step_limit=6;
 zt_render_camera_offset(&c,restore?0xc0ca:0xc0b4,-29170,-29190,restore);return c.fault?-1:0;
}
/* Empty initial actor pass. Nonempty actors and queued sprites must never
 * be skipped: they stop at the original actor renderer entry instead. */
int bzt_july_empty_actor_return_to(const BZTProfile*p,uint8_t r[65536],uint32_t*next,uint32_t return_pc){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||!next||*next!=0x1bebe||(return_pc!=0x139au&&return_pc!=0x174au))return -1;
 ZTCpu c={0};c.ram=r;c.a[6]=0xff8000u;c.step_limit=16;
 int nonempty,empty;zt_actor_count(&c,0x1bebe,-22470,&nonempty);if(c.fault||nonempty)return -2;
 zt_actor_chain(&c,0x1bf4a,-28240,0xff10e8,&empty);if(c.fault||!empty)return -2;
 zt_actor_pending(&c,0x1bf98,-22464,&nonempty);if(c.fault||nonempty)return -2;
 /* $1BF9E RTS -> $C0CA; restore camera offset and return to $139A.
  * This is an empty render only, not an actor implementation. */
 if(bzt_july_camera_offset(p,r,1))return -2;
 *next=return_pc;return 0;
}

int bzt_july_empty_actor_return(const BZTProfile*p,uint8_t r[65536],uint32_t*next){return bzt_july_empty_actor_return_to(p,r,next,0x139au);}

#include "bzt_impact_render_r554.h"
#include "bzt_enemy_sprite_r564.h"
static int draw_enemy_r565(ZTCpu*c,BZTActorQueueEntry554 e);
/* Impact-only actor draw, through the same direct sprite raster as tiles. */
static int draw_impact_r554(ZTCpu*c,BZTActorQueueEntry554 e){
 BZTImpactSprite554 g;
 if(bzt_r554_impact_sprite(c,e.actor,(BZTActorProjection553){e.scale,e.center},&g))return -2;
 WR16(c,0xff10dau,g.scale);WR16(c,0xff10ceu,0);
 if(!g.width||!g.height||g.x>=128||g.y>=80||g.x+g.width<=0||g.y+g.height<=0)return 0;
 if(RD16(c,0xff1094u)!=0xffff||RD16(c,0xff1096u)!=0xffff||RD32(c,0xff3d48u)!=RD32(c,0xff3d1cu))return -2;
 return zt_shared_direct_sprite_r548(c->rom,c->rom_len,c->ram,(ZTDirectSpriteLayout){0x101fc,0x10fea,0x624a,0x8a4a},g.source,RD32(c,0xff3d48u),g.x,g.y,g.width,g.height,g.scale)<0?-2:0;
}
/* $1BF4A merges the supported impact and wall-enemy actors with the original reverse
 * tile traversal. All unknown actor callbacks remain explicitly guarded. $12344 is
 * the direct-sprite callback for property $20; the other listed callbacks
 * share its exact dimension tail at $1264C. */
int bzt_july_render_actors_to(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint32_t*next,uint32_t return_pc){
 if(!valid(p,rom,n,r)||!next||*next!=0x1bebe)return -1;
 if(w(r,0x2840))return -2;
 uint32_t end=l(r,0x11b0);
 if(end<0xff10e8||end>0xff11b0||(end-0xff10e8)%10)return -2;
 if(end==0xff10e8&&!w(r,0x283a))return bzt_july_empty_actor_return_to(p,r,next,return_pc);
 /* Transactional: an unknown visible callback does not leave partially
  * drawn sprites in the frame. Keep the original queue pointer intact. */
 uint8_t tmp[65536];memcpy(tmp,r,sizeof tmp);
 ZTCpu cpu={0};cpu.ram=tmp;cpu.rom=rom;cpu.rom_len=(uint32_t)n;
 BZTActorQueue554 actors;
 if(bzt_r554_queue_build(&cpu,&actors))return -2;
 /* $1BF5E compares the minimum actor scale with the last tile scale.
  * Equal depth draws the tile first, as in the original BGE path. */
 for(unsigned off=(end&65535);off>0x10e8||actors.count;){
  if(actors.count&&(off==0x10e8||(int16_t)actors.entry[0].scale<signedw(w(tmp,off-4)))){
   BZTActorQueueEntry554 e=actors.entry[0];int kind=bzt_r565_render_actor_kind(&cpu,e.actor);
   int draw=kind==1?draw_impact_r554(&cpu,e):kind==2?draw_enemy_r565(&cpu,e):-1;
   if(draw<0||bzt_r554_heap_leaf(&actors,0,(BZTActorQueueEntry554){0})){*next=RD32(&cpu,e.actor+0x12);return -2;}
   continue;
  }
  off-=10;
  unsigned prop=w(tmp,off+4)&255u;if(prop==0x85)prop=0x25;
  unsigned ix=(uint16_t)(prop-0x18);if(ix>=0x6b)continue;
  uint32_t handler=l(rom,0x120ee +4*ix);
  if(handler==0x1bebc||handler==0x122c2)continue;
  unsigned src_off;
  switch(handler){
  case 0x122dc:src_off=0x1000;break;
  case 0x122e8:src_off=0x2200;break;
  case 0x122f4:src_off=0x1400;break;
  case 0x12300:src_off=0x1600;break;
  case 0x1232c:src_off=0x0800;break;
  case 0x12338:src_off=0x1a00;break;
  case 0x12344:src_off=0x1c00;break;
  case 0x12350:src_off=0x1e00;break;
  case 0x1235c:src_off=0x2000;break;
  case 0x12368:src_off=0x0e00;break;
  case 0x12374:src_off=0x0a00;break;
  case 0x12380:src_off=0x0c00;break;
  case 0x1238c:src_off=0x1800;break;
  case 0x12398:src_off=0x2400;break;
  default:*next=0x1209a;return -2;
  }
  /* Verify the original branch destination and opcode layout. A callback
   * with a different dimension tail must not be treated as this sprite. */
  if(w(rom,handler)!=0x226e||w(rom,handler+2)!=0xbd44||w(rom,handler+4)!=0xd2fc||w(rom,handler+6)!=src_off||w(rom,handler+8)!=0x6000||handler+10+signedw(w(rom,handler+10))!=0x1264c){*next=0x1209a;return -2;}
  int scale=signedw(w(tmp,off+6)),x=signedw(w(tmp,off+8));
  int height=(signedw((uint16_t)(w(tmp,0xe28)-w(tmp,0x11b4)+32))*scale>>6)+40;
  int width=scale>>2, h=width;
  x=signedw((uint16_t)(x-(width>>1)));int y=signedw((uint16_t)(height-width));
  sw(tmp,0x10da,(unsigned)scale);sw(tmp,0x10ce,0);
  if(width<=0||h<=0||x>=128||y>=80||x+width<=0||y+h<=0)continue;
  if(w(tmp,0x1094)!=0xffff||w(tmp,0x1096)!=0xffff||l(tmp,0x3d48)!=l(tmp,0x3d1c)){*next=0xf8bc;return -2;}
  int rc=zt_shared_direct_sprite_r548(rom,n,tmp,(ZTDirectSpriteLayout){0x101fc,0x10fea,0x624a,0x8a4a},l(tmp,0x3d44)+src_off,l(tmp,0x3d48),x,y,(unsigned)width,(unsigned)h,(unsigned)scale);
  if(rc<0){*next=0xf8bc;return -2;}
 }
 if(bzt_july_camera_offset(p,tmp,1))return -2;
 memcpy(r,tmp,sizeof tmp);*next=return_pc;return 0;
}

/* R565 shared draw leaf, called inside the actor renderer's transaction
 * and by the detached test API. No second actor sort or sprite engine. */
static int draw_enemy_r565(ZTCpu*c,BZTActorQueueEntry554 e){
 BZTEnemySprite564 sprite;int rc=bzt_r564_enemy_plan(c,e.actor,(BZTActorProjection553){e.scale,e.center},&sprite);if(rc<=0)return rc;
 if(RD16(c,0xff1094)!=0xffff||RD16(c,0xff1096)!=0xffff||RD32(c,0xff3d48)!=RD32(c,0xff3d1c))return -1;
 for(unsigned i=0;i<sprite.count;i++){BZTEnemyPart564 t=sprite.part[i];
  if(zt_shared_direct_sprite_flip_r564(c->rom,c->rom_len,c->ram,(ZTDirectSpriteLayout){0x101fc,0x10fea,0x624a,0x8a4a},t.source,RD32(c,0xff3d48),t.x,t.y,t.width,t.height,e.scale,t.flip)<0)return -1;
 }
 return 1;
}
int bzt_july_draw_wall_enemy_r564(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint32_t actor,uint16_t scale,int16_t center){
 if(!valid(p,rom,n,r))return -1;
 uint8_t tmp[65536];memcpy(tmp,r,sizeof tmp);ZTCpu c={0};c.ram=tmp;c.rom=rom;c.rom_len=(uint32_t)n;
 int rc=draw_enemy_r565(&c,(BZTActorQueueEntry554){scale,center,actor});if(rc>0)memcpy(r,tmp,sizeof tmp);return rc;
}
