#ifndef ZT_BZT_LIVE_HUD_R543_H
#define ZT_BZT_LIVE_HUD_R543_H
#include "bzt_game_motion_r540.h"
#include "vdp_command_queue_r40.h"
/* July $113EA..$114F9 corresponds to retail $108D6..$109E5.
 * Reuse the existing native inventory animation leaf against retail logical
 * offsets, translating only its emitted tile base ($E49F vs $E4B0). */
static inline int bzt_r543_hud_icons(ZTCpu*c){
 uint32_t q=RD32(c,0xff003eu),lim=RD32(c,0xff0036u);
 unsigned count=RD16(c,0xff0042u);
 if(q<0xff0044u||lim!=0xff0544u||q>lim-72u||(q-0xff0044u)%8u||count<1||count>118)return -2;
 for(unsigned i=0;i<5;i++)if(RD8(c,0xff1080u+i)>4||RD8(c,0xff1088u+i)>3)return -2;
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;
 memcpy(ram+0x104a,c->ram+0x1080,5);memcpy(ram+0x1052,c->ram+0x1088,5);
 WR16(&native,0xff0042u,count);native.a[2]=0xff0044u;
 if(bzt_r540_native(&native,0x108d6u))return -1;
 if(native.a[2]<0xff0044u||native.a[2]>0xff006cu||(native.a[2]-0xff0044u)%8u)return -1;
 unsigned n=(native.a[2]-0xff0044u)/8u;
 if(RD16(&native,0xff0042u)!=count+n)return -1;
 for(unsigned i=0;i<n;i++){
  uint32_t at=0xff0044u+8u*i;unsigned tile=RD16(&native,at+4);
  if(tile<0xe4b0u||tile>0xe4f0u)return -1;
  WR16(&native,at+4,tile-0x11u);
 }
 memcpy(c->ram+(q&65535u),ram+0x44,n*8u);memcpy(c->ram+0x1088,ram+0x1052,5);
 q+=n*8u;count+=n;
 /* Identical four fixed screen-edge sprites at July $F840..$F88A
  * and retail $ECEA..$ED32. */
 static const uint16_t y[]={0xf8,0xf8,0x88,0x88},x[]={1,0,1,0};
 unsigned link=count|0x300u;
 for(unsigned i=0;i<4;i++){WR16(c,q,y[i]);WR16(c,q+2,link+i);WR16(c,q+4,0x8001u);WR16(c,q+6,x[i]);q+=8;}
 WR16(c,0xff0042u,count+4u);WR32(c,0xff003eu,q);
 return c->fault?-1:0;
}
/* Original July first weapon load branch $12904..$129D4. Later weapon
 * callbacks are not substituted with retail callbacks. */
static inline int bzt_r543_weapon_load(ZTCpu*c,const ZTBus*bus,uint32_t*next,int *immediate){
 if(*next!=0x12904u||!immediate)return -1;
 *immediate=0;
 unsigned requested=RD8(c,0xff1087u),current=RD8(c,0xff1086u),timer=RD16(c,0xff108eu);
 if(RD16(c,0xff1090u)||(requested&0x80u)||requested==current||timer<24u||timer>32u||RD16(c,0xff5ec4u)||RD16(c,0xff0df0u))return -2;
 /* Fire edge is dispatched before weapon lowering/loading. */
 if(requested>17u)requested=0;
 uint32_t source=RD32(c,0x129d6u+4u*requested),q=RD32(c,0xff0036u);
 if(source>c->rom_len||c->rom_len-source<0x2a0u||q!=0xff0544u)return -2;
 WR16(c,0xff108eu,32);WR8(c,0xff1087u,255);WR8(c,0xff1086u,requested);
 if(zt_vdp_command_enqueue_r40(bus,0x150,source,0x9de0))return -1;
 *immediate=source==0x15d6d8u;
 *next=*immediate?0x1298eu:0xf88eu;
 return c->fault?-1:0;
}
/* Original $12A26 idle continuation and roster weapon sprite callbacks. */
static inline int bzt_r545_idle_weapon(ZTCpu*c,uint32_t*next,int raise){
 if(*next!=0x12904u)return -2;
 if(RD16(c,0xff1090u)||RD16(c,0xff0df0u)||RD16(c,0xff5ec4u))return -2;
 unsigned kind=RD8(c,0xff1086u),timer=RD16(c,0xff108eu);
 if(kind!=0u&&kind!=2u&&kind!=8u&&kind!=12u)return -2;
 if(RD32(c,0x12a68u+4u*kind)!=(kind==0?0x130eeu:kind==2?0x12ab0u:kind==8?0x1395au:0x13844u))return -2;
 uint32_t q=RD32(c,0xff003eu);unsigned count=RD16(c,0xff0042u);
 if(q<0xff0044u||q>0xff0544u-16u||(q-0xff0044u)%8u||count>124u)return -2;
 if(raise&&timer)timer--;
 WR16(c,0xff108eu,timer);
 if(kind==2u){*next=0xf88eu;return 0;}
 unsigned dy=(timer+RD16(c,0xff0e52u))&65535u,dx=(RD16(c,0xff0e52u)+RD16(c,0xff0e50u))&65535u;
 if(kind==0){
  unsigned y=(RD16(c,0x136b0u)+dy)&65535u;
  if(y<32768u&&y>0xf8u){*next=0xf88eu;return 0;}
  for(unsigned i=0;i<2;i++){
   uint32_t a=0x136b0u+8u*i;WR16(c,q,RD16(c,a)+dy);WR16(c,q+2,RD16(c,a+2)|count++);WR16(c,q+4,RD16(c,a+4));WR16(c,q+6,RD16(c,a+6)+dx);q+=8;
  }
 }else{
  WR16(c,q,dy+0xd9u);WR16(c,q+2,0xb00u|count++);WR16(c,q+4,0xa4efu);WR16(c,q+6,dx+0x114u);q+=8;
 }
 WR32(c,0xff003eu,q);WR16(c,0xff0042u,count);*next=0xf88eu;return c->fault?-1:0;
}
/* $12904..$12A38: lower old weapon by eight, load on reaching 32,
 * clear same-kind requests without advancing the raise timer that frame. */
static inline int bzt_r545_weapon(ZTCpu*c,const ZTBus*bus,uint32_t*next,int*immediate){
 *immediate=0;
 if(*next!=0x12904u||RD16(c,0xff1090u)||RD16(c,0xff0df0u)||RD16(c,0xff5ec4u))return -2;
 unsigned current=RD8(c,0xff1086u),requested=RD8(c,0xff1087u),timer=RD16(c,0xff108eu);
 if(timer>32u||(requested!=255u&&requested>17u))return -2;
 if(requested==255u)return bzt_r545_idle_weapon(c,next,1);
 if(requested==current){WR8(c,0xff1087u,255);return bzt_r545_idle_weapon(c,next,0);}
 if(requested!=0u&&requested!=2u&&requested!=8u&&requested!=12u)return -2;
 if(timer+8u>=32u)return bzt_r543_weapon_load(c,bus,next,immediate);
 WR16(c,0xff108eu,timer+8u);return bzt_r545_idle_weapon(c,next,0);
}
static inline int bzt_r543_hud_finish(ZTCpu*c,uint32_t*next){
 if(*next!=0xf88eu)return -1;
 uint32_t q=RD32(c,0xff003eu);unsigned count=RD16(c,0xff0042u);
 if(q<0xff0044u||q>0xff0544u-8u||(q&1u)||count>126u)return -2;
 if(RD16(c,0xff5f42u)==1){WR16(c,q,0xb6);WR16(c,q+2,count|0x500u);WR16(c,q+4,0xe53d);WR16(c,q+6,0x89);WR16(c,0xff0042u,count+1);WR32(c,0xff003eu,q+8);}
 *next=0x1756u;return c->fault?-1:0;
}
/* July $1498A, $11A5E: the region-zero roster's type-1 timed
 * equipment (slot 6). The original callback debits 0x100 every 128
 * ticks, phase shifted by 48. It sets the VDP address for the count
 * field but returns without writing pixels; don't invent a digit draw.
 * The depletion path clears the slot and sets $AA72. Other override
 * callbacks remain bounded. Use the same host VDP command bus. */
static inline int bzt_r557_inventory_tick(ZTCpu*c,const ZTBus*bus,uint32_t*next,int infinite_items){
 if(*next!=0x1762u)return -1;
 *next=0x1498au;
 unsigned tick=RD16(c,0xff0ee0u),a=RD16(c,0xff1094u),b=RD16(c,0xff1096u),slot=RD16(c,0xff1098u);
 if(!(a&0x8000u)||!(b&0x8000u))return -2;
 if(!((tick+48u)&127u)&&!(slot&0x8000u)){
  *next=0x11a5eu;
  if(slot!=6u||RD16(c,0xff0002u)||RD16(c,0xff1060u+4u*slot)!=1u||!bus||!bus->write32)return -2;
  unsigned addr=0x93e0u+512u*slot,amount=RD16(c,0xff1062u+4u*slot);
  if(infinite_items&&amount){*next=0x1768u;return c->fault?-1:0;}
  if(amount>0x100u){WR16(c,0xff1062u+4u*slot,amount-0x100u);addr+=0x68u;}
  else{WR16(c,0xff2a72u,1u);WR16(c,0xff1060u+4u*slot,0);WR16(c,0xff1062u+4u*slot,0);}
  bus->write32(bus->context,0xc00004u,((uint32_t)((addr&0x3fffu)|0x4000u)<<16)|(addr>>14));
  if(amount<=0x100u)WR16(c,0xff1098u,RD16(c,0xff1060u+4u*6u)==1u?6u:65535u);
 }
 *next=0x1768u;return c->fault?-1:0;
}
static inline int bzt_r545_inventory_tick(ZTCpu*c,const ZTBus*bus,uint32_t*next){return bzt_r557_inventory_tick(c,bus,next,0);}
/* Original sprite list finalization and common DMA enqueue at $1768..$179C.
 * The original hardware list terminates via the last link byte, NOT a new
 * sprite record. The DMA command list is separately terminated by -1. */
static inline int bzt_r543_frame_close(ZTCpu*c,const ZTBus*bus,uint32_t*next){
 if(*next!=0x1768u)return -1;
 uint32_t start=0xff0044u,q=RD32(c,0xff003eu),dma=RD32(c,0xff0036u);
 if(q<start||q>0xff0544u||(q-start)%8u||dma<0xff0544u||dma>0xff06c0u-18u||(dma&1u))return -2;
 if(q==start){WR32(c,q,0);WR32(c,q+4,0);q+=8;}
 else WR8(c,q-5u,0);
 if(zt_vdp_command_enqueue_r40(bus,(uint16_t)((q-start)/2u),start,0xb800))return -1;
 WR32(c,RD32(c,0xff0036u),0xffffffffu);
 *next=0x179eu;return c->fault?-1:0;
}
#endif
