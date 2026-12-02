#ifndef ZT_BZT_WEAPON_R546_H
#define ZT_BZT_WEAPON_R546_H
#include "bzt_live_hud_r543.h"
#include "bzt_player_r539.h"
/* Narrow ROM layout bridge for the existing retail native digit and message
 * routines. Only original BZT data reads and VDP writes are permitted. */
typedef struct { ZTCpu *source; const ZTBus *bus; int message_clear; } BZTUIBridge546;
static inline uint32_t bzt_r546_ui_read(ZTCpu*c,uint32_t a,unsigned n){
 BZTUIBridge546 *s=c->user;uint32_t src;
 if(a>=0x15a06eu&&a+n<=0x15a06eu+168u)src=a-0x15a06eu+0x164148u;
 else if(a>=0x1e04cu&&a+n<=0x1e04cu+118u)src=a-0x1e04cu+0x20a3cu;
 else if((a>=0x21082u&&a+n<=0x210fau)||(a>=0x20d16u&&a+n<=0x20f6eu))src=a;
 else {FAULT(c,c->last_pc,a);return 0;}
 if(src+n>s->source->rom_len){FAULT(c,c->last_pc,src);return 0;}
 uint32_t v=0;for(unsigned i=0;i<n;i++)v=(v<<8)|s->source->rom[src+i];return v;
}
static inline void bzt_r546_ui_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
 BZTUIBridge546*s=c->user;
 if(n!=2||(a!=0xc00000u&&a!=0xc00002u&&a!=0xc00004u&&a!=0xc00006u)){FAULT(c,c->last_pc,a);return;}
 if(a<=0xc00002u&&s->message_clear&&v==0xe573u)v=0xe514u;
 s->bus->write16(s->bus->context,a&~2u,(uint16_t)v);
}
static inline int bzt_r546_digits(ZTCpu*c,const ZTBus*bus,unsigned count){
 if(!c||!c->rom||!bus||!bus->write16||c->rom_len<0x164148u+168u)return -1;
 uint8_t ram[65536]={0};BZTUIBridge546 bridge={c,bus,0};ZTCpu native={0};
 native.ram=ram;native.user=&bridge;native.io_read=bzt_r546_ui_read;native.io_write=bzt_r546_ui_write;
 native.d[0]=count;native.a[4]=0xc00000u;
 return bzt_r540_native(&native,0x1df54u);
}
/* July $20AEA..$20CBA text-message path, relocated from retail
 * $1E0FA. Only source-verified low-ammo and supported pickup messages (no voice) are
 * admitted; timer, FIFO shifting, glyph writes and expiry use retail C. */
static inline int bzt_r546_messages(ZTCpu*c,const ZTBus*bus){
 unsigned n=RD16(c,0xff0910u),timer=RD16(c,0xff0912u);
 if(!n&&!timer)return 0;
 if(n>16||timer>20||RD16(c,0xff2a76u)||RD16(c,0xff0002u)||RD16(c,0xff2a60u))return -2;
 for(unsigned i=0;i<n;i++){unsigned at=RD32(c,0xff08d0u+4u*i);
  if(at!=0x21082u&&at!=0x210aau&&at!=0x210d2u&&at!=0x20d16u&&at!=0x20e06u&&at!=0x20eceu)return -2;
 }
 if(!bus||!bus->write16||c->rom_len<0x210fau)return -1;
 uint8_t ram[65536]={0};BZTUIBridge546 bridge={c,bus,timer!=0};ZTCpu native={0};
 native.ram=ram;native.user=&bridge;native.io_read=bzt_r546_ui_read;native.io_write=bzt_r546_ui_write;
 memcpy(ram+0x8ce,c->ram+0x8d0,68);ram[0x15]=RD8(c,0xff0015u);
 if(bzt_r540_native(&native,0x1e0fau))return -1;
 memcpy(c->ram+0x8d0,ram+0x8ce,68);WR16(c,0xff088eu,RD16(&native,0xff088cu));return 0;
}
/* July $117E4..$118CA, active slot debit. The original subtracts $100 only above $100; BLS at $1181C clears on equality or below.
 * The prototype adds a statistic at $0E3A, twice on the clear branch. */
static inline int bzt_r546_debit(ZTCpu*c,const ZTBus*bus){
 unsigned slot=RD8(c,0xff1080u),used=RD8(c,0xff1085u);
 if(slot>=5||!used||used>5||RD16(c,0xff0002u)||(RD16(c,0xff1060u+4u*slot)!=12u&&RD16(c,0xff1060u+4u*slot)!=8u))return -2;
 if(!bus||!bus->write16||!bus->write32)return -1;
 uint32_t item=0xff1060u+4u*slot;unsigned amount=RD16(c,item+2),addr=0x93e0u+512u*slot;
 unsigned n=RD16(c,0xff0910u);
 if(amount>0x100u&&amount-0x100u>=0x200u&&amount-0x100u<0x300u&&n>16)return -2;
 WR32(c,0xff0e3au,RD32(c,0xff0e3au)+0x100u);
 if(amount>0x100u){
  amount-=0x100u;WR16(c,item+2,amount);
  if(amount>=0x200u&&amount<0x300u&&n<16){WR32(c,0xff08d0u+4u*n,0x210d2u);WR16(c,0xff0910u,n+1u);}
  addr+=0x68u;bus->write32(bus->context,0xc00004u,((uint32_t)(0x4000u|(addr&0x3fffu))<<16)|(addr>>14));
  return bzt_r546_digits(c,bus,(((amount-1u)&65535u)>>8)+1u);
 }
 WR32(c,0xff0e3au,RD32(c,0xff0e3au)+0x100u);WR16(c,0xff2a72u,1);WR32(c,item,0);
 WR8(c,0xff1085u,used-1u);WR8(c,0xff1087u,0);
 bus->write32(bus->context,0xc00004u,((uint32_t)(0x4000u|(addr&0x3fffu))<<16)|(addr>>14));
 for(unsigned i=0;i<128;i++)bus->write32(bus->context,0xc00000u,0);
 return c->fault?-1:0;
}
static inline int bzt_r546_sprite(ZTCpu*c,unsigned y,unsigned size,unsigned tile,unsigned x){
 unsigned q=RD32(c,0xff003eu),count=RD16(c,0xff0042u);
 if(q<0xff0044u||q>0xff0544u-8u||(q-0xff0044u)%8u||count>127)return -2;
 WR16(c,q,y);WR16(c,q+2,size|count);WR16(c,q+4,tile);WR16(c,q+6,x);
 WR32(c,0xff003eu,q+8);WR16(c,0xff0042u,count+1);return c->fault?-1:0;
}
static inline int bzt_r546_sprite_rom(ZTCpu*c,uint32_t a){return bzt_r546_sprite(c,RD16(c,a),RD16(c,a+2),RD16(c,a+4),RD16(c,a+6));}
#include "bzt_weapon_kind8_r547.h"
/* July 13146..1348A, the two normal unarmed swing directions. A hit
 * query on phase four is admitted only for an empty actor list and a
 * passable point using the shared retail collision probe. No fake hits. */
static inline int bzt_r546_punch(ZTCpu*c,uint32_t*next){
 unsigned phase=RD16(c,0xff1090u),direction=RD16(c,0xff1092u);
 if(phase<1||phase>7||(direction!=2&&direction!=3))return -2;
 if(phase==4){
  if(RD16(c,0xff283au)||RD16(c,0xff2c5cu)||RD32(c,0xff104eu)!=0xffa5fau)return -2;
  int x=(int16_t)RD16(c,0xff0dfau)+(int16_t)RD16(c,0xff0e0eu)/4;
  int y=(int16_t)RD16(c,0xff0dfcu)+(int16_t)RD16(c,0xff0e10u)/4;
  /* ASR.W #2 rounds negative values toward minus infinity. */
  if((int16_t)RD16(c,0xff0e0eu)<0&&(RD16(c,0xff0e0eu)&3u))x--;
  if((int16_t)RD16(c,0xff0e10u)<0&&(RD16(c,0xff0e10u)&3u))y--;
  ZTMapCollisionR11 map={c->ram+0xa5fa,1024,c->ram+0xa4ea,c->rom+0xec6c};uint8_t shape;
  if(bzt_r547_probe(&map,x,y,&shape)||shape){*next=0x13642u;return -2;}
 }
 static const unsigned offset[]={0,0,8,16,24,16,8,0};
 unsigned a=(direction==2?0x136c0u:0x13680u)+offset[phase];
 int rc=bzt_r546_sprite_rom(c,a);if(rc)return rc;
 if(phase>=3&&phase<=5){rc=bzt_r546_sprite_rom(c,a+16u);if(rc)return rc;}
 WR16(c,0xff1090u,phase==7?0:phase+1);*next=0xf88eu;return 0;
}
/* July $13844..$138B6: recoil plus second sprite on phase two. */
static inline int bzt_r546_kind12(ZTCpu*c,uint32_t*next){
 unsigned p=RD16(c,0xff1090u);if(p<1||p>4)return -2;
 unsigned y=0xd9u+RD16(c,0xff108eu)+RD16(c,0xff0e52u)+(int8_t)RD8(c,0x13f30u+p);
 unsigned x=0x114u+RD16(c,0xff0e50u)+RD16(c,0xff0e52u);
 int rc=bzt_r546_sprite(c,y,0xb00u,0xa4efu,x);if(rc)return rc;
 if(p==1){rc=bzt_r546_sprite(c,y-5u,0xa00u,0xa4fbu,x-1u);if(rc)return rc;}
 WR16(c,0xff1090u,p==4?0:p+1);*next=0xf88eu;return 0;
}
/* July $1348C..$13564: side-swing DMA and three sprite poses.
 * $1E4FA returns -1 for an empty actor list and clears its scan count.
 * Leave nonempty actor hits outside this bounded path. */
static inline int bzt_r547_side_punch(ZTCpu*c,const ZTBus*bus,uint32_t*next){
 unsigned phase=RD16(c,0xff1090u),dir=RD16(c,0xff1092u);
 if(dir>1||phase<1||phase>5)return -2;
 if(phase==2&&RD16(c,0xff283au)){*next=0x1e4fau;return -2;}
 if(phase==1||phase==5){
  if(zt_vdp_command_enqueue_r40(bus,0x150,phase==1?0x15d458u:0x15d6d8u,0x9de0u))return -1;
 }else{
  int rc=bzt_r546_sprite_rom(c,0x136f0u+24u*dir+8u*(phase-2u));if(rc)return rc;
  if(phase==2)WR16(c,0xff1022u,0);
 }
 WR16(c,0xff1090u,phase==5?0:phase+1);*next=0xf88eu;return c->fault?-1:0;
}
/* $12904 fire edge and $1417C dispatch. Raised weapon required for
 * supported callbacks. Held B does not retrigger the original edge. */
static inline int bzt_r557_weapon(ZTCpu*c,const ZTBus*bus,uint32_t*next,int*immediate,int(*sound)(void*,unsigned),void*ctx,int infinite_ammo){
 *immediate=0;
 if(*next!=0x12904u||RD16(c,0xff0df0u)||RD16(c,0xff5ec4u))return -2;
 unsigned b=RD8(c,0xff002eu),old=RD8(c,0xff0032u),kind=RD8(c,0xff1086u),request=RD8(c,0xff1087u),phase=RD16(c,0xff1090u),timer=RD16(c,0xff108eu);
 if((b&16u)&&!(old&16u)&&!timer&&(request==255||request==kind)){
  if(kind!=0&&kind!=12&&kind!=8){*next=0x1417cu;return -2;}
  if(!phase||kind==8){
   if(!sound)return -1;
   if(kind==0){unsigned d=3u-((b&2u)?2u:0u)-((b&8u)?1u:0u);WR16(c,0xff1092u,d);}
   if(kind==12||kind==8){unsigned slot=RD8(c,0xff1080u);if(slot>=5||RD16(c,0xff1060u+4u*slot)!=kind)return -2;}
   BZTShot555 plan={0};
   if(kind==8){int rc=bzt_r555_shot_plan(c,next,&plan);if(rc)return rc;}
   WR16(c,0xff2a60u,0);WR16(c,0xff2a62u,0);if(sound(ctx,kind==0?0x2au:kind==8?0x1du:0x37u))return -1;
   WR16(c,0xff2a62u,kind==0?15u:20u);WR16(c,0xff1090u,1);
   if(kind==12||kind==8){
    unsigned slot=RD8(c,0xff1080u);
    if(infinite_ammo&&RD16(c,0xff1062u+4u*slot))WR32(c,0xff0e3au,RD32(c,0xff0e3au)+0x100u);
    else {int rc=bzt_r546_debit(c,bus);if(rc){*next=0x117e4u;return rc;}}
   }
   if(kind==8&&plan.allocate){uint32_t actor;int rc=bzt_r552_impact_record(c,(unsigned)plan.impact.x,(unsigned)plan.impact.y,&actor);if(rc!=1){*next=0x141ecu;return -2;}}
   phase=1;
  }
 }
 if(phase){if(kind==0)return RD16(c,0xff1092u)<2u?bzt_r547_side_punch(c,bus,next):bzt_r546_punch(c,next);if(kind==12)return bzt_r546_kind12(c,next);if(kind==8)return bzt_r547_kind8(c,next);return -2;}
 return bzt_r545_weapon(c,bus,next,immediate);
}
static inline int bzt_r546_weapon(ZTCpu*c,const ZTBus*bus,uint32_t*next,int*immediate,int(*sound)(void*,unsigned),void*ctx){return bzt_r557_weapon(c,bus,next,immediate,sound,ctx,0);}
#endif
