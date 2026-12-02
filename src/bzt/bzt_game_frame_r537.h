#ifndef ZT_BZT_GAME_FRAME_R537_H
#define ZT_BZT_GAME_FRAME_R537_H
#include "native_shared_frame_r537.h"
#include "native_shared_video_transfer_r535.h"
#include "vdp_command_queue_r40.h"
/* Reuse original retail R40 queue consumer with the July bus handshake.
 * The populated queue is preflighted before the existing consumer runs.
 * Timed busy retry remains an explicit boundary. */
static inline int bzt_frame_dma_handshake(void*user,const ZTBus*bus,uint32_t pc){
 ZTCpu*c=user;(void)bus;
 if(pc==0xc5bb6u){
  WR16(c,0xa11100u,0x100u);if(RD8(c,0xa11100u)&1u)return -1;
  zt_video_dma_request_status(c,0x7a7b2u);return c->fault||(c->d[0]&255u)?-1:0;
 }
 if(pc!=0xc5bf4u)return -1;
 WR16(c,0xa11100u,0x100u);if(RD8(c,0xa11100u)&1u)return -1;
 WR8(c,0xa01b20u,0);WR16(c,0xa11100u,0);return c->fault?-1:0;
}
/* At $166C, the preceding VBlank leaves the VRAM write command $68200002.
 * Caller validates VDP latch and host pad state. Preserve balanced SR scope
 * without inventing original guest stack contents. */
static inline int bzt_july_frame_prefix(ZTCpu*c,const ZTBus*bus,uint32_t*next,int rotated){
 if(!c||!bus||!next||*next!=(rotated?0x1688u:0x166cu)||!c->ram)return -1;
 unsigned old=SR_GET(c);if(!rotated){SR_SET(c,0x2700u);
 zt_shared_frame_scroll(c,0x1672u,-28590,-28236);
 WR16(c,0xc00000u,c->d[2]);SR_SET(c,old);if(c->fault)return -1;}
 unsigned delay=RD16(c,0xff06d4u);
 if(delay){WR16(c,0xff06d4u,delay-1);if(delay==1)WR16(c,0xc00004u,0x8164u);}
 *next=0x169cu;
 uint32_t end=RD32(c,0xff0036u);
 if(end<0xff0544u||end>0xff06c0u-4u||(end-0xff0544u)%14u||RD32(c,end)!=0xffffffffu)return -2;
 unsigned entries=(end-0xff0544u)/14u;
 for(uint32_t q=0xff0544u;q<end;q+=14u){
  for(unsigned i=0;i<5;i++)if((RD16(c,q+2u*i)>>8)!=(0x93u+i))return -2;
  unsigned words=(RD16(c,q)&255u)|((RD16(c,q+2)&255u)<<8);
  uint32_t source=2u*((RD16(c,q+4)&255u)|((RD16(c,q+6)&255u)<<8)|((RD16(c,q+8)&127u)<<16));
  unsigned hi=RD16(c,q+10),lo=RD16(c,q+12),dest=(hi&0x3fffu)|((lo&3u)<<14);
  if(!words||(hi&0xc000u)!=0x4000u||(lo&0xfffcu)!=0x80u||2u*words>65536u-dest)return -2;
  if(source>=0xff0000u){if(2u*words>0x1000000u-source)return -2;}
  else if(source>c->rom_len||2u*words>c->rom_len-source)return -2;
 }
 uint32_t flushed=0;
 if(zt_vdp_command_flush_r40(bus,bzt_frame_dma_handshake,c,(uint16_t)old,64,entries?entries:1,&flushed)||flushed!=entries||c->fault)return -1;
 *next=0x16a0u;
 /* $D4C normal non-demo path calls the already injected host-pad boundary.
  * Original physical controller handshake is not reconstructed here. */
 if(RD16(c,0xff06dcu))return -2;
 zt_shared_frame_sprite_reset(c,0x16a4u);if(c->fault)return -1;
 zt_shared_frame_tick_prefix(c,0x22a6u,-28960,10748,3306);if(c->fault)return -1;
 if(c->d[3]&65535u){
  *next=0x22bcu;
  zt_shared_frame_anim_loop(c,0x22b6u,6,0);if(c->fault)return -1;
 }
 *next=0x15002u;
 return 0;
}
#endif
