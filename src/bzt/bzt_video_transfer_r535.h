#ifndef ZT_BZT_VIDEO_TRANSFER_R535_H
#define ZT_BZT_VIDEO_TRANSFER_R535_H
#include "native_shared_video_transfer_r535.h"
/* July cold-init adapter. No guest stack or complete IRQ context is
 * synthesized. The host supplies actual frame events. */
static inline int bzt_video_begin_cold(ZTCpu*c,uint32_t*next){
 if(!c||!next||*next!=0x13a0u||!c->ram||!c->rom||c->rom_len<0x1a84u||RD16(c,0xff0002u))return -1;
 zt_video_clear_request(c,0x13a0u);if(c->fault)return -1;
 unsigned old=SR_GET(c);SR_SET(c,0x2700u);zt_video_clear_scroll(c,0x1a56u);SR_SET(c,old);
 if(c->fault)return -1;
 *next=0x13c4u;return 0;
}
/* $B32..$B88: the first raster half also advances damage flash and
 * publishes the original CRAM word at index 63. The second half does
 * not touch it. A zero timer skips the palette write entirely. */
static inline int bzt_r568_flash_step(ZTCpu*c){
 unsigned timer=RD16(c,0xff10a8u);if(!timer)return 0;
 if(RD16(c,0xff0df0u)){if(timer>15u)timer=(timer-0x110u)&65535u;else timer--;}
 else{timer=(timer-3u)&65535u;}
 /* The >15 special-state branch does not test the result's sign. */
 if(!(RD16(c,0xff0df0u)&&RD16(c,0xff10a8u)>15u)&&(timer&0x8000u))timer=0;
 WR16(c,0xff10a8u,timer);WR32(c,0xc00004u,0xc07e0000u);WR16(c,0xc00000u,timer);
 return c->fault?-1:0;
}
/* The same original IRQ half-transfer is used by initialization and the
 * first gameplay-loop VBlank. Its incomplete busy/effect paths still stop. */
static inline int bzt_video_dma_half(ZTCpu*c,unsigned half){
 if(!c||!c->ram||!c->io_write||!c->io_read||half>1)return -1;
 if(RD16(c,0xff0002u)!=(2u-half))return -2;
 /* Unsupported Z80 busy-wait is an explicit boundary, never a fake ACK. */
 WR16(c,0xc00004u,0x8174u);WR16(c,0xff0002u,1u-half);
 WR16(c,0xa11100u,0x100u);if(RD8(c,0xa11100u)&1u)return -2;
 zt_video_dma_request_status(c,0x7a7b2u);if(c->fault||(c->d[0]&255u))return -2;
 c->a[0]=0xc00004u;
 zt_video_raster_dma_commands(c,half?0xb94u:0xb0eu,0xff624au+half*5120u,half,0,7);
 if(c->fault)return -1;
 WR16(c,0xa11100u,0x100u);if(RD8(c,0xa11100u)&1u)return -2;
 WR8(c,0xa01b20u,0);WR16(c,0xa11100u,0);
 if(!half&&bzt_r568_flash_step(c))return -1;
 WR16(c,0xc00004u,0x8164u);WR32(c,0xc00004u,0x68200002u);
 if(c->fault)return -1;
 return 0;
}
static inline int bzt_video_transfer_cold(ZTCpu*c,uint32_t*next){
 if(!next||(*next!=0x13c4u&&*next!=0x13c8u))return -1;
 unsigned half=*next==0x13c8u;int rc=bzt_video_dma_half(c,half);if(rc)return rc;
 if(!half){*next=0x13c8u;return 0;}
 WR16(c,0xff06d4u,0);WR16(c,0xc00004u,0x8164u);
 if(c->fault)return -1;
 *next=0x13d8u;return 1;
}
/* Original $1C42 palette initialization and one $1C74 wait iteration.
 * The palette pointer, component and completion counters are game RAM. */
static inline int bzt_video_fade_begin(ZTCpu*c,uint32_t*next){
 if(!c||!next||*next!=0x13d8u||!c->ram||!c->rom)return -1;
 uint32_t pal=RD32(c,RD16(c,0xff1094u)==65535u?0xff3d14u:0xff3d18u);
 if((pal&1u)||pal>c->rom_len||c->rom_len-pal<128)return -2;
 for(unsigned i=0;i<32;i++)WR32(c,0xff06f8u+4*i,0);
 WR32(c,0xff07fau,pal);WR8(c,0xff07feu,0);WR16(c,0xff07f8u,0);
 if(c->fault)return -1;
 *next=0x1c74u;return 0;
}
static inline int bzt_video_fade_frame(ZTCpu*c,uint32_t*next){
 if(!c||!next||*next!=0x1c74u||!c->ram||!c->rom)return -1;
 if(RD16(c,0xff07f8u)==0){c->a[4]=0xc00000u;zt_video_palette_upload(c,0x1c80u,-30984);if(c->fault)return -1;}
 c->d[7]=63;zt_video_palette_step(c,0x22628u,2);if(c->fault)return -1;
 if(RD16(c,0xff07f8u)!=2)return 0;
 /* Return from fade; $13DC clears the original frame counter. */
 WR16(c,0xff2c60u,0);if(c->fault)return -1;
 *next=0x13e0u;return 1;
}
#endif
