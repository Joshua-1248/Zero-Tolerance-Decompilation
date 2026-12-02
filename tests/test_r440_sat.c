/* Compare original frame tail, excluding mode transition at $1728. */
#include "../src/multiplayer/zt_mp_hud.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t r[65536],ref[65536],sat[640],rom[2097152];
static ZTNativeMenuVDP v;
static void put32(uint8_t *p,unsigned a,unsigned x){p[a]=x>>24;p[a+1]=x>>16;p[a+2]=x>>8;p[a+3]=x;}
static void stop(ZTCpu*c){if(c->last_pc==0x1728)FAULT(c,0x1728,0x440);}
int main(void){
 unsigned cases=0,words=0;
 for(unsigned count=0;count<=80;count++)for(unsigned pattern=0;pattern<8;pattern++){
    memset(r,0x69,sizeof r);unsigned q=0x544+14*pattern;put32(r,0x36,0xff0000+q);put32(r,0x3e,0xff0044+8*count);
    for(unsigned i=0;i<640;i++)sat[i]=(uint8_t)(i*37+count+17*pattern);
    for(unsigned i=0;i<count;i++)sat[8*i+3]=(uint8_t)(i+1);
    memcpy(r+0x44,sat,sizeof sat);memcpy(ref,r,sizeof r);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=1000;c.raster_hook=stop;
    module_dispatch(&c,0x16ee,0);assert(c.fault_info==0x440&&c.fault_pc==0x1728);
    assert(zt_mp_sat_finish(r,count));assert(!memcmp(r+0x36,ref+0x36,4));assert(!memcmp(r+0x44,ref+0x44,640));assert(!memcmp(r+0x544,ref+0x544,14*pattern+18));
    memset(&v,0,sizeof v);memset(v.vram,0xA5,sizeof v.vram);v.reg[5]=0x5c;v.reg[12]=1;v.reg[15]=2;v.reg[1]=0x64;
    assert(zt_mp_sat_transfer(&v,sat,count));unsigned n=count?count:1;
    assert(v.dma_words_68k==4*n&&v.reg[1]==0x64&&v.sat_cache_live&&!v.dma_68k_pending);
    assert(!memcmp(v.vram+0xb800,ref+0x44,8*n));
    for(unsigned i=0;i<8*n;i++)if(i%8<4)assert(v.sat_cache[i/8][i%8]==ref[0x44+i]);
    for(unsigned i=8*n;i<640;i++)assert(v.vram[0xb800+i]==0xa5);
    assert(v.vram[0xb7ff]==0xa5&&v.vram[0xba80]==0xa5);cases++;words+=4*n;
 }
 /* Actual weapon append on the native layout, followed by a short list.
  * Old records must survive in VRAM but be unreachable from link zero. */
 memset(&v,0,sizeof v);v.reg[5]=0x5c;v.reg[12]=1;v.reg[15]=2;v.reg[1]=0x64;
 memset(sat,0,sizeof sat);sat[3]=1;sat[11]=2;assert(zt_mp_sat_transfer(&v,sat,2));
 ZtMpWeaponEvent e={0};e.sprite_kind=1;e.sprite_count=1;e.tail_count=1;
 rom[0x11c1d]=1;put32(rom,0x11c9c,0x10000);memset(rom+0x10000,0x37,672);
 e.sprite_sat[0][4]=5;e.sprite_sat[0][5]=0;
 e.tail_sat[0][4]=5;e.tail_sat[0][5]=0x15;
 assert(zt_mp_hud_weapon_apply(&v,rom,sizeof rom,&e));
 assert(v.dma_words_68k==24&&v.vram[0xb803]==1&&v.vram[0xb80b]==2&&v.vram[0xb813]==3&&v.vram[0xb81b]==0);
 assert(!memcmp(v.vram+0xa000,rom+0x10000,672)&&!memcmp(v.vram+0xb810+4,e.sprite_sat[0]+4,4)&&!memcmp(v.vram+0xb818+4,e.tail_sat[0]+4,4));
 uint8_t old[24];memcpy(old,v.vram+0xb808,sizeof old);assert(zt_mp_sat_transfer(&v,sat,1));
 assert(v.sat_cache[0][3]==0&&!memcmp(v.vram+0xb808,old,sizeof old)&&v.dma_words_68k==28);
 v.dma_68k_active=1;assert(!zt_mp_sat_transfer(&v,sat,1));v.dma_68k_active=0;
 memset(r,0,sizeof r);assert(!zt_mp_sat_finish(r,1));assert(!zt_mp_sat_finish(r,81));
 put32(r,0x36,0xff0544);put32(r,0x3e,0xff0044);assert(!zt_mp_sat_finish(r,1));
 memset(&v,0,sizeof v);v.reg[5]=0x70;assert(zt_mp_sat_transfer(&v,sat,1)&&v.vram[0xe003]==0&&!v.dma_words_68k);
 assert(!zt_mp_sat_transfer(&v,sat,81));
 printf("PASS %u recovered $16F2..$1722 comparisons; %u DMA words; empty/full lists, queue sentinel, SAT cache, untouched VRAM, legacy diagnostic layout; native weapon append, shorter list and active DMA guard\n",cases,words);return 0;
}
