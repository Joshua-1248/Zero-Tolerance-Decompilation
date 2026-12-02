/* Real recovered B4E4 travel, then B900/B906 progression and E3F8 entry.
 * Synthetic map, dispatch pointers and password tables; no retail ROM. */
#include "../new/multiplayer/zt_mp_gameplay.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t world[65536],p[65536],legacy[65536],ref[65536],rom[2097152];
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned sound;
static void hook(ZTCpu*c){if(c->last_pc==0xd760)sound=c->d[0]&65535u;}
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)n;if(a>=0xa00000&&a<0xa12000)return 0;FAULT(c,c->last_pc,a);return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)v;(void)n;if(a>=0xa00000&&a<0xa12000)return;FAULT(c,c->last_pc,a);}
int main(void){
    const unsigned targets[]={0xe69e,0xe6fe,0xe75e};
    for(unsigned i=0;i<56;i++)rom[0x5862a+i]=(uint8_t)i;
    for(unsigned i=0;i<32;i++)rom[0x585ea+i]=(uint8_t)('A'+i);
    for(unsigned i=1;i<=14;i++)put(rom,0x11240+2*i,8+i);
    for(unsigned k=0;k<3;k++)lng(rom,0xe420+4*(81+k),targets[k]);
    for(unsigned f=0;f<16;f++)lng(rom,0x1ee94+4*f,0x1e64c);
    unsigned cases=0,advanced=0,notices=0,differences=0;
    ZtMpCombatMember roster[ZT_MP_ACTORS]={0};roster[0].ram=p;roster[0].alive=1;
    for(unsigned f=0;f<15;f++)for(unsigned direction=0;direction<2;direction++)for(unsigned k=0;k<3;k++)for(unsigned next=0;next<2;next++)for(unsigned n=0;n<=16;n++){
        unsigned src=f+direction,dest=f+1-direction,oldgrid=0x7cd6+1024*src,grid=0x7cd6+1024*dest,addr=0xff0000+grid+33;
        memset(world,0,sizeof world);memset(p,0,sizeof p);world[0x7bc7]=80;world[0x7bc8]=81+k;world[0x7bc9]=41;
        world[oldgrid+33]=1;world[grid+33]=2;if(next)world[0x7cd6+1024*(f+1)+34]=3;
        put(world,0x272a,f);put(world,0x272c,104);put(p,0x1028,src);put(p,0xdec,384);put(p,0xdee,384);put(p,0x2708,136);put(p,0xde4,100);
        put(p,0x116e,direction?0xffc0:64);put(p,0x1170,direction?1:0xffff);put(p,0x90e,n);lng(p,0xe16,0xff0000+oldgrid+33);
        memcpy(legacy,p,sizeof p);unsigned snd=999,old_sound=999;
        assert(zt_mp_floor_step_rom(world,legacy,rom,sizeof rom,&old_sound));
        assert(zt_mp_floor_travel_rom(world,p,rom,sizeof rom,&snd));assert(snd==0&&word(p,0x1028)==dest);
        assert(zt_mp_floor_objective_scratch(world,1,roster,rom,sizeof rom));assert(word(world,0x272a)==f+1);advanced++;
        memcpy(ref,p,sizeof ref);memcpy(ref+0x272a,world+0x272a,4);ref[grid+33]=2;ref[0x7bc8]=81+k;
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=addr;c.irq_at=INT64_MAX;c.step_limit=50000;c.raster_hook=hook;c.io_read=io_read;c.io_write=io_write;
        unsigned before=word(ref,0x90e);sound=0;module_dispatch(&c,0xe3f8,0);assert(!c.fault&&c.a[7]==0xffef04);
        assert(zt_mp_floor_entry_rom(world,p,rom,sizeof rom,&snd));
        assert(!memcmp(p+0x8ce,ref+0x8ce,66)&&word(p,0x116e)==word(ref,0x116e)&&word(p,0x1170)==word(ref,0x1170)&&word(p,0x2708)==word(ref,0x2708)&&snd==sound);
        unsigned notice=word(ref,0x90e)-before;assert(notice==(!direction&&next&&before<16));notices+=notice;
        if(notice&&word(legacy,0x90e)<=before)differences++;
        assert(word(p,0x1028)==dest&&word(p,0xe12)==0xff&&word(p,0xe14)==(addr&65535));cases++;
    }
    assert(differences&&notices);printf("PASS %u split floor travel/progression/entry cases; %u advancements; %u destination notices omitted by pre-progression entry\n",cases,advanced,differences);return 0;
}
