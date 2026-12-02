/* Execute the actual recovered $E816 prefix up to the first map/SAT stage.
 * No retail ROM required: empty map fixture, no ROM-driven tile events.
 * This is native C reference parity, not a hardware or retail-ROM run. */
#include "../new/multiplayer/zt_mp_combat.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t rom[2097152],world[65536],actual[65536],reference[65536];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned retries,changes,stop;
static void observe(ZTCpu*c){
    if(c->last_pc==0xe3c4)retries++;
    if(c->last_pc==0xe3f8)changes++;
    if(c->last_pc==0xe8a2||c->last_pc==0xe8bc||c->last_pc==0xea8c){stop=c->last_pc;FAULT(c,stop,0x439);}
}
int main(void){
    unsigned cases=0;
    for(unsigned floor=0;floor<16;floor++)for(unsigned x=0;x<32;x++)for(unsigned mode=0;mode<2;mode++)for(unsigned changed=0;changed<2;changed++)for(unsigned retry=0;retry<2;retry++){
        unsigned y=31-x,px=x*256+((x*71+floor*11)&255),py=y*256+((y*31+floor*23)&255),base=0x7cd6+1024*floor,cell=base+32*y+x;
        memset(actual,0,sizeof actual);actual[0x28fc]=16;world[0x28fc]=16;actual[0x1029]=(uint8_t)floor;
        put(actual,0xdec,px);put(actual,0xdee,py);put(actual,0xde8,0xffff);put(actual,0xdea,0xffff);
        put(actual,0x1062,mode?0x8000:0);put(actual,0x2728,retry?0x1234:0);lng(actual,0x1024,0xff0000+base);
        lng(actual,0xe16,0xff0000+cell-(changed?1:0));memcpy(reference,actual,sizeof actual);
        retries=changes=stop=0;ZTCpu c={0};c.ram=reference;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.step_limit=1000;c.irq_at=INT64_MAX;c.raster_hook=observe;
        module_dispatch(&c,0xe816,0);
        assert(stop&&c.fault_info==0x439&&changes==changed&&retries==(retry&&(!mode||!changed)));
        ZtMpCombatMember m={actual,NULL,1};unsigned address=99,sound=99;
        assert(zt_mp_ground_contact(world,&m,35,rom,sizeof rom,&address,&sound)==0&&!address&&!sound);
        assert(!memcmp(actual+0xde8,reference+0xde8,4));
        assert(!memcmp(actual+0xe12,reference+0xe12,8));
        assert(!memcmp(actual+0x2728,reference+0x2728,2));
        assert(!memcmp(actual+0xdec,reference+0xdec,4));cases++;
    }
    printf("PASS %u recovered $E816 prefix comparisons: map-center fractional bytes, real cell, previous cell, retry flag; both mode branches and 16 floors (synthetic empty map)\n",cases);
    return 0;
}
