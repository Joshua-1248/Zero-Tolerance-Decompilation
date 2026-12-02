/* Native selector policy and live callback boundary (synthetic ROM). */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned hits,recipient;static int accept(void *u,const ZtMpActorAttackEvent *e){(void)u;if(e->hit){hits++;recipient=e->peer;}return 1;}
static unsigned native_nearest(const ZtMpActorPeer *p,unsigned f,unsigned x,unsigned y){
    memcpy(ref,ram,sizeof ref);put(ref,0x2912,1);put(ref,0x1028,p[0].floor);put(ref,0xdec,p[0].x);put(ref,0xdee,p[0].y);lng(ref,0x24ea,0xff11e8);
    put(ref,0x11e8+32,p[1].x);put(ref,0x11e8+34,p[1].y);ref[0x11e8+50]=p[1].floor;
    unsigned a=0x11e8+76;put(ref,a+32,x);put(ref,a+34,y);ref[a+50]=f;
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
    module_dispatch(&c,0x1642c,0);assert(!c.fault&&c.a[7]==0xffef04);
    return c.a[1]==0xff119c?0:c.a[1]==0xff11e8?1:ZT_MP_ACTORS;
}
int main(void){
    unsigned count=0;rom[0xe23f]=1;
    for(unsigned f=0;f<16;f++)for(unsigned swap=0;swap<2;swap++)for(unsigned mode=0;mode<2;mode++){
        memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x7bc7]=1;
        unsigned grid=0x7cd6+f*1024,x=3200,y=3200;
        ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        unsigned a=0x11e8+76*slot;put(ram,a+32,x);put(ram,a+34,y);ram[a+50]=f;ram[a+52]=2;
        ZtMpActorPeer peers[ZT_MP_ACTORS]={0};ZtMpActorAttackPeer profiles[ZT_MP_ACTORS]={0};
        if(!mode){ram[grid+12*32+11]=1;peers[swap]=(ZtMpActorPeer){1,1,16,f,2688,y};peers[1-swap]=(ZtMpActorPeer){1,1,16,f,6500,y};lng(ram,a+18,0x15b1e);}
        else {ram[grid+12*32+13]=1;peers[swap]=(ZtMpActorPeer){1,1,16,f,3712,y};peers[1-swap]=(ZtMpActorPeer){1,1,16,f,2400,y};lng(ram,a+18,0x15f6e);put(ram,a+42,512);}
        assert(zt_mp_pool_refresh(ram,&life));unsigned selected=99;assert(zt_mp_actor_link_target(ram,rom,sizeof rom,peers,16,f,x,y,&selected)==1&&selected==1-swap);
        assert(native_nearest(peers,f,mode?3712:x,y)==swap);
        ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};hits=0;recipient=99;
        int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,accept,NULL,&e);
        if(rc!=1||e.peer[slot]!=swap||(mode&&(hits!=1||recipient!=swap))||(!mode&&life.snapshot.count!=1))fprintf(stderr,"f=%u swap=%u mode=%u rc=%d peer=%u count=%u hits=%u recipient=%u\n",f,swap,mode,rc,e.peer[slot],life.snapshot.count,hits,recipient);
        assert(rc==1&&e.peer[slot]==swap);
        if(mode)assert(hits==1&&recipient==swap&&life.snapshot.count==0);else assert(hits==0&&life.snapshot.count==1);
        count++;
    }
    printf("PASS %u live native selector cases (32 retention, 32 projectile injury/removal), direct System Link $1642C reference\n",count);return 0;
}
