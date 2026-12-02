#include "bzt_frontend_graphics.h"
#include "bzt_sound_dispatch.h"
#include <string.h>
#define CTRL 0xc00004u
#define DATA 0xc00000u
#define FLAG 0xff5f44u
#define LEFT 0xff6044u
#define RIGHT 0xff6144u
#define LIMIT 65536u
static uint32_t command(unsigned v){return ((uint32_t)(0x4000u|(v&0x3fffu))<<16)|(v>>14);}
static int good(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,BZTGraphicsResult*out){return p&&p==bzt_profile(p->revision)&&r&&n==p->size&&b&&b->write8&&b->write16&&b->write32&&out;}
typedef struct {const ZTBus*b;BZTGraphicsResult*out;uint8_t f[256],l[256],r[256],visiting[256];uint32_t pack;unsigned used;} Expand;
static int expand(Expand*x,uint8_t c){
 if(x->f[c]){
  if(x->visiting[c])return -3;
  x->visiting[c]=1;int rc=expand(x,x->l[c]);if(!rc)rc=expand(x,x->r[c]);x->visiting[c]=0;return rc;
 }
 if(x->out->bytes>=LIMIT)return -4;
 x->pack=(x->pack<<8)|c;x->out->bytes++;
 if(++x->used==4){x->b->write32(x->b->context,DATA,x->pack);x->out->longwords++;x->used=0;x->pack=0;}
 return 0;
}
int bzt_graphics_unpack(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint32_t src,unsigned tile,BZTGraphicsResult*out){
 if(!good(p,r,n,b,out)||p->revision!=BZT_PROTOTYPE_3M||src>=n||tile>=2048)return -1;
 memset(out,0,sizeof *out);out->end_offset=src;Expand x={.b=b,.out=out};size_t at=src;
 b->write16(b->context,CTRL,0x8f02);b->write32(b->context,CTRL,command(tile*32));
 while(at<n){
  unsigned count=r[at++];if(count==255){out->end_offset=at;return 0;}if(!count||n-at<count*3u)return -2;
  /* Native DBF clears 257 flag bytes, including the first byte of the
   * adjacent left-child table. Non-present child bytes are untouched. */
  memset(x.f,0,sizeof x.f);x.l[0]=0;for(unsigned i=0;i<=256;i++)b->write8(b->context,FLAG+i,0);
  for(unsigned i=0;i<count;i++){unsigned c=r[at++];x.f[c]=1;x.l[c]=r[at++];x.r[c]=r[at++];b->write8(b->context,FLAG+c,1);b->write8(b->context,LEFT+c,x.l[c]);b->write8(b->context,RIGHT+c,x.r[c]);}
  at+=at&1u;if(at>n||n-at<2)return -2;unsigned len=(unsigned)r[at]*256u+r[at+1];at+=2;
  if(!len)len=65536u; /* original SUBQ.W then DBF */
  if(n-at<len)return -2;
  for(unsigned i=0;i<len;i++){int rc=expand(&x,r[at++]);if(rc)return rc;}
  at+=at&1u;out->blocks++;out->end_offset=at;
 }
 return -2;
}
int bzt_frontend_font(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,int menu,BZTGraphicsResult*out){
 if(!good(p,r,n,b,out)||(menu!=0&&menu!=1))return -1;
 if(p->revision==BZT_PROTOTYPE_3M)return bzt_graphics_unpack(p,r,n,b,0x14d038,menu?0x4b0:0x10,out);
 memset(out,0,sizeof *out);b->write32(b->context,CTRL,menu?0x56000002u:0x40200000u);
 for(unsigned at=0x1544da;at<0x1544da+4800;at+=4){uint32_t v=((uint32_t)r[at]<<24)|((uint32_t)r[at+1]<<16)|((uint32_t)r[at+2]<<8)|r[at+3];b->write32(b->context,DATA,v);out->longwords++;}
 out->bytes=4800;out->end_offset=0x1544da+4800;return 0;
}
static void raw_longs(const ZTBus*b,const uint8_t*r,unsigned at,unsigned count){
 for(unsigned k=0;k<count;k++,at+=4){uint32_t v=((uint32_t)r[at]<<24)|((uint32_t)r[at+1]<<16)|((uint32_t)r[at+2]<<8)|r[at+3];b->write32(b->context,DATA,v);}
}
int bzt_frontend_menu_assets(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,BZTGraphicsResult*out,uint32_t*next){
 if(!good(p,r,n,b,out)||!next)return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;*next=big?0x23c32:0x556a8;
 b->write32(b->context,CTRL,0x55c00002);raw_longs(b,r,big?0x8367c:0xaa764,16);
 BZTGraphicsResult font;int rc=bzt_frontend_font(p,r,n,b,1,&font);if(rc)return rc;
 if(big){rc=bzt_graphics_unpack(p,r,n,b,0x245d4,1,out);if(rc)return rc;}
 else{memset(out,0,sizeof *out);b->write32(b->context,CTRL,0x40200000);raw_longs(b,r,0x56068,6880);out->bytes=27520;out->longwords=6880;out->end_offset=0x5cbe8;}
 out->bytes+=font.bytes+64;out->longwords+=font.longwords+16;out->blocks+=font.blocks;*next=big?0x23c70:0x556f8;return 0;
}
int bzt_frontend_menu_prepare(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,BZTGraphicsResult*out,uint32_t*next){
 if(!good(p,r,n,b,out)||!next||!b->read16)return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;*next=big?0x23c16:0x55682;
 /* Original clear-CRAM and clear-VRAM routines precede mode setup. */
 b->write32(b->context,CTRL,0xc0000000);for(unsigned k=0;k<64;k++)b->write16(b->context,DATA,0);
 b->write32(b->context,CTRL,0x40000000);for(unsigned k=0;k<32768;k++)b->write16(b->context,DATA,0);
 const uint16_t pre[]={0x8004,0x8164,0x8230,0x8330,0x8407,0x855c,0x8700,0x8a00};
 const uint16_t post[]={0x8c81,0x8d2f,0x8f02,0x9011,0x9100,0x9200};
 for(unsigned k=0;k<sizeof pre/sizeof *pre;k++)b->write16(b->context,CTRL,pre[k]);
 b->write16(b->context,CTRL,b->read16(b->context,big?0xff2c66:0xff2bdc)==0x2100?0x8b08:0x8b00);
 for(unsigned k=0;k<sizeof post/sizeof *post;k++)b->write16(b->context,CTRL,post[k]);
 b->write32(b->context,0xff06f4,0x78000002);
 b->write32(b->context,CTRL,0x40000010);b->write16(b->context,DATA,0);
 b->write32(b->context,CTRL,0x40020010);b->write16(b->context,DATA,0);
 int rc=bzt_frontend_menu_assets(p,r,n,b,out,next);if(rc)return rc;
 /* Original $21EFA/$1C4AE, 40x28 cells, 64-cell row pitch, tile +1. */
 unsigned at=big?0x23d14:0x557a8;
 for(unsigned y=0;y<28;y++){b->write32(b->context,CTRL,command(0xe000u+y*128u));for(unsigned x=0;x<40;x++,at+=2)b->write16(b->context,DATA,(uint16_t)(((unsigned)r[at]*256+r[at+1])+1u));}
 unsigned palette[2]={big?0x28664:0x5cbe8,big?0x81c3c:0x6b6a0};
 for(unsigned k=0;k<2;k++)for(unsigned i=0;i<8;i++){unsigned a=palette[k]+4*i;uint32_t v=((uint32_t)r[a]<<24)|((uint32_t)r[a+1]<<16)|((uint32_t)r[a+2]<<8)|r[a+3];b->write32(b->context,(k?0xff07d8:0xff0778)+4*i,v);}
 *next=big?0x23cb8:0x55746;return 0;
}
int bzt_frontend_prefix(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint16_t sr,unsigned poll,uint32_t*next){
 if(!p||p!=bzt_profile(p->revision)||!r||n!=p->size||!b||!b->read16||!b->write16||!next||!poll)return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;uint32_t pending=big?0xff2a52:0xff29c8;uint16_t id=b->read16(b->context,pending);*next=0xdae;
 if(id<=2||id==(big?0x42:0x88)){BZTSoundDispatchResult d;int rc=bzt_sound_flush(p,r,n,b,sr,poll,&d);if(rc)return rc;}
 b->write16(b->context,big?0xff2c5c:0xff2bd2,0);b->write16(b->context,big?0xff2a66:0xff29dc,0);
 *next=big?0x223f0:0x53e28;return 0;
}
