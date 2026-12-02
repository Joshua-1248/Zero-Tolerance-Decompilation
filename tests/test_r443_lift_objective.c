/* Synthetic table routes to the recovered original lift-start callbacks.
 * Compare production floor-step bridge with original E3F8 under shared
 * objective state, including stale private state and full radio queues. */
#include "../new/multiplayer/zt_mp_gameplay.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t world[65536], saved[65536], p[65536],ref[65536],rom[2097152];
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned sound;
static void hook(ZTCpu*c){if(c->last_pc==0xd760)sound=c->d[0]&65535u;}
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)n;if(a>=0xa00000&&a<0xa12000)return 0;FAULT(c,c->last_pc,a);return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)v;(void)n;if(a>=0xa00000&&a<0xa12000)return;FAULT(c,c->last_pc,a);}
int main(void){
    const unsigned targets[]={0xe69e,0xe6fe,0xe75e},timers[]={0,1,105,225,65535};
    unsigned cases=0,notices=0;
    for(unsigned k=0;k<3;k++)lng(rom,0xe420+4*(81+k),targets[k]);
    for(unsigned k=0;k<3;k++)for(unsigned f=0;f<16;f++)for(unsigned t=0;t<5;t++)for(unsigned equal=0;equal<2;equal++)for(unsigned stale=0;stale<2;stale++)for(unsigned n=0;n<=16;n++){
        unsigned grid=0x7cd6+1024*f,addr=0xff0000+grid+33,objective=equal?f:(f+1)%16;
        memset(world,0,sizeof world);memset(p,0,sizeof p);
        world[grid+33]=1;world[0x7bc7]=81+k;put(world,0x272a,objective);put(world,0x272c,timers[t]);
        put(p,0x1028,f);put(p,0xdec,384);put(p,0xdee,384);put(p,0x2708,136);
        put(p,0x272a,stale?objective:(objective+1)%16);put(p,0x272c,stale?0:225);
        memset(p+0x8ce,0xa5,64);put(p,0x90e,n);memcpy(saved,world,sizeof saved);memcpy(ref,p,sizeof ref);
        ref[grid+33]=1;ref[0x7bc7]=81+k;lng(ref,0x1024,0xff0000+grid);lng(ref,0xe12,addr);memcpy(ref+0x272a,world+0x272a,4);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=addr;c.irq_at=INT64_MAX;c.step_limit=50000;c.raster_hook=hook;c.io_read=io_read;c.io_write=io_write;
        sound=0;module_dispatch(&c,0xe3f8,0);assert(!c.fault&&c.a[7]==0xffef04);
        unsigned snd=999;assert(zt_mp_floor_step_rom(world,p,rom,sizeof rom,&snd));
        if(memcmp(p+0x8ce,ref+0x8ce,66)||snd!=sound||word(p,0x1170)!=word(ref,0x1170)){fprintf(stderr,"mismatch k=%u floor=%u timer=%u equal=%u stale=%u n=%u\n",k,f,timers[t],equal,stale,n);return 1;}
        assert(word(p,0x272a)==(stale?objective:(objective+1)%16)&&word(p,0x272c)==(stale?0:225));
        assert(!memcmp(world,saved,sizeof world));assert(word(p,0x1028)==f&&word(p,0x116e)==word(ref,0x116e));
        unsigned expected=!timers[t]&&equal&&n<16;assert(word(p,0x90e)==n+expected);if(expected){assert(word(p,0x8ce + 4*n)==1&&word(p,0x8d0+4*n)==0xe67a);notices++;}
        cases++;
    }
    printf("PASS %u native E3F8 bridge cases; %u incomplete-objective notices; private fields and world unchanged\n",cases,notices);return 0;
}
