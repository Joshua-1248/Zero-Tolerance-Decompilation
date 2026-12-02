/* Compare two-participant target policy directly with original System Link
 * $1649C, using synthetic map collision tables, no retail ROM required. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned native(const ZtMpActorPeer *p,unsigned floor,unsigned x,unsigned y){
    memcpy(ref,ram,sizeof ref);put(ref,0x2912,1);put(ref,0x1028,p[0].floor);put(ref,0xdec,p[0].x);put(ref,0xdee,p[0].y);lng(ref,0x24ea,0xff11e8); /* linked peer at list head */
    put(ref,0x11e8+32,p[1].x);put(ref,0x11e8+34,p[1].y);ref[0x11e8+50]=p[1].floor;
    unsigned a=0x11e8+76;put(ref,a+32,x);put(ref,a+34,y);ref[a+50]=floor;
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
    module_dispatch(&c,0x1649c,0);assert(!c.fault&&c.a[7]==0xffef04);
    if(c.a[1]==0xff119c)return 0;
    if(c.a[1]==0xff11e8)return 1;
    assert(c.a[1]==0);return ZT_MP_ACTORS;
}
int main(void){
    unsigned cases=0,changed=0;rom[0xe23f]=1;ram[0x7bc7]=1;
    for(unsigned floor=0;floor<16;floor++)for(unsigned near=0;near<2;near++)for(unsigned walls=0;walls<4;walls++)for(unsigned local_floor=0;local_floor<2;local_floor++)for(unsigned remote_floor=0;remote_floor<2;remote_floor++){
        memset(ram+0x7cd6,0,16*1024);unsigned base=0x7cd6+floor*1024;
        if(walls&1)ram[base+12*32+11]=1;
        if(walls&2)ram[base+12*32+13]=1;
        unsigned x=12*256+128,y=x;
        ZtMpActorPeer p[ZT_MP_ACTORS]={0};p[0]=(ZtMpActorPeer){1,1,16,local_floor?(floor+1)%16:floor,(uint16_t)(x-(near?768:1024)),(uint16_t)y};p[1]=(ZtMpActorPeer){1,1,16,remote_floor?(floor+1)%16:floor,(uint16_t)(x+(near?1024:768)),(uint16_t)y};
        unsigned selected=ZT_MP_ACTORS,nearest=ZT_MP_ACTORS;int rc=zt_mp_actor_link_target(ram,rom,sizeof rom,p,16,floor,x,y,&selected);assert(rc>=0);assert(native(p,floor,x,y)==selected);
        zt_mp_actor_nearest(p,16,floor,x,y,&nearest);changed+=selected!=nearest;cases++;
    }
    /* Stable slot order, absent/dead/other-floor peers, and slot 35. */
    memset(ram+0x7cd6,0,16*1024);ZtMpActorPeer p[ZT_MP_ACTORS]={0};p[0]=(ZtMpActorPeer){1,0,16,0,3200,3200};p[1]=(ZtMpActorPeer){1,1,16,1,3200,3200};p[2]=(ZtMpActorPeer){1,1,16,0,3200,3200};p[35]=(ZtMpActorPeer){1,1,16,0,3200,3200};unsigned selected=99;
    assert(zt_mp_actor_link_target(ram,rom,sizeof rom,p,16,0,3200,3200,&selected)==1&&selected==2);p[2].alive=0;assert(zt_mp_actor_link_target(ram,rom,sizeof rom,p,16,0,3200,3200,&selected)==1&&selected==35);assert(changed>0);
    printf("PASS %u native System Link target comparisons, %u visibility-driven changes, slot 35 and eligibility\n",cases,changed);return 0;
}
