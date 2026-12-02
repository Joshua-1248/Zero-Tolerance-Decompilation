#include "screen_scale_entry_r62.h"
/* R62: separate entry semantics for 00D494 vs 00D49A.
 * The existing R42 source remains unmodified; the body below is deliberately
 * mirrored from R42 to preserve both positive and negative resampling paths. */
#include <stdint.h>
static uint32_t at(uint32_t a,int32_t delta){return (a+delta)&0xffffffu;}
static void copy_byte(const ZTBus*b,uint32_t*source,uint32_t*dest,int direction){
 uint32_t pos=*source;
 if(direction<0){/* M68000 -(An) increments/decrements before read/write */
  *source=at(*source,-1);*dest=at(*dest,-1);
  pos=*source;
 }
 b->write8(b->context,*dest,b->read8(b->context,pos));
 if(direction>0){*source=at(*source,1);*dest=at(*dest,1);}
}
int zt_r62_screen_vertical_scale(const ZTBus*b,bool from_d494){
 uint16_t raw;
 int32_t stretch,free_rows,err;
 uint32_t src,dst,s2,d2,saved;
 if(!zt41_writer(b))return -1;
 raw=zt41_r16(b,-29158);
 if(!from_d494 && raw==zt41_r16(b,-29154))return 0;
 /* Original instruction updates last_scale before processing any branch. */
 zt41_w16(b,-29154,raw);
 src=zt41_r32(b,-29010)&0xffffffu;
 dst=zt41_addr(-7642);
 if(raw==0u){
  for(unsigned i=0;i<160u;i++)b->write8(b->context,at(dst,(int32_t)i),b->read8(b->context,at(src,(int32_t)i)));
  return 1;
 }
 if((int16_t)raw>0){
  stretch=(int16_t)raw+((int16_t)raw>>2);
  free_rows=40-stretch;
  if(stretch<0||stretch>40||free_rows<0||free_rows>40)return -2;
  s2=at(src,80);d2=at(dst,80);saved=src;
  for(int32_t i=0;i<stretch;i++){
   b->write8(b->context,dst,b->read8(b->context,src));dst=at(dst,1);
   b->write8(b->context,d2,b->read8(b->context,s2));d2=at(d2,1);
  }
  err=-free_rows;
  for(int32_t i=0;i<free_rows;i++){
   copy_byte(b,&src,&dst,1);copy_byte(b,&s2,&d2,1);
   err+=40-free_rows;
   while(err>=0){src=at(src,1);s2=at(s2,1);err-=free_rows;}
  }
  src=at(saved,40);s2=at(src,80);
  stretch+=40;err=-stretch;
  for(unsigned i=0;i<40u;i++){
   b->write8(b->context,dst,b->read8(b->context,src));dst=at(dst,1);
   b->write8(b->context,d2,b->read8(b->context,s2));d2=at(d2,1);
   err+=40;
   while(err>=0){src=at(src,1);s2=at(s2,1);err-=stretch;}
  }
  return 1;
 }
 /* Negative scale: mirror the original pre-decrement pointers at A5/A3/A4/A2.
  * The first row is src+79 and is output backward from dst+79. */
 if(raw==0x8000u)return -2; /* signed NEG.W overflow; host guard only */
 stretch=-(int16_t)raw;
 stretch+=stretch>>2;
 free_rows=40-stretch;
 if(stretch<0||stretch>40||free_rows<0||free_rows>40)return -2;
 src=at(src,80);s2=at(src,80);dst=at(dst,80);d2=at(dst,80);saved=src;
 for(int32_t i=0;i<stretch;i++){
  dst=at(dst,-1);d2=at(d2,-1);
  b->write8(b->context,dst,b->read8(b->context,at(src,-1)));
  b->write8(b->context,d2,b->read8(b->context,at(s2,-1)));
 }
 err=-free_rows;
 for(int32_t i=0;i<free_rows;i++){
  copy_byte(b,&src,&dst,-1);copy_byte(b,&s2,&d2,-1);
  err+=40-free_rows;
  while(err>=0){src=at(src,-1);s2=at(s2,-1);err-=free_rows;}
 }
 src=at(saved,-41);s2=at(src,80);
 stretch+=40;err=-stretch;
 for(unsigned i=0;i<40u;i++){
  dst=at(dst,-1);d2=at(d2,-1);
  b->write8(b->context,dst,b->read8(b->context,src));
  b->write8(b->context,d2,b->read8(b->context,s2));
  err+=40;
  while(err>=0){src=at(src,-1);s2=at(s2,-1);err-=stretch;}
 }
 return 1;
}
