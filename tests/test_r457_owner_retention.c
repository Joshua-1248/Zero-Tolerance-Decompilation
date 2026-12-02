/* Native $16096 owner retention across callbacks. Synthetic ROM, direct
 * original offline native callback with the retained participant projected. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;(void)e;return 1;}
static void reference(unsigned a,unsigned f,const ZtMpActorPeer*p){
    memcpy(ref,ram,sizeof ref);w(ref,2,0);w(ref,0x2912,0);w(ref,0x1028,f);l(ref,0x1024,0xff7cd6+1024*f);
    w(ref,0xdec,p->x);w(ref,0xdee,p->y);w(ref,0xe06,p->x>>8);w(ref,0xe08,p->y>>8);l(ref,0xe12,0xff7cd6+1024*f+(p->y>>8)*32+(p->x>>8));
    w(ref,0x119c+32,p->x);w(ref,0x119c+34,p->y);ref[0x119c+50]=f;l(ref,0x119c+10,0xd800);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
    module_dispatch(&c,0x182fc,0);assert(!c.fault&&c.a[7]==0xffef04);
}
int main(void){
    unsigned cases=0;
    for(unsigned f=0;f<16;f++)for(unsigned swap=0;swap<2;swap++)for(unsigned variant=0;variant<4;variant++){
        memset(ram,0,sizeof ram);ram[0x28fc]=16;
        ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        unsigned a=0x11e8+76*slot;w(ram,a+32,3200);w(ram,a+34,3200);w(ram,a+56,3456);w(ram,a+58,3200);w(ram,a+54,100);ram[a+50]=f;ram[a+53]=20;l(ram,a+18,0x182fc);l(ram,a+6,0xff119c);w(ram,0xeb6,(uint16_t)-ram[a+62]);
        ZtMpActorPeer p[ZT_MP_ACTORS]={0};ZtMpActorAttackPeer profile[ZT_MP_ACTORS]={0};p[swap]=(ZtMpActorPeer){1,1,16,f,3500,3200};p[1-swap]=(ZtMpActorPeer){1,1,16,f,4500,3200};
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};
        int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,profile,accept,NULL,&e);
        if(rc!=1||e.peer[slot]!=swap)fprintf(stderr,"initial f=%u swap=%u rc=%d peer=%u count=%u\n",f,swap,rc,e.peer[slot],life.snapshot.count);
        assert(rc==1&&e.peer[slot]==swap&&life.snapshot.count==1);
        /* On the next callback, change distance ordering. The original phase
         * gate should retain the previous owner unless it is actually due. */
        p[swap].x=4500;p[1-swap].x=3500;
        unsigned expected=swap;
        if(variant==1){w(ram,0xeb6,(uint16_t)-ram[a+62]);expected=1-swap;}
        else {w(ram,0xeb6,(uint16_t)(1-ram[a+62]));if(variant==2){p[swap].alive=0;expected=1-swap;}
            if(variant==3){assert(zt_mp_pool_refresh(ram,&life));assert(zt_mp_pool_remove(ram,&life,16,slot,gen)==1);assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);l(ram,a+18,0x182fc);l(ram,a+6,0xff119c);ram[a+50]=f;expected=1-swap;}}
        assert(zt_mp_pool_refresh(ram,&life));reference(a,f,&p[expected]);
        rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,2,rom,sizeof rom,p,NULL,profile,accept,NULL,&e);
        if(rc!=1||e.peer[slot]!=expected)fprintf(stderr,"second f=%u swap=%u variant=%u rc=%d peer=%u expected=%u phase=%u\n",f,swap,variant,rc,e.peer[slot],expected,word(ram,0xeb6));
        assert(rc==1&&e.peer[slot]==expected&&life.snapshot.count==1);
        /* Scheduler saves pre-callback position in record 38/40. */
        memcpy(ref+a+38,ram+a+38,4);assert(!memcmp(ref+a,ram+a,76));cases++;
    }
    printf("PASS %u two-tick native owner cases: retention, scheduled reselection, dead owner, recycled slot\n",cases);return 0;
}
