/* Mode changes must preserve remaining access order and already sampled data. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void regw(ZTNativeMenuVDP *v,unsigned r,unsigned x){zt_native_menu_vdp_control(v,(uint16_t)(0x8000|(r<<8)|x));}
static void cmd(ZTNativeMenuVDP *v,unsigned c,unsigned a){zt_native_menu_vdp_control(v,(uint16_t)(((c&3)<<14)|(a&0x3fff)));zt_native_menu_vdp_control(v,(uint16_t)(((c&0x3c)<<2)|((a>>14)&3)));}
static void setup(ZTNativeMenuVDP *v,unsigned display,unsigned h40){zt_native_menu_vdp_reset(v);regw(v,1,0x14|display);regw(v,12,h40);regw(v,15,1);zt_native_menu_vdp_fifo_enable(v);}
static void dma(ZTNativeMenuVDP *v,unsigned type,unsigned n,unsigned code,unsigned dst){regw(v,19,n&255);regw(v,20,n>>8);regw(v,21,0);regw(v,22,1);regw(v,23,type);cmd(v,code,dst);}
static void cpu(ZTNativeMenuVDP *v,unsigned addr,unsigned word,uint64_t now){cmd(v,1,addr);zt_native_menu_vdp_fifo_write(v,(uint16_t)word,now);}
static void drain_order(ZTNativeMenuVDP *v,unsigned addr,unsigned word){uint64_t end=v->fifo_ready[v->fifo_head];zt_native_menu_vdp_fifo_advance(v,end-1);assert(!v->dma_copy_active&&!v->dma_fill_active&&!v->dma_68k_active);assert(v->fifo_count==1);assert(!v->vram[addr]);zt_native_menu_vdp_fifo_advance(v,end);assert(!v->fifo_count);assert(v->vram[addr]==(word>>8)&&v->vram[addr+1]==(word&255));}
static uint16_t read_word(void *user,uint32_t address){unsigned *n=user;(void)address;return (uint16_t)(0x1200+(*n)++);}
int main(void){ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
/* Both directions, plus H32/H40 changes, with an active Copy. */
for(unsigned direction=0;direction<2;++direction){setup(v,direction?0x40:0,0);for(unsigned i=0;i<100;++i)v->vram[0x100+i]=(uint8_t)(i+1);dma(v,0xc0,100,0x30,0x2000);zt_native_menu_vdp_dma_copy_start(v,0);cpu(v,0x3000,0x1234,0);uint64_t old=v->fifo_ready[v->fifo_head];zt_native_menu_vdp_fifo_advance(v,100);unsigned done=v->dma_bytes_copy;regw(v,1,direction?0x14:0x54);uint64_t changed=v->fifo_ready[v->fifo_head];assert(direction?changed<old:changed>old);assert(v->dma_bytes_copy==done);zt_native_menu_vdp_fifo_advance(v,200);regw(v,12,1);drain_order(v,0x3000,0x1234);assert(v->dma_bytes_copy==100);for(unsigned i=0;i<100;++i)assert(v->vram[0x2000+i]==(uint8_t)(i+1));}
/* A queued Fill seed and its burst must remain behind earlier CPU words. */
setup(v,0,0);cpu(v,0x3000,0xabcd,0);dma(v,0x80,100,0x21,0x4000);zt_native_menu_vdp_fifo_write(v,0x5566,0);cpu(v,0x5000,0x1234,0);zt_native_menu_vdp_fifo_advance(v,10);regw(v,1,0x54);uint64_t first=v->fifo_ready[v->fifo_head];zt_native_menu_vdp_fifo_advance(v,first);assert(v->vram[0x3000]==0xab && !v->dma_fill_active);uint64_t seed=v->fifo_ready[v->fifo_head];zt_native_menu_vdp_fifo_advance(v,seed);assert(v->dma_fill_active);zt_native_menu_vdp_fifo_advance(v,v->dma_fill_ready);regw(v,12,1);drain_order(v,0x5000,0x1234);assert(v->dma_bytes_fill==100);
/* A partially serviced FIFO VRAM word needs only its remaining slot. */
setup(v,0,0);cpu(v,0x3000,0x1234,0);zt_native_menu_vdp_fifo_advance(v,25);regw(v,1,0x54);assert(v->fifo_ready[v->fifo_head]==230);zt_native_menu_vdp_fifo_advance(v,100);regw(v,1,0x14);assert(v->fifo_ready[v->fifo_head]>100 && v->fifo_ready[v->fifo_head]<141);drain_order(v,0x3000,0x1234);
/* Visible height changes reclassify line 230 between blank and active. */
setup(v,0x40,0);uint64_t line=230u*3420u;cpu(v,0x3000,0x1234,line);uint64_t old=v->fifo_ready[v->fifo_head];regw(v,1,0x5c);assert(v->fifo_ready[v->fifo_head]==line+510 && v->fifo_ready[v->fifo_head]>old);regw(v,1,0x54);assert(v->fifo_ready[v->fifo_head]==old);drain_order(v,0x3000,0x1234);
/* External DMA retimes its completion and preserves the in-flight read. */
setup(v,0,0);regw(v,15,2);unsigned reads=0;dma(v,0,4,0x21,0x2000);uint64_t end=zt_native_menu_vdp_dma_68k_start(v,read_word,&reads,0);zt_native_menu_vdp_fifo_advance(v,25);assert(reads==1&&v->dma_68k_phase==1);cpu(v,0x3000,0x1234,25);regw(v,1,0x54);assert(v->dma_68k_end>end);assert(v->dma_68k_ready==230);drain_order(v,0x3000,0x1234);assert(reads==4&&v->dma_words_68k==4&&v->vram[0x2000]==0x12);free(v);puts("PASS R202 display/width/height retiming: Copy, queued/active Fill, partial FIFO, external DMA ordering");return 0;}
