#ifndef BZT_SPECIAL_WALL_R548_H
#define BZT_SPECIAL_WALL_R548_H
/* July original $8B50 dispatch subset: no-op, solid and projected records.
 * No sprite compositor, world mutation ($25) or enemy creation is faked.
 * The renderer includes this after its big-endian and map helpers. */
static inline int bzt_r548_special(const uint8_t*rom,size_t n,uint8_t*r,uint32_t cell,unsigned dx,unsigned dy,unsigned prop,unsigned *result){
 if(prop<6||prop>0x94||prop==0x25||cell<0xffa5fa||cell>=0xffa9fa||n<0x1209a)return -1;
 uint32_t h=l(rom,0x8b84+4*prop);
 switch(h){
 case 0x8dde: if(w(rom,h)!=0x4243||w(rom,h+2)!=0x4e75)return -1;*result=0;return 0;
 case 0x8de2: *result=1;return 0;
 case 0x8de8: case 0x8df6:{
  /* $D166/$D1A2 replace just the selected metadata nibble; $D1A2
   * also increments the original statistic word. */
  unsigned packed=0,meta=0;
  if(!w(r,0xea6)&&bzt_july_window_cell(r,cell-0xffa5fa,&packed,&meta))return -1;
  sl(r,0x3d5e,cell);
  if(!w(r,0xea6)){
   unsigned shift=(packed&1)?0:4;
   r[meta]=(uint8_t)((r[meta]&~(15u<<shift))|((h==0x8de8?1u:0u)<<shift));
   if(h==0x8df6)sw(r,0xe36,w(r,0xe36)+1);
  }
  *result=1;return 0;
 }
 case 0x8dd8:{
  /* $12008: duplicate cell key, ten-byte bounded record, original
   * signed fixed-point projection and DIVS low-word semantics. */
  uint32_t end=l(r,0x11b0);unsigned keyx=dx&65535,keyy=dy&65535;
  uint32_t key=(keyx<<16)|keyy;
  if(end<0xff10e8||end>0xff11b0||(end-0xff10e8)%10)return -1;
  unsigned off=end&65535;
  for(unsigned a=0x10e8;a<off;a+=10)if(l(r,a)==key){*result=0;return 0;}
  if(end==0xff11b0){*result=0;return 0;}
  /* MULS signed word; ADD/SUB long wrap, then ASR #6. */
  int x=signedw((uint16_t)(((keyx+w(r,0xe14))<<8)+128-w(r,0xdfa)));
  int y=signedw((uint16_t)(((keyy+w(r,0xe16))<<8)+128-w(r,0xdfc)));
  int sn=signedw(w(r,0xe0e)),cs=signedw(w(r,0xe10));
  uint32_t depth_bits=(uint32_t)(x*sn)+(uint32_t)(y*cs);
  int32_t depth=(int32_t)depth_bits>>6;
  /* Original writes key/class even if depth rejects, but does not
   * advance the queue pointer until projection succeeds. */
  sl(r,off,key);sw(r,off+4,prop);
  if(depth>=2){
   int32_t lateral=(int32_t)((uint32_t)(y*sn)-(uint32_t)(x*cs));
   int divisor=signedw((uint16_t)depth);
   if(!divisor)return -1;
   int64_t q=(int64_t)lateral/divisor,scale=65536/divisor;
   unsigned qword=q<-32768||q>32767?(uint16_t)lateral:(uint16_t)q;
   unsigned sword=scale<-32768||scale>32767?0:(uint16_t)scale;
   sw(r,off+6,sword);sw(r,off+8,qword+64);sl(r,0x11b0,end+10);
  }
  *result=0;return 0;
 }
 default:return -1;
 }
}
#endif
