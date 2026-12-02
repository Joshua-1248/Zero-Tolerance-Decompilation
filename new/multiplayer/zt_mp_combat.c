#include "zt_mp_weapon.h"
#include "zt_mp_gameplay.h"
#include "../../src/native_game_r158.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
extern void zt_mp_weapon_cheat_scope(unsigned) __attribute__((weak));
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
static uint16_t word(const uint8_t *r,unsigned a){return (uint16_t)((unsigned)r[a]*256u+r[a+1]);}
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
/* Integer address comparisons avoid undefined relational comparisons of
 * unrelated objects. Reject any aliased RAM/bank buffers before copying. */
static int overlaps(const void *a,size_t n,const void *b,size_t m){uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;return x<=y?y-x<n:x-y<m;}
typedef struct {
    uint64_t members; unsigned level,index; ZtMpCombatMember member[ZT_MP_ACTORS];
    struct zt_native_bank banks[ZT_MP_ACTORS];
    ZtMpActorPeer peers[ZT_MP_ACTORS]; ZtMpActorAttackPeer profiles[ZT_MP_ACTORS];
    ZtMpActorPeerVelocity velocity[ZT_MP_ACTORS];
    uint64_t no_knockback; unsigned cheats[ZT_MP_ACTORS]; const uint8_t *rom; size_t len; ZtMpNativeHit hit; void *user; ZtMpCombatResult result;
} Transaction;
/* The native five-slot receipt and expanded projection use the same recovered
 * $11084 entry. Hardware effects are discarded; the HUD reads committed RAM. */
extern void zt_r305_test_pickup(ZTCpu *);
static uint32_t receipt_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void receipt_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static int receipt(void *u,uint8_t *r,const uint8_t *rom,size_t len,unsigned kind){
    (void)u;ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=receipt_read;c.io_write=receipt_write;c.d[0]=kind;
    zt_r305_test_pickup(&c);if(c.fault||c.a[7]!=0xfff004)return -1;return (uint16_t)c.d[7]==0;
}
static void putword(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
/* Native tile-contact dispatcher $E3F8/$E3C4 -> $11AB4.
 * Use the committed player cell and retry flag; original receipt is $11084.
 * Link packet 3 ($1C9A0) is replaced by the single shared tile write. */
static unsigned readlong(const uint8_t*r,unsigned a){return (uint32_t)word(r,a)*65536u+word(r,a+2);}
static void putlong(uint8_t*r,unsigned a,unsigned v){putword(r,a,v>>16);putword(r,a+2,v);}
/* $B900/$B906: recount, then serialize the completed objective and
 * advance. Run the same recovered routines against the shared actor/map
 * state and each living member's private inventory, health and radio queue.
 * The encoder uses $28FC as temporary output; never publish that byte over
 * the host's level identity. Only the nine-byte checkpoint is retained.
 * A final-floor transition needs the separate campaign consumer; do not
 * advance the shared index beyond the sixteen mapped floors. */
int zt_mp_floor_objective_scratch(uint8_t *world,uint64_t members,ZtMpCombatMember roster[ZT_MP_ACTORS],const uint8_t *rom,size_t len){
    if(!world||!roster||!members||members>>ZT_MP_ACTORS||!rom||len!=2097152||!module_dispatch||word(world,0x272a)>15)return 0;
    unsigned index=word(world,0x272a),record=0x273c+9*index;
    uint8_t queue[ZT_MP_ACTORS][66],checkpoint[ZT_MP_ACTORS][9],objective[8];
    unsigned seen=0,advanced=0;
    uint8_t *s=malloc(65536);if(!s)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
        ZtMpCombatMember *m=&roster[i];
        if(!m->ram||m->ram==world||m->alive>1||m->ram[0x28fc]!=world[0x28fc]){free(s);return 0;}
        if(!m->alive)continue;
        if(word(m->ram,0x90e)>16){free(s);return 0;}
        memcpy(s,world,65536);
        memcpy(s+0x8ce,m->ram+0x8ce,66);
        memcpy(s+0xde4,m->ram+0xde4,2);
        memcpy(s+0x1036,m->ram+0x1036,20);
        memcpy(s+0x28ec,m->ram+0x28ec,5);
        putword(s,2,0); /* private, non-busy VDP */
        ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=100000;c.io_read=receipt_read;c.io_write=receipt_write;
        module_dispatch(&c,0x57e0cu,0);
        if(c.fault||c.a[7]!=0xffef04u){free(s);return 0;}
        if(index<15){c.a[7]=0xffef00;module_dispatch(&c,0x57ec4u,0);}
        unsigned after=word(s,0x272a);
        if(c.fault||c.a[7]!=0xffef04u||after<index||after>index+1||after>15||word(s,0x90e)>16){free(s);return 0;}
        if(!seen){memcpy(objective,s+0x272a,8);advanced=after!=index;seen=1;}
        else if(memcmp(objective,s+0x272a,8)){free(s);return 0;}
        memcpy(queue[i],s+0x8ce,66);memcpy(checkpoint[i],s+record,9);
    }
    free(s);if(!seen)return 0;
    memcpy(world+0x272a,objective,8);
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if((members&bit(i))&&roster[i].alive){
        memcpy(roster[i].ram+0x8ce,queue[i],66);
        if(advanced)memcpy(roster[i].ram+record,checkpoint[i],9);
    }
    return 1;
}
/* Original pickup dispatcher: one shared cell; private inventory/radio.
 * Disable serial link; discard VDP/device writes and route sound at commit. */
static int native_ground(uint8_t *world,ZtMpCombatMember *m,unsigned cell,unsigned prop,const uint8_t *rom,size_t len,unsigned *address,unsigned *sound){
    uint8_t *r=m->ram,*scratch=malloc(65536);if(!scratch)return -1;
    memcpy(scratch,r,65536);scratch[cell]=world[cell];scratch[0x7bc6+world[cell]]=(uint8_t)prop;
    putword(scratch,0x2912,0);
    ZTCpu c={0};c.ram=scratch;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000u+cell;c.d[3]=prop;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=receipt_read;c.io_write=receipt_write;
    module_dispatch(&c,0x11ab4u,0);
    int rc=-1;
    if(!c.fault&&c.a[7]==0xfff004u&&word(scratch,0x90e)<=16){
        if(scratch[cell]==world[cell])rc=0;
        else if(!scratch[cell]){
            ZtMpInventoryActor v;
            if(prop==0x25||zt_mp_inventory_capture(scratch,&v)){
                static const unsigned spans[][2]={{0x1034,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0xeaa,0xeb6},{0x1096,0x109a},{0x8ce,0x910},{0xde4,0xde6}};
                if(prop==0x25){memcpy(r+0xde4,scratch+0xde4,2);memcpy(r+0x8ce,scratch+0x8ce,0x910-0x8ce);}
                else for(unsigned i=0;i<sizeof spans/sizeof *spans;i++)memcpy(r+spans[i][0],scratch+spans[i][0],spans[i][1]-spans[i][0]);
                world[cell]=0;*address=0xff0000u+cell;*sound=prop==0x25?106:105;rc=1;
            }
        }
    }
    if(rc<0&&getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"native pickup defer prop=%u pc=%x fault=%x info=%x\n",prop,c.last_pc,c.fault_pc,c.fault_info);
    free(scratch);return rc;
}
/* E420[24] -> E662 -> D7DC: immediate contact fire injury, not
 * the continuous High-Rise effect (properties 39/40). Execute the original
 * dispatcher on private RAM, including native suit consumption. */
static _Thread_local unsigned fire_contact_sound;
static void fire_contact_hook(ZTCpu *c){
    if(c->last_pc==0xd760u)fire_contact_sound=c->d[0]&65535u;
}
static int ground_fire(uint8_t *world,ZtMpCombatMember *m,unsigned cell,const uint8_t *rom,size_t len,unsigned flags,unsigned *address,unsigned *sound){
    if(flags&ZT_MP_CHEAT_INVINCIBLE)return 0;
    uint8_t *r=m->ram,*s=malloc(65536);if(!s)return -1;
    memcpy(s,r,65536);s[cell]=world[cell];s[0x7bc6+world[cell]]=24;
    putword(s,0x2912,0);struct zt_native_bank bank;struct zt_native_tx tx={0};
    int ok=1;
    if(m->bank){bank=*m->bank;ok=!zt_native_sync(&bank,s,65536);
        if(ok&&!(word(s,0x1066)&0x8000u))ok=zt_native_begin(&bank,&tx,s,65536,5,0)==0;
    }
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000u+cell;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=receipt_read;c.io_write=receipt_write;c.raster_hook=fire_contact_hook;
    fire_contact_sound=0;
    if(ok){module_dispatch(&c,0xe3f8u,0);ok=!c.fault&&c.a[7]==0xfff004u;}
    if(ok&&m->bank){if(tx.open)ok=!zt_native_finish(&bank,&tx,s,65536,rom,len,1);if(ok)ok=!zt_native_sync(&bank,s,65536);}
    if(ok){ZtMpInventoryActor v;ok=zt_mp_inventory_capture(s,&v)&&s[cell]==world[cell]&&word(s,0x90e)<=16;}
    if(ok){
        if(flags&ZT_MP_CHEAT_HEALTH)putword(s,0xde4,word(r,0xde4));
        if(flags&ZT_MP_CMD_NO_KNOCKBACK)memset(s+0xdf0,0,4);
        static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0x1072,0x1074},{0x2728,0x272a},{0x8ce,0x910}};
        for(unsigned i=0;i<sizeof spans/sizeof *spans;i++)memcpy(r+spans[i][0],s+spans[i][0],spans[i][1]-spans[i][0]);
        if(m->bank)*m->bank=bank;
        if(fire_contact_sound){*address=0xff0000u+cell;*sound=fire_contact_sound;}
    }
    free(s);return ok?0:-1;
}
/* One event from $E3C4 (retry) or $E3F8 (changed cell). */
static int ground_event(uint8_t *world,ZtMpCombatMember*m,unsigned participant,const uint8_t*rom,size_t len,unsigned cell,int changed,unsigned flags,unsigned *address,unsigned *sound){
    uint8_t *r=m->ram;unsigned bus=0xff0000u+cell;
    if(!m->alive||word(r,0xde2)||word(r,2))return 0;
    unsigned prop=world[0x7bc6+world[cell]],k=0,hp=word(r,0xde4),msg=0;
    if(changed&&module_dispatch&&prop==24)return ground_fire(world,m,cell,rom,len,flags,address,sound);
    /* Original changed-cell event table $E420[39/40] -> $2682.
     * The effect and its art belong to the local player; RNG is shared.
     * Never trigger it on the pickup-only retry path ($E3C4). */
    if(changed&&module_dispatch&&(prop==39||prop==40)){
        uint8_t *effect=malloc(65536);if(!effect)return -1;
        memcpy(effect,r,65536);memcpy(effect+6,world+6,4);
        effect[cell]=world[cell];effect[0x7bc6+world[cell]]=(uint8_t)prop;
        putword(effect,0x2912,0);
        ZTCpu c={0};c.ram=effect;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=bus;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=receipt_read;c.io_write=receipt_write;
        module_dispatch(&c,0xe3f8u,0);
        int ok=!c.fault&&c.a[7]==0xfff004u;
        if(ok){memcpy(r+0x1074,effect+0x1074,14);memcpy(world+6,effect+6,4);}
        free(effect);return ok?0:-1;
    }
    if(prop>=0x19&&prop<=0x24)k=prop-0x18;else if(prop==0x82)k=13;else if(prop==0x36)k=14;else if(prop!=0x25)return 0;
    unsigned n=word(r,0x90e);if(n>16)return -1;
    if(module_dispatch&&(!m->bank||prop==0x25))return native_ground(world,m,cell,prop,rom,len,address,sound);
    if(prop==0x25){if(hp==100)return 0;unsigned next=hp+(word(r,0x1030)==2?40u:20u);putword(r,0xde4,next>100?100:next);msg=0x1e5c2;*sound=106;}
    else{
        int rc;
        if(m->bank){ZtMpPickupWorld ledger={.level=r[0x28fc]};if(!zt_mp_pick_publish(&ledger,0,1,k,0))return -1;rc=zt_mp_expanded_collect(&ledger,m->bank,r,participant,0,1,rom,len,receipt,NULL);if(rc<0||rc==ZT_MP_PICK_BUSY)return -1;}
        else{uint8_t*s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);rc=receipt(NULL,s,rom,len,k);if(rc==1){ZtMpInventoryActor v;if(!zt_mp_inventory_capture(s,&v))rc=-1;else{static const unsigned spans[][2]={{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0xeaa,0xeb6},{0x1096,0x109a}};for(unsigned j=0;j<sizeof spans/sizeof *spans;j++)memcpy(r+spans[j][0],s+spans[j][0],spans[j][1]-spans[j][0]);}}free(s);if(rc<0)return -1;}
        if(!rc)return 0;
        msg=readlong(rom,0x1ef14+4*k);*sound=105;
    }
    if(n<16){putword(r,0x90e,n+1);putlong(r,0x8ce +4*n,msg);}
    world[cell]=0;*address=bus;return 1;
}
/* $E816..$E85E keeps the fractional byte of the clamped map center.
 * Contact uses the actual, unclamped cell. The sign of $FF1062 selects
 * different original retry ordering: $E88A..$E8B4 versus $EA64..$EA84.
 * Device/SAT updates remain owned by the private renderer. */
static unsigned map_center(unsigned v){
    unsigned cell=v>>8;
    return ((cell<5u?5u:cell>27u?27u:cell)<<8)|(v&255u);
}
static int ground_contact_flags(uint8_t *world,ZtMpCombatMember*m,unsigned participant,const uint8_t*rom,size_t len,unsigned flags,unsigned *address,unsigned *sound){
    if(!world||!m||!m->ram||!rom||len!=2097152||participant>=36||!address||!sound)return -1;
    *address=*sound=0;uint8_t*r=m->ram;unsigned floor=r[0x1029],x=word(r,0xdec),y=word(r,0xdee);
    if(floor>=16||x>=8192||y>=8192||r[0x28fc]!=world[0x28fc])return -1;
    unsigned cell=0x7cd6+1024*floor+32*(y>>8)+(x>>8),bus=0xff0000u+cell;
    unsigned changed=readlong(r,0xe16)!=bus,retry=word(r,0x2728);
    putword(r,0xde8,map_center(x));putword(r,0xdea,map_center(y));
    putlong(r,0xe12,bus);
    int received=0;
    /* Negative map mode dispatches a changed cell INSTEAD of the retry;
     * positive/zero mode services retry first, then the changed cell. */
    if(retry&&(!(r[0x1062]&128u)||!changed)){
        putword(r,0x2728,0);
        received=ground_event(world,m,participant,rom,len,cell,0,flags,address,sound);
        if(received<0)return received;
    }
    if(changed){
        putlong(r,0xe16,bus);
        int rc=ground_event(world,m,participant,rom,len,cell,1,flags,address,sound);
        if(rc<0)return rc;
        if(rc)return rc;
    }
    return received;
}
int zt_mp_ground_contact(uint8_t *world,ZtMpCombatMember*m,unsigned participant,const uint8_t*rom,size_t len,unsigned *address,unsigned *sound){
    return ground_contact_flags(world,m,participant,rom,len,0,address,sound);
}
int zt_mp_cheat_grant(ZtMpCombatMember*m,unsigned participant,unsigned k,const uint8_t*rom,size_t len){
    if(!m||!m->alive||!m->ram||participant>=36||!rom||len!=2097152||k<1||k>14||word(m->ram,2)||word(m->ram,0xde2))return 0;
    uint8_t*r=m->ram;unsigned cap=word(rom,0x11240+2*k);
    if(m->bank){ZtMpPickupWorld ledger={.level=r[0x28fc]};if(!zt_mp_pick_publish(&ledger,0,1,k,cap))return 0;return zt_mp_expanded_collect(&ledger,m->bank,r,participant,0,1,rom,len,receipt,NULL)==ZT_MP_PICK_COLLECTED;}
    uint8_t*s=malloc(65536);if(!s)return 0;memcpy(s,r,65536);putword(s,0x1034,cap);ZtMpInventoryActor v;
    int ok=receipt(NULL,s,rom,len,k)==1&&zt_mp_inventory_capture(s,&v);
    if(ok){static const unsigned spans[][2]={{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0xeaa,0xeb6},{0x1096,0x109a}};for(unsigned j=0;j<sizeof spans/sizeof *spans;j++)memcpy(r+spans[j][0],s+spans[j][0],spans[j][1]-spans[j][0]);}
    free(s);return ok;
}
static int corpse_receipt(Transaction *t,const ZtMpActorAttackEvent *e){
    unsigned p=e->peer,k=e->target_slot?e->target_slot:10;
    if(p>=ZT_MP_ACTORS||!(t->members&bit(p))||t->peers[p].floor!=e->floor||!e->generation||
       ((k==8||k==10)?(e->magnitude!=512&&e->magnitude!=768):k==7?(e->magnitude!=256&&e->magnitude!=512):1))return 0;
    if(!t->member[p].alive)return 1;
    ZtMpCombatMember *m=&t->member[p];uint8_t *r=m->ram;
    if(word(r,0x90e)>16)return 0;
    if(word(r,0x0002)||word(r,0xde2))return 1;
    int rc;
    if(m->bank){ZtMpPickupWorld ledger={.level=t->level};if(!zt_mp_pick_publish(&ledger,e->slot,e->generation,k,e->magnitude))return 0;rc=zt_mp_expanded_collect(&ledger,m->bank,r,p,e->slot,e->generation,t->rom,t->len,receipt,NULL);if(rc<0)return 0;if(rc==ZT_MP_PICK_BUSY)return 1;}
    else{
        uint8_t *scratch=malloc(65536);if(!scratch)return 0;memcpy(scratch,r,65536);putword(scratch,0x1034,e->magnitude);
        ZtMpInventoryActor v;rc=receipt(NULL,scratch,t->rom,t->len,k);if(rc==1&&!zt_mp_inventory_capture(scratch,&v))rc=-1;
        if(rc==1){static const unsigned spans[][2]={{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068}};for(unsigned j=0;j<sizeof spans/sizeof *spans;j++)memcpy(r+spans[j][0],scratch+spans[j][0],spans[j][1]-spans[j][0]);}free(scratch);if(rc<0)return 0;
    }
    if(!rc){putword(r,0x1034,0);return 1;}
    /* Original $1E0C2 queues the receipt message locally, not in world RAM. */
    unsigned n=word(r,0x90e);if(n<16){putword(r,0x90e,n+1);putlong(r,0x8ce +4*n,readlong(t->rom,0x1ef14+4*k));}
    putword(r,0x1034,0);return 2;
}
static int cheat_hit(Transaction *t,unsigned p,unsigned fire,uint16_t mag,uint16_t dx,uint16_t dy){
    ZtMpCombatMember *m=&t->member[p];unsigned old=word(m->ram,0xde4);
    if(t->cheats[p]&ZT_MP_CHEAT_INVINCIBLE)return 1;
    if(zt_mp_native_hit(m->ram,m->bank,t->level,fire,mag,dx,dy,t->rom,t->len,t->hit,t->user)!=1)return 0;
    if(t->cheats[p]&ZT_MP_CHEAT_HEALTH)putword(m->ram,0xde4,old);
    return 1;
}
static int route(void *u,const ZtMpActorAttackEvent *e){
    Transaction *t=u;unsigned i=t->index++;
    if(i>=ZT_MP_NATIVE_SLOTS||e->floor>15)return 0;
    /* $28B4 is an environment-wide local effect call in the retail
     * scheduler: it has no player-position or floor test. Apply it to each
     * live context in this world using its own existing effect state. Do not
     * copy the proxy's bytes, which would overwrite independent countdowns.
     * All writes are private transaction scratch and roll back on failure. */
    if(e->kind==ZT_MP_ATTACK_NATIVE_EFFECT){
        if(!module_dispatch||t->len!=2097152)return 0;
        uint8_t *r=malloc(65536);if(!r)return 0;
        for(unsigned p=0;p<ZT_MP_ACTORS;p++)if((t->members&bit(p))&&t->member[p].alive){
            memcpy(r,t->member[p].ram,65536);
            ZTCpu c={0};c.ram=r;c.rom=t->rom;c.rom_len=(uint32_t)t->len;c.a[6]=0xff8000;c.a[7]=0xfff000;
            c.d[0]=e->magnitude;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=receipt_read;c.io_write=receipt_write;
            module_dispatch(&c,0x28b4u,0);
            if(c.fault||c.a[7]!=0xfff004u){free(r);return 0;}
            memcpy(t->member[p].ram+0x1074,r+0x1074,14);
        }
        free(r);return 1;
    }
    if(e->kind==ZT_MP_ATTACK_PICKUP){int rc=corpse_receipt(t,e);if(rc==2)t->result.listeners[i]=bit(e->peer);return rc;}
    if(e->sound||e->target_sound)for(unsigned p=0;p<ZT_MP_ACTORS;p++)if((t->members&bit(p))&&t->peers[p].floor==e->floor)t->result.listeners[i]|=bit(p);
    if(!e->hit||e->target_generation)return 1;
    unsigned p=e->peer;
    if(p>=ZT_MP_ACTORS||!(t->members&bit(p))||!t->member[p].alive||t->peers[p].floor!=e->floor)return 0;
    ZtMpCombatMember *m=&t->member[p];uint16_t old=word(m->ram,0xde4);
    if(!cheat_hit(t,p,e->kind==ZT_MP_ATTACK_NATIVE_FIRE,e->magnitude,e->dx,e->dy))return 0;
    if(t->no_knockback&bit(p))memset(m->ram+0xdf0,0,4);
    uint16_t health=word(m->ram,0xde4);
    if(old!=health)t->result.injured|=bit(p);
    /* Retail raw signed health: negative or zero means no longer targetable
     * in this host policy. Native succession/respawn is not simulated here. */
    if(!health||(health&0x8000u)){m->alive=0;t->peers[p].alive=0;t->result.defeated|=bit(p);}
    t->profiles[p].modifier=word(m->ram,0xe1a);t->profiles[p].status=word(m->ram,0xeb2);
    return 1;
}
static int transaction_tick(uint8_t *world,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,uint64_t members,ZtMpCombatMember actors[ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user,ZtMpCombatResult *out,const ZtMpCommand *commands,ZtMpWeaponStep weapon,unsigned dm,ZtMpSpawnStage discovery){
    if(!world||!life||!clock||!actors||!rom||!hit||!out||!members||members>>ZT_MP_ACTORS||world[0x28fc]>=ZT_MP_LEVELS)return -1;
    unsigned level=world[0x28fc],n=0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
        const ZtMpCombatMember *m=&actors[i];
        if(commands&&((commands[i].pad&~(weapon?0xffu:0xcfu))||(!(commands[i].pad&0x80)&&(commands[i].forward||commands[i].lateral||commands[i].turn))))return -1;
        if(!m->ram||m->alive>1||m->ram[0x28fc]!=level||m->ram[0x1029]>15||word(m->ram,0xdec)>=8192||word(m->ram,0xdee)>=8192||overlaps(m->ram,65536,world,65536))return -1;
        if(m->bank&&(overlaps(m->bank,sizeof *m->bank,world,65536)||overlaps(m->bank,sizeof *m->bank,m->ram,65536)))return -1;
        for(unsigned j=0;j<i;j++)if(members&bit(j)){
            const ZtMpCombatMember *b=&actors[j];
            if(overlaps(m->ram,65536,b->ram,65536)||(b->bank&&overlaps(m->ram,65536,b->bank,sizeof *b->bank))||(m->bank&&overlaps(m->bank,sizeof *m->bank,b->ram,65536))||(m->bank&&b->bank&&overlaps(m->bank,sizeof *m->bank,b->bank,sizeof *b->bank)))return -1;
        }
        n++;
    }
    Transaction *t=calloc(1,sizeof *t);uint8_t *scratch=malloc((n+1u)*65536u);
    if(!t||!scratch){free(t);free(scratch);return -1;}
    t->members=members;t->level=level;t->rom=rom;t->len=len;t->hit=hit;t->user=user;
    memcpy(scratch,world,65536);n=1;uint8_t prev[ZT_MP_ACTORS]={0};uint64_t ground_contacts=0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
        ZtMpCombatMember *m=&t->member[i];*m=actors[i];m->ram=scratch+n++*65536u;memcpy(m->ram,actors[i].ram,65536);
        if(m->bank){t->banks[i]=*m->bank;m->bank=&t->banks[i];}
        if(commands)t->cheats[i]=commands[i].flags&ZT_MP_CHEAT_MASK;
        if(commands&&(commands[i].flags&ZT_MP_CMD_NO_KNOCKBACK))t->no_knockback|=bit(i);
        prev[i]=m->ram[0x32];
        if(commands&&m->alive){
            /* The shared world owns the original $23C2 animation phase. */
            if(weapon)putword(m->ram,0xeb6,word(scratch,0xeb6));
            ZtMpTileResult tile;uint16_t x=word(m->ram,0xdec),y=word(m->ram,0xdee);
            if(!zt_mp_gameplay_command(scratch,m->ram,rom,len,i,&commands[i],&tile)){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"movement defer participant=%u tick=%llu\n",i,(unsigned long long)tick);free(scratch);free(t);return 0;}
            if(x!=word(m->ram,0xdec)||y!=word(m->ram,0xdee))t->result.moved|=bit(i);
            if(tile.changed){t->result.tile_changed|=bit(i);t->result.tile_address[i]=tile.address;t->result.tile_sound[i]=tile.sound;}
            unsigned previous_floor=m->ram[0x1029],floor_sound=0;
            if(!(weapon&&!dm&&module_dispatch?zt_mp_floor_travel_rom:zt_mp_floor_step_rom)(scratch,m->ram,rom,len,&floor_sound)){free(scratch);free(t);return 0;}
            if(previous_floor!=m->ram[0x1029])t->result.floor_changed|=bit(i);
            t->result.floor_sound[i]=floor_sound;t->result.floor_x[i]=word(m->ram,0xdec);t->result.floor_y[i]=word(m->ram,0xdee);
            unsigned address=0,sound=0;int contact=0;
            /* $16D4 -> $E816: changed-cell and retry dispatch occur after
             * the scheduler and geometry, before the sprite/weapon stage.
             * Keep the unarmed diagnostic path's existing contract. */
            if(weapon)ground_contacts|=bit(i);
            else {
                unsigned hp=word(m->ram,0xde4);
                contact=ground_contact_flags(scratch,m,i,rom,len,commands[i].flags,&address,&sound);
                unsigned after=word(m->ram,0xde4);
                if(after<hp||after&0x8000u)t->result.injured|=bit(i);
                if(!after||(after&0x8000u)){m->alive=0;t->result.defeated|=bit(i);}
                if(!contact&&sound){t->result.pickup_address[i]=address;t->result.pickup_sound[i]=sound;}
            }
            if(contact<0){free(scratch);free(t);return 0;}
            if(contact){
                t->result.tile_changed|=bit(i);
                if(tile.changed){t->result.pickup_address[i]=address;t->result.pickup_sound[i]=sound;}
                else{t->result.tile_address[i]=address;t->result.tile_sound[i]=sound;t->result.tile_listeners[i]=bit(i);}
            }
        }
        t->peers[i]=(ZtMpActorPeer){1,m->alive,level,m->ram[0x1029],word(m->ram,0xdec),word(m->ram,0xdee)};
        t->profiles[i]=(ZtMpActorAttackPeer){word(m->ram,0xe1a),commands&&zt_mp_native_effects_available()?scratch[0x7cc6+m->ram[0x1029]]:word(m->ram,0xeb2)};
        /* Native proxy velocity is explicitly the caller's captured player
         * displacement words, not the camera state. */
        t->velocity[i]=(ZtMpActorPeerVelocity){word(m->ram,0xe00),word(m->ram,0xe02)};
    }
    /* One shared objective transition per co-op world tick, after native
     * floor travel and before the actor scheduler. No campaign progression
     * for the host-only deathmatch or diagnostic unarmed paths. */
    if(weapon&&!dm&&module_dispatch&&t->result.floor_changed&&
       !zt_mp_floor_objective_scratch(scratch,members,t->member,rom,len)){free(scratch);free(t);return 0;}
    /* $B906 precedes destination entry. All changed-floor members use the
     * newly committed shared objective state within this transaction. */
    if(weapon&&!dm&&module_dispatch)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(t->result.floor_changed&bit(i)){
        if(!zt_mp_floor_entry_rom(scratch,t->member[i].ram,rom,len,&t->result.floor_sound[i])){free(scratch);free(t);return 0;}
    }
    t->result.objective_before_actor=word(scratch,0x272c);
    if(commands)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(t->result.tile_sound[i]&&!t->result.tile_listeners[i]){
        unsigned event_floor=(t->result.tile_address[i]-0xff7cd6u)/1024u;
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if((members&bit(j))&&t->peers[j].floor==event_floor)t->result.tile_listeners[i]|=bit(j);
    }
    if(commands)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(t->result.floor_sound[i])
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if((members&bit(j))&&t->peers[j].floor==t->peers[i].floor)t->result.floor_listeners[i]|=bit(j);
    ZtMpActorLife next=*life;ZtMpActorClock time=*clock;
    /* $16B0 -> $131E8 is the actor scheduler, not $13182.
     * The real frame then discovers actors at $16CE and closes doors at $16E6. */
    int rc=(weapon?zt_mp_actor_behavior_pass_live:zt_mp_actor_behavior_pass_combat)(scratch,&next,&time,tick,rom,len,t->peers,t->velocity,t->profiles,route,t,&t->result.behavior);
    if(rc!=1&&getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"actor stage defer code=%d tick=%llu\n",rc,(unsigned long long)tick);
    if(rc==1&&t->index!=t->result.behavior.attack_count)rc=-1;
    /* Original $16C2: keep native displaced orientation live until $16E0. */
    uint64_t displaced=0;
    if(rc==1&&weapon&&module_dispatch)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if((members&bit(i))&&t->member[i].alive){
        uint8_t *r=t->member[i].ram;
        if(!zt_mp_camera_begin(r,rom,len,&t->result.footstep_sound[i])){rc=0;break;}
        displaced|=bit(i);
        t->result.footstep_x[i]=word(r,0xdec);t->result.footstep_y[i]=word(r,0xdee);
    }
    if(rc==1&&discovery){
        ZtMpCombatWorld *stage=calloc(1,sizeof *stage);
        if(!stage){free(scratch);free(t);return 0;}
        stage->ram=scratch;stage->life=next;stage->clock=time;stage->result=t->result;
        int ok=discovery(stage,members,t->member,rom,len);
        if(ok){next=stage->life;t->result=stage->result;}
        free(stage);if(!ok)rc=0;
    }
    if(rc==1&&weapon)for(unsigned i=0;i<ZT_MP_ACTORS;i++)for(unsigned pass=0;pass<2;pass++)if((members&bit(i))&&t->member[i].alive){
        if(pass&&!(commands[i].flags&(ZT_MP_CMD_KICK|ZT_MP_CMD_KICK_CONTACT)))continue;
        ZtMpCombatMember *m=&t->member[i];ZtMpWeaponEvent *e=pass?&t->result.kicks[i]:&t->result.weapons[i];unsigned floor=m->ram[0x1029];
        if(!pass&&(ground_contacts&bit(i))){
            unsigned address=0,sound=0;
            unsigned hp=word(m->ram,0xde4);
            int contact=ground_contact_flags(scratch,m,i,rom,len,commands[i].flags,&address,&sound);
            if(contact<0){free(scratch);free(t);return 0;}
            if(contact)t->result.tile_changed|=bit(i);
            if(sound){t->result.pickup_address[i]=address;t->result.pickup_sound[i]=sound;}
            unsigned after=word(m->ram,0xde4);
            if(after<hp||after&0x8000u)t->result.injured|=bit(i);
            if(!after||(after&0x8000u)){m->alive=0;t->peers[i].alive=0;t->result.defeated|=bit(i);continue;}
        }
        /* Previous is an edge. Reuse native selection transaction, with a
         * host-only bit passed through the existing weapon callback. */
        uint8_t pad=commands[i].pad&0x7f;if(commands[i].flags&ZT_MP_CMD_PREVIOUS){pad|=0xa0;prev[i]&=(uint8_t)~32u;}
        if(zt_mp_weapon_cheat_scope)zt_mp_weapon_cheat_scope(t->cheats[i]|(commands[i].flags&ZT_MP_CMD_NO_KNOCKBACK));
        unsigned health_before=word(m->ram,0xde4);
        int weapon_ok=pass?zt_mp_quick_kick_step(scratch,&next,m,i,members,t->member,dm,(commands[i].flags&ZT_MP_CMD_KICK_CONTACT)?1:2,rom,len,e):weapon(scratch,&next,m,i,members,t->member,dm,pad,prev[i],rom,len,e);
        if(zt_mp_weapon_cheat_scope)zt_mp_weapon_cheat_scope(0);
        if(weapon_ok!=1||e->sound_count>8||e->hit>1){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"weapon defer participant=%u tick=%llu\n",i,(unsigned long long)tick);free(scratch);free(t);return 0;}
        t->result.weapon_x[i]=word(m->ram,0xdec);t->result.weapon_y[i]=word(m->ram,0xdee);
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if((members&bit(j))&&t->peers[j].floor==floor)t->result.weapon_listeners[i]|=bit(j);
        if(!pass){
            unsigned hp=word(m->ram,0xde4);
            if(hp!=health_before)t->result.injured|=bit(i);
            if(!hp||(hp&0x8000u)){m->alive=0;t->peers[i].alive=0;t->result.defeated|=bit(i);}
            t->profiles[i].modifier=word(m->ram,0xe1a);
        }
        if(!e->hit)continue;
        if(e->peer<ZT_MP_ACTORS){
            unsigned p=e->peer;if(!dm||p==i||!(members&bit(p))||!t->member[p].alive||t->peers[p].floor!=floor||e->generation){free(scratch);free(t);return 0;}
            ZtMpCombatMember *target=&t->member[p];uint16_t old=word(target->ram,0xde4);
            if(!cheat_hit(t,p,0,e->magnitude,e->dx,e->dy)){free(scratch);free(t);return 0;}
            if(t->no_knockback&bit(p))memset(target->ram+0xdf0,0,4);
            uint16_t health=word(target->ram,0xde4);if(old!=health)t->result.injured|=bit(p);
            if(!health||(health&0x8000u)){target->alive=0;t->peers[p].alive=0;t->result.defeated|=bit(p);t->result.pvp_defeated[i]|=bit(p);}
            t->profiles[p].modifier=word(target->ram,0xe1a);t->profiles[p].status=word(target->ram,0xeb2);
        }else{
            if(e->peer!=ZT_MP_ACTORS||e->slot>=ZT_MP_NATIVE_SLOTS||!zt_mp_life_matches(&next,level,e->slot,e->generation)){free(scratch);free(t);return 0;}
            const uint8_t *a=next.snapshot.record[e->slot];if(a[50]!=floor){free(scratch);free(t);return 0;}
            ZtMpHitPacket p={ZT_MP_HIT_ORDINARY,a[62],e->dx,e->dy,e->magnitude};ZtMpHitTarget target;
            if(zt_mp_hit_resolve(&next,level,&p,&target)!=1||target.slot!=e->slot||target.generation!=e->generation){free(scratch);free(t);return 0;}
            if(pass){t->result.kick_target_x[i]=word(a,32);t->result.kick_target_y[i]=word(a,34);}else{t->result.weapon_target_x[i]=word(a,32);t->result.weapon_target_y[i]=word(a,34);}
            unsigned saved=scratch[0x1029];scratch[0x1029]=(uint8_t)floor;ZtMpHitEffects effects={0};
            int rc=zt_mp_hit_npc_world_live(scratch,&next,&p,&target,&effects,t->peers,t->velocity);
            if(rc==0)rc=zt_mp_native_npc_hit(scratch,&next,&p,&target,rom,len,&effects);
            scratch[0x1029]=(uint8_t)saved;
            if(rc!=1){free(scratch);free(t);return 0;}if(pass)t->result.kick_target_sound[i]=effects.sound;else t->result.weapon_target_sound[i]=effects.sound;
        }
    }
    /* Restore all participants that entered the camera stage, even if
     * a subsequent participant's weapon killed them. */
    if(rc==1)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(displaced&bit(i))if(!zt_mp_camera_end(t->member[i].ram,rom,len)){rc=0;break;}
    if(rc==1&&weapon&&!zt_mp_world_doors_rom(scratch,&next,t->peers,&t->result,rom,len))rc=0;
    if(rc==1){
        memcpy(world,scratch,65536);*life=next;*clock=time;
        for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
            memcpy(actors[i].ram,t->member[i].ram,65536);if(actors[i].bank)*actors[i].bank=t->banks[i];actors[i].alive=t->member[i].alive;
        }
        *out=t->result;
    }
    free(scratch);free(t);return rc;
}


int zt_mp_combat_tick(uint8_t *world,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,uint64_t members,ZtMpCombatMember actors[ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user,ZtMpCombatResult *out){
    return transaction_tick(world,life,clock,tick,members,actors,rom,len,hit,user,out,NULL,NULL,0,NULL);
}
int zt_mp_gameplay_tick(uint8_t *world,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,uint64_t members,ZtMpCombatMember actors[ZT_MP_ACTORS],const ZtMpCommand commands[ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user,ZtMpCombatResult *out){
    if(!commands)return -1;
    return transaction_tick(world,life,clock,tick,members,actors,rom,len,hit,user,out,commands,NULL,0,NULL);
}

int zt_mp_gameplay_armed_tick(uint8_t *world,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,uint64_t members,ZtMpCombatMember actors[ZT_MP_ACTORS],const ZtMpCommand commands[ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user,ZtMpWeaponStep weapon,unsigned dm,ZtMpCombatResult *out){
    if(!commands||!weapon||dm>1)return -1;
    return transaction_tick(world,life,clock,tick,members,actors,rom,len,hit,user,out,commands,weapon,dm,NULL);
}

int zt_mp_gameplay_armed_tick_staged(uint8_t *world,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,uint64_t members,ZtMpCombatMember actors[ZT_MP_ACTORS],const ZtMpCommand commands[ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user,ZtMpWeaponStep weapon,unsigned dm,ZtMpCombatResult *out,ZtMpSpawnStage discovery){
    if(!commands||!weapon||dm>1)return -1;
    return transaction_tick(world,life,clock,tick,members,actors,rom,len,hit,user,out,commands,weapon,dm,discovery);
}

int zt_mp_combat_coordinator_tick(void *u,void *context,uint64_t members,void *const *actors,const ZtMpCommand *commands,uint64_t tick){
    ZtMpCombatDriver *d=u;ZtMpCombatWorld *w=context;ZtMpCombatMember m[ZT_MP_ACTORS]={0};
    if(!d||!w||!actors||!commands||!members||members>>ZT_MP_ACTORS)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
        if(!actors[i]||commands[i].pad||commands[i].forward||commands[i].lateral||commands[i].turn)return 0;
        m[i]=*(ZtMpCombatMember *)actors[i];
    }
    if(zt_mp_combat_tick(w->ram,&w->life,&w->clock,tick,members,m,d->rom,d->len,d->hit,d->user,&w->result)!=1)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i))((ZtMpCombatMember *)actors[i])->alive=m[i].alive;
    return 1;
}
int zt_mp_combat_audio_preferences(const ZtMpCombatWorld *w,unsigned subject,ZtMpCombatAudioCursor *cursor,ZtMpCombatSoundBatch sink,void *u,uint64_t mute_pain){
    if(!w||!cursor||!sink||subject>=ZT_MP_ACTORS||!w->clock.initialized||w->clock.level>=ZT_MP_LEVELS||!w->clock.last_tick||w->result.behavior.attack_count>ZT_MP_NATIVE_SLOTS||w->result.spawn_count>ZT_MP_NATIVE_SLOTS||w->result.door_close_count>16)return -1;
    if(cursor->initialized&&cursor->tick>=w->clock.last_tick)return 0;
    ZtMpCombatSound sounds[3*ZT_MP_NATIVE_SLOTS+22*ZT_MP_ACTORS+18];size_t n=0;
    /* Radio $1464 runs before motion, actors and weapons. Never play another
     * participant's private messages, including when using Spycam. */
    const ZtMpRadioVoice *voice=&w->radio_voice[subject];
    if(voice->count>2)return -1;
    if(voice->valid)for(unsigned i=0;i<voice->count;i++){
        if(!voice->sound[i]||voice->sound[i]>255)return -1;
        sounds[n++]=(ZtMpCombatSound){voice->sound[i],ZT_MP_NATIVE_SLOTS,0,0,0,0,0};
    }
    /* Movement/tile journal precedes the actor scheduler. A tile sound is
     * not an NPC slot: use the explicit sentinel and cell-center position. */
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(w->result.tile_sound[i]&&(w->result.tile_listeners[i]&bit(subject))){
        unsigned a=w->result.tile_address[i];
        if(a<0xff7cd6u||a>=0xffbcd6u)return -1;
        unsigned cell=(a-0xff7cd6u)%1024u;
        sounds[n++]=(ZtMpCombatSound){w->result.tile_sound[i],ZT_MP_NATIVE_SLOTS,0,(uint16_t)((cell%32u)*256u+128u),(uint16_t)((cell/32u)*256u+128u),0,0};
    }
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(w->result.floor_sound[i]&&(w->result.floor_listeners[i]&bit(subject)))
        sounds[n++]=(ZtMpCombatSound){w->result.floor_sound[i],ZT_MP_NATIVE_SLOTS,0,w->result.floor_x[i],w->result.floor_y[i],0,0};
    for(unsigned i=0;i<w->result.behavior.attack_count;i++)if(w->result.listeners[i]&bit(subject)){
        const ZtMpActorAttackEvent *e=&w->result.behavior.attack[i];
        if(e->target_sound)sounds[n++]=(ZtMpCombatSound){e->target_sound,e->target_slot,e->target_generation,e->target_x,e->target_y,0,0};
        if(e->sound&&!(e->player_pain&&e->peer<ZT_MP_ACTORS&&(mute_pain&bit(e->peer))))sounds[n++]=(ZtMpCombatSound){e->sound,e->slot,e->generation,e->x,e->y,e->sound_preempt,e->sound_hold};
    }
    if(w->result.footstep_sound[subject])sounds[n++]=(ZtMpCombatSound){w->result.footstep_sound[subject],ZT_MP_NATIVE_SLOTS,0,w->result.footstep_x[subject],w->result.footstep_y[subject],0,0};
    for(unsigned i=0;i<w->result.spawn_count;i++){const ZtMpSpawnEvent *e=&w->result.spawn[i];if(e->listeners&bit(subject))sounds[n++]=(ZtMpCombatSound){e->sound,e->slot,e->generation,e->x,e->y,0,0};}
    if(w->result.pickup_sound[subject]){
        unsigned a=w->result.pickup_address[subject];
        if(a<0xff7cd6u||a>=0xffbcd6u)return -1;
        unsigned cell=(a-0xff7cd6u)%1024u;
        sounds[n++]=(ZtMpCombatSound){w->result.pickup_sound[subject],ZT_MP_NATIVE_SLOTS,0,(uint16_t)((cell%32u)*256u+128u),(uint16_t)((cell/32u)*256u+128u),0,0};
    }
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(w->result.weapon_listeners[i]&bit(subject)){
        const ZtMpWeaponEvent *e=&w->result.weapons[i];if(e->sound_count>8)return -1;
        for(unsigned k=0;k<e->sound_count;k++)if(e->sounds[k])sounds[n++]=(ZtMpCombatSound){e->sounds[k],ZT_MP_NATIVE_SLOTS,0,w->result.weapon_x[i],w->result.weapon_y[i],e->sound_preempt[k],e->sound_hold[k]};
        if(w->result.weapon_target_sound[i])sounds[n++]=(ZtMpCombatSound){w->result.weapon_target_sound[i],e->slot,e->generation,w->result.weapon_target_x[i],w->result.weapon_target_y[i],0,0};
        e=&w->result.kicks[i];if(e->sound_count>8)return -1;for(unsigned k=0;k<e->sound_count;k++)if(e->sounds[k])sounds[n++]=(ZtMpCombatSound){e->sounds[k],ZT_MP_NATIVE_SLOTS,0,w->result.weapon_x[i],w->result.weapon_y[i],e->sound_preempt[k],e->sound_hold[k]};
        if(w->result.kick_target_sound[i])sounds[n++]=(ZtMpCombatSound){w->result.kick_target_sound[i],e->slot,e->generation,w->result.kick_target_x[i],w->result.kick_target_y[i],0,0};
    }
    for(unsigned i=0;i<w->result.door_close_count;i++)if(w->result.door_close_listeners[i]&bit(subject)){
        unsigned a=w->result.door_close_address[i];if(a<0xff7cd6u||a>=0xffbcd6u)return -1;
        unsigned cell=(a-0xff7cd6u)%1024u;
        sounds[n++]=(ZtMpCombatSound){103,ZT_MP_NATIVE_SLOTS,0,(uint16_t)((cell%32u)*256u+128u),(uint16_t)((cell/32u)*256u+128u),0,0};
    }
    if(n&&sink(u,sounds,n)!=1)return 0;
    *cursor=(ZtMpCombatAudioCursor){w->clock.level,1,w->clock.last_tick};return 1;
}

int zt_mp_combat_audio(const ZtMpCombatWorld *w,unsigned subject,ZtMpCombatAudioCursor *cursor,ZtMpCombatSoundBatch sink,void *u){return zt_mp_combat_audio_preferences(w,subject,cursor,sink,u,0);}
