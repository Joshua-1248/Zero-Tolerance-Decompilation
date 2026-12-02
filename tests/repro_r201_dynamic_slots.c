#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void regw(ZTNativeMenuVDP*v,unsigned r,unsigned x){zt_native_menu_vdp_control(v,0x8000|(r<<8)|x);}
static void cmd(ZTNativeMenuVDP*v,unsigned c,unsigned a){zt_native_menu_vdp_control(v,((c&3)<<14)|(a&0x3fff));zt_native_menu_vdp_control(v,((c&0x3c)<<2)|((a>>14)&3));}
int main(void){ZTNativeMenuVDP*v=calloc(1,sizeof *v);zt_native_menu_vdp_reset(v);zt_native_menu_vdp_fifo_enable(v);regw(v,1,0x14);regw(v,15,1);regw(v,19,100);regw(v,20,0);regw(v,23,0xc0);cmd(v,0x30,0x2000);zt_native_menu_vdp_dma_copy_start(v,0);cmd(v,1,0x3000);zt_native_menu_vdp_fifo_write(v,0x1234,0);unsigned long long deadline=v->fifo_ready[v->fifo_head];zt_native_menu_vdp_fifo_advance(v,100);regw(v,1,0x54);zt_native_menu_vdp_fifo_advance(v,deadline);printf("queued write deadline=%llu FIFO count=%u copy remaining=%u written=%02x%02x\n",deadline,v->fifo_count,v->dma_copy_remaining,v->vram[0x3000],v->vram[0x3001]);free(v);return 0;}
