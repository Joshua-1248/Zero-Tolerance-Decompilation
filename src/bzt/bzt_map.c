#include "bzt_map.h"
#include <string.h>
/* Verified direct callers: $10C6..$10E0 in 3 MiB, $10C4..$10DC in June.
 * First loader $971A8 / $B94A4. Stop before floor selection/spawn setup. */
typedef struct {
 uint32_t table,entry,header_size,next_pc;
 unsigned regions;
 uint16_t current,first,second,property,reverse,aux,clear,header_ptr,count,dimensions,offsets,tail0,tail1,tail2,extra,extra_flag,packed;
} MapLayout;
static const MapLayout layouts[]={
 {0x97198,0x971a8,0x8c,0x972ce,4,0x3c70,0x8cea,0x9cea,0xa4ea,0x8bea,0xa9fc,0x3d9e,0x3c76,0x3c80,0x3cc2,0x3c82,0x3d02,0x3d04,0x3d06,0x5eca,0x5f42,0xb9fc},
 {0xb9498,0xb94a4,0x8a,0xb95a6,3,0x9398,0x6686,0x7686,0x7e86,0x6586,0x8398,0xd4c4,0x939e,0xd3a8,0xd3ea,0xd3aa,0xd42a,0xd42c,0,0,0,0x93a8}
};
static const MapLayout *layout(const BZTProfile*p){return p&&p==bzt_profile(p->revision)&&p->revision>=1&&p->revision<=2?&layouts[p->revision-1]:NULL;}
unsigned bzt_region_count(const BZTProfile*p){const MapLayout*l=layout(p);return l?l->regions:0;}
static uint16_t be16(const uint8_t*r){return (uint16_t)((uint16_t)r[0]<<8|r[1]);}
static uint32_t be32(const uint8_t*r){return (uint32_t)be16(r)<<16|be16(r+2);}
static void w16(uint8_t*r,unsigned pos,unsigned v){r[pos]=(uint8_t)(v>>8);r[pos+1]=(uint8_t)v;}
static void w32(uint8_t*r,unsigned pos,uint32_t v){w16(r,pos,v>>16);w16(r,pos+2,v);}
static int bounds(size_t off,size_t count,size_t limit){return off<=limit&&count<=limit-off;}
int bzt_map_inspect(const BZTProfile*p,const uint8_t*r,size_t size,unsigned region,BZTMap*out){
 const MapLayout*l=layout(p);if(!l||!r||size!=p->size||region>=l->regions||!out||!bounds(l->table,4*l->regions,size))return -1;
 BZTMap m={0};m.region=region;m.base=be32(r+l->table+region*4u);m.next_pc=l->next_pc;
 size_t limit=region+1u<l->regions?be32(r+l->table+(region+1u)*4u):size;
 if(limit>size||!bounds(m.base,l->header_size+6418u,limit))return -2;
 m.payload=m.base+l->header_size;if(memcmp(r+m.payload-4,"ZMAP",4))return -2;
 m.floor_count=be16(r+m.base);if(!m.floor_count||m.floor_count>BZT_MAX_FLOORS)return -2;
 unsigned total=0;size_t prev_end=0;
 for(unsigned i=0;i<m.floor_count;i++){
  const uint8_t *d=r+m.base+2+i*4u;BZTFloor f={d[0],d[1],be16(d+2),(uint16_t)total};
  size_t len=(size_t)f.width*f.height,pos=(size_t)m.base+f.source_offset;
  if(!f.width||!f.height||f.width>127||f.height>127||f.source_offset>32767u||!bounds(pos,len,limit)||(i&&pos!=prev_end)||total+len>16384u||!bounds(l->packed,total+len,65536u))return -2;
  total+=(unsigned)len;prev_end=pos+len;m.floors[i]=f;
 }
 m.packed_bytes=total;m.aux_start=m.payload+6416u;size_t pos=m.aux_start;
 const size_t first=(size_t)m.base+m.floors[0].source_offset;
 if(first<pos||first>limit)return -2;
 for(;;){if(!bounds(pos,2,first))return -2;unsigned len=be16(r+pos);pos+=2;if(!len)break;if(len<3||!bounds(pos,len-2,first))return -2;pos+=len-2;m.aux_records++;}
 if(pos!=first||!bounds(l->aux,pos-m.aux_start,l->packed))return -2;
 m.aux_end=(uint32_t)pos;
 for(unsigned i=0;i<(l->extra?3u:2u);i++){
  m.tail_offset[i]=be16(r+m.base+130+i*2u);
  if(!bounds((size_t)m.base+m.tail_offset[i],i==2?122u:1u,limit))return -2;
 }
 if((size_t)m.base+m.tail_offset[0]!=prev_end)return -2;
 *out=m;return 0;
}
int bzt_map_load_prefix(const BZTProfile*p,const uint8_t*r,size_t size,unsigned region,uint8_t ram[65536],BZTMap*out){
 if(!ram||!out)return -1;
 BZTMap m;int rc=bzt_map_inspect(p,r,size,region,&m);if(rc)return rc;
 const MapLayout*l=layout(p);const uint8_t *data=r+m.payload;
 w16(ram,l->current,region);
 memcpy(ram+l->first,data,4096);memcpy(ram+l->second,data+4096,2048);memcpy(ram+l->property,data+6144,256);
 memcpy(ram+l->aux,r+m.aux_start,m.aux_end-m.aux_start);
 /* $971FC / $B94F8: first matching tile for every possible property.
  * ADDQ.B wraps D6 to zero when no tile has the desired property. */
 for(unsigned prop=0;prop<256;prop++){unsigned t=0;while(t<256&&ram[l->property+t]!=prop)t++;ram[l->reverse+prop]=(uint8_t)t;}
 memset(ram+l->clear,0,8192);
 w32(ram,l->header_ptr,m.base);w16(ram,l->count,m.floor_count);
 for(unsigned i=0;i<BZT_MAX_FLOORS;i++){
  const uint8_t*d=r+m.base+2+i*4u;memcpy(ram+l->dimensions+2*i,d,2);memcpy(ram+l->offsets+2*i,d+2,2);
 }
 w16(ram,l->tail0,m.tail_offset[0]);w16(ram,l->tail1,m.tail_offset[1]);
 if(l->extra){w16(ram,l->tail2,m.tail_offset[2]);const uint8_t*extra=r+m.base+m.tail_offset[2];memcpy(ram+l->extra-2,extra,2);memcpy(ram+l->extra,extra+2,120);w16(ram,l->extra_flag,0);}
 /* Native per-floor copy uses byte count width*height, and replaces the ROM
  * offsets in RAM with packed offsets. It does not RLE-decompress the grid. */
 for(unsigned i=0;i<m.floor_count;i++){
  BZTFloor*f=&m.floors[i];size_t len=(size_t)f->width*f->height;
  memcpy(ram+l->packed+f->packed_offset,r+m.base+f->source_offset,len);w16(ram,l->offsets+i*2u,f->packed_offset);
 }
 *out=m;return 0;
}
/* $972CE..$973C3 / $B95A6..$B969B: original selected-floor fields,
 * property 0x77 scan, fixed-point camera origin and edge adjustment. */
static int state_valid(const MapLayout*l,const BZTMap*m,unsigned floor,const uint8_t*ram){
 if(!l||!m||!ram||m->region>=l->regions||m->floor_count>BZT_MAX_FLOORS||floor>=m->floor_count)return 0;
 if(be16(ram+l->current)!=m->region||be32(ram+l->header_ptr)!=m->base||be16(ram+l->count)!=m->floor_count)return 0;
 const BZTFloor*f=&m->floors[floor];size_t n=(size_t)f->width*f->height;
 return f->width&&f->height&&f->width<=127&&f->height<=127&&n<=16384u&&bounds(f->packed_offset,n,m->packed_bytes)&&
        bounds(l->packed+f->packed_offset,n+1u,65536u)&&be16(ram+l->offsets+2u*floor)==f->packed_offset&&
        ram[l->dimensions+2u*floor]==f->width&&ram[l->dimensions+2u*floor+1u]==f->height;
}
/* Native signed origin calculation, followed by unsigned far-edge test.
 * Coordinates are tile centers in Q8.8. */
static void axis(unsigned dim,unsigned cell,unsigned*origin,unsigned*local){
 unsigned d0=cell,d2=(cell<<8)+128u;
 if(dim>32u){if(d0<16u)d0=0;else{d0-=16u;d2=0x1080u;}}
 if(dim>32u&&d0+32u>dim){unsigned delta=d0+32u-dim;d0-=delta;d2+=delta<<8;}
 if(dim<=32u)d0=0;
 *origin=d0;*local=d2&0xffffu;
}
int bzt_floor_select_prefix(const BZTProfile*p,const BZTMap*m,unsigned floor,uint8_t ram[65536],BZTFloorState*out){
 const MapLayout*l=layout(p);if(!out||!state_valid(l,m,floor,ram))return -1;
 const BZTFloor*f=&m->floors[floor];unsigned n=(unsigned)f->width*f->height;unsigned i=0;
 const uint8_t*tiles=ram+l->packed+f->packed_offset;
 /* Original DBF starts with width*height, not width*height-1. */
 while(i<=n&&ram[l->property+tiles[i]]!=0x77u)i++;
 unsigned marker=i<=n,idx=marker?i:1u;
 BZTFloorState s={0};s.floor=floor;s.width=f->width;s.height=f->height;s.packed_offset=f->packed_offset;s.spawn_index=idx;s.marker_found=marker;s.marker_outside_floor=marker&&i==n;
 axis(s.width,idx%s.width,&s.window_x,&s.local_x_q8);axis(s.height,idx/s.width,&s.window_y,&s.local_y_q8);
 unsigned three=p->revision==BZT_PROTOTYPE_3M;
 unsigned selected=three?0x3c7au:0x93a2u,ox=three?0x3c72u:0x939au,player=three?0x0dfau:0x0df4u;
 w16(ram,selected,s.packed_offset);w16(ram,selected+2u,s.width);w16(ram,selected+4u,s.height);
 w16(ram,ox,s.window_x);w16(ram,ox+2u,s.window_y);w16(ram,player,s.local_x_q8);w16(ram,player+2u,s.local_y_q8);
 s.next_pc=three?0x973c4u:0xb969cu;s.window_helper=three?0x976bcu:0xb9994u;*out=s;return 0;
}
int bzt_floor_copy_window(const BZTProfile*p,const BZTMap*m,const BZTFloorState*s,uint8_t ram[65536]){
 const MapLayout*l=layout(p);if(!s||!state_valid(l,m,s->floor,ram))return -1;
 const BZTFloor*f=&m->floors[s->floor];unsigned three=p->revision==BZT_PROTOTYPE_3M;
 unsigned selected=three?0x3c7au:0x93a2u,ox=three?0x3c72u:0x939au;
 if(s->width!=f->width||s->height!=f->height||s->packed_offset!=f->packed_offset||
    be16(ram+selected)!=s->packed_offset||be16(ram+selected+2u)!=s->width||be16(ram+selected+4u)!=s->height||
    be16(ram+ox)!=s->window_x||be16(ram+ox+2u)!=s->window_y||s->window_x>=s->width||s->window_y>=s->height)return -1;
 unsigned src=l->packed+s->packed_offset+s->window_y*s->width+s->window_x,dest=three?0xa5fau:0x7f96u;
 if(!bounds(src,31u*s->width+32u,65536u))return -2;
 /* Source/destination don't overlap for the supported ROM layouts. */
 for(unsigned y=0;y<32;y++)memcpy(ram+dest+y*32u,ram+src+y*s->width,32);
 return 0;
}

/* July only. A6=$FF8000; signed d16 displacements map into 64 KiB RAM.
 * $976BC takes D2/D3 from the caller, not from the stored previous origin. */
static unsigned count_tile(const uint8_t *r,unsigned tile){
 unsigned count=0;for(unsigned i=0;i<0x4000;i++)count+=r[0xb9fc+i]==tile;return count;
}
static unsigned first_property(const uint8_t*r,unsigned prop){
 unsigned i=0;while(i<256&&r[0xa4ea+i]!=prop)i++;return i<256?i:255;
}
static unsigned count_property(const uint8_t*r,unsigned prop){
 unsigned tile=first_property(r,prop);return tile==255?0:count_tile(r,tile);
}
int bzt_july_floor_finish(const BZTProfile*p,const BZTMap*m,const BZTFloorState*s,uint16_t d2,uint16_t d3,uint8_t ram[65536]){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!ram||!s||!state_valid(layout(p),m,s->floor,ram))return -1;
 uint8_t tmp[65536];memcpy(tmp,ram,sizeof tmp);
 uint16_t dx=(uint16_t)(d2-s->window_x),dy=(uint16_t)(d3-s->window_y);
 uint16_t grid=(uint16_t)(dy*32u+dx),qx=(uint16_t)(dx*256u),qy=(uint16_t)(dy*256u);
 uint32_t delta=(uint32_t)(int32_t)(int16_t)grid;
 /* $976C4..$976EE: all sixteen 14-byte records, even inactive ones. */
 for(unsigned i=0;i<16;i++){unsigned a=0xef0+14*i;w16(tmp,a+8,be16(tmp+a+8)+qx);w16(tmp,a+10,be16(tmp+a+10)+qy);w32(tmp,a,be32(tmp+a)+delta);}
 /* $976F0: count-controlled linked list. Read next pointer before writes. */
 unsigned count=be16(tmp+0x283a);uint32_t ptr=be32(tmp+0x283c);
 for(unsigned i=0;i<count;i++){
  if(ptr<0xff0000u||ptr>0xffffd8u||(ptr&1u))return -2;
  unsigned a=ptr&65535u;uint32_t next=be32(tmp+a);
  w16(tmp,a+36,be16(tmp+a+36)+qx);w16(tmp,a+38,be16(tmp+a+38)+qy);ptr=next;
 }
 /* $9770E: region zero's thirty 8-byte records; byte arithmetic wraps. */
 if(!be16(tmp+0x3c70))for(unsigned i=0;i<30;i++){
  unsigned a=0x5da4+8*i;w32(tmp,a,be32(tmp+a)+delta);tmp[a+6]=(uint8_t)(tmp[a+6]+(qx>>8));tmp[a+7]=(uint8_t)(tmp[a+7]+(qy>>8));
 }
 if(bzt_floor_copy_window(p,m,s,tmp))return -3;
 /* $973C8..$974BE: scan the entire 16 KiB backing store, not just the
  * selected floor. First property match only; FF is a skip sentinel. */
 unsigned tile=first_property(tmp,0x79);tmp[0xe48]=(uint8_t)tile;w16(tmp,0xe40,tile==255?0:count_tile(tmp,tile));
 static const uint8_t props[]={0x29,0x2a,0x2b,0x2c,0x65,0x66,0x67,0x68,0x69,0x6a,0x6b,8,9,10,0x27};
 unsigned total=0;for(unsigned i=0;i<sizeof props;i++)total+=count_property(tmp,props[i]);
 for(unsigned i=0xec;i<=0xf7;i++)if(i<=0xef||i>=0xf4)total+=2u*count_tile(tmp,i);
 w16(tmp,0xe42,total);w16(tmp,0xe46,be16(tmp+0xe46)+count_property(tmp,0x25));
 memcpy(ram,tmp,sizeof tmp);return 0;
}
int bzt_july_region_resources(const BZTProfile*p,const uint8_t*r,size_t n,unsigned region,uint8_t ram[65536]){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!r||n!=p->size||!ram||region>=4||be16(ram+0x3c70)!=region)return -1;
 const uint8_t*src=r+0x97a40+56*region;
 for(unsigned i=0;i<14;i++)if(be32(src+4*i)>=n)return -2;
 memcpy(ram+0x3d10,src,56);return 0;
}
int bzt_july_window_cell(const uint8_t ram[65536],unsigned cell,unsigned*packed,unsigned*metadata){
 if(!ram||cell>=1024||!packed||!metadata)return -1;
 unsigned width=be16(ram+0x3c7c),height=be16(ram+0x3c7e),x=be16(ram+0x3c72)+(cell&31),y=be16(ram+0x3c74)+(cell>>5);
 /* Original routine does not clip to dimensions; protect the host's
  * 16 KiB packed map allocation while preserving stride/offset math. */
 unsigned index=be16(ram+0x3c7a)+y*width+x;
 if(!width||width>127||!height||height>127||index>=0x4000)return -2;
 *packed=0xb9fc+index;*metadata=0x3d9eu+(index>>1);return 0;
}
int bzt_july_store_window_cell(uint8_t ram[65536],unsigned cell){
 unsigned packed,metadata;int rc=bzt_july_window_cell(ram,cell,&packed,&metadata);if(rc)return rc;
 ram[packed]=ram[0xa5fa+cell];return 0;
}
