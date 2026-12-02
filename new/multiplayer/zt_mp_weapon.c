#include "zt_mp_weapon.h"
#include "../../src/native_items_r367.h"
#include "../../src/native_m68k_rt_r158.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdio.h>
extern void module_dispatch(ZTCpu *,uint32_t) __attribute__((weak));
#define SAT_BASE (BUS+0xe000u)
#define BASE 0x11e8u
#define BUS 0xff0000u
#define REC 76u
#define MAX ZT_MP_NATIVE_SLOTS
/* Read-only host aperture, outside ROM, RAM and native device addresses. */
#define PEER_BUS 0x300000u
#define PEER_MAX (ZT_MP_ACTORS-1u)
static unsigned w(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,uint32_t v){put(r,a,v>>16);put(r,a+2,v);}
static int sw(unsigned v){return v&32768u?(int)v-65536:(int)v;}
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
static int special(unsigned k){return k==2||k==4||k==7||k==11||k==13;}
int zt_mp_weapon_supported(unsigned k){return k==8||k==10||k==12||k==14||(zt_mp_native_effects_available()&&special(k));}
static unsigned kind(const uint8_t*r){return r[0x104a]<5?w(r,0x1036+4*r[0x104a]):0;}
static unsigned cell(unsigned x,unsigned y){return (y>>8)*32+(x>>8);}
static int valid(const uint8_t*r,unsigned level){return r&&r[0x28fc]==level&&r[0x1029]<16&&w(r,0xdec)<8192&&w(r,0xdee)<8192&&w(r,0xe04)<512;}
typedef struct {unsigned peer,slot;uint64_t gen;} Target;
typedef struct {Target t[MAX];unsigned count,miss,native;ZtMpWeaponEvent e;
    const uint8_t *world; uint64_t real_targets; unsigned real_pool;
    unsigned peer_count, tail, linked;
    unsigned sprite_stage, sprite_start, weapon_end, injury;
    unsigned priority_pc,priority_index;
    unsigned amounts[5], kinds[5];
    struct zt_native_bank *bank;
    struct zt_native_tx vest;
    uint8_t saved_count_head[6],saved_tail[4];
    uint8_t peers[PEER_MAX * REC];
    Target peer_target[PEER_MAX];
} Trace;
/* The synthetic records are linked only for native target selection.
 * The original actor allocator never sees them. */
static int link_peers(Trace *t,uint8_t *s){
    if(!t->peer_count||t->linked)return 1;
    /* Some weapons allocate native effects before selecting a target.
     * Preserve the list as it exists at this exact instruction boundary. */
    ZtMpActorSnapshot snapshot;
    if(!zt_mp_actor_snapshot(s,&snapshot))return 0;
    t->tail=snapshot.count?snapshot.order[snapshot.count-1]:MAX;
    memcpy(t->saved_count_head,s+0x24e8,6);
    if(t->tail<MAX){
        memcpy(t->saved_tail,s+BASE+REC*t->tail,4);
        lng(s,BASE+REC*t->tail,PEER_BUS);
    }else lng(s,0x24ea,PEER_BUS);
    put(s,0x24e8,snapshot.count+t->peer_count);t->linked=1;
    return 1;
}
static void restore_pool(Trace *t,uint8_t *s){
    if(t->linked){
        if(t->tail<MAX)memcpy(s+BASE+REC*t->tail,t->saved_tail,4);
        memcpy(s+0x24e8,t->saved_count_head,6);t->linked=0;
    }
}
static _Thread_local Trace *current;
static _Thread_local unsigned cheat_flags;
void zt_mp_weapon_cheat_scope(unsigned flags){cheat_flags=flags&(ZT_MP_CHEAT_MASK|ZT_MP_CMD_NO_KNOCKBACK);}
static int protected_kind(unsigned k){return ((cheat_flags&ZT_MP_CHEAT_AMMO)&&zt_r367_weapon(k))||((cheat_flags&ZT_MP_CHEAT_ITEMS)&&zt_r367_consumable(k));}
static void observe(ZTCpu*c){
    Trace *t=current;
    if(t->priority_pc&&c->last_pc==t->priority_pc){
        t->e.sound_hold[t->priority_index]=w(c->ram,0x2718);t->priority_pc=0;
    }
    switch(c->last_pc){
    /* ECE2 owns register continuity, inventory timing and four native
     * boundary sprites, weapon and active native $2404 effect tail. */
    case 0xecea:
        if(t->sprite_stage!=1)break;
        if(c->a[2]<SAT_BASE||c->a[2]>SAT_BASE+40||(c->a[2]-SAT_BASE)%8){FAULT(c,c->last_pc,0x43101);break;}
        t->e.inventory_valid=1;t->e.inventory_count=(c->a[2]-SAT_BASE)/8;
        memcpy(t->e.inventory_sat,c->ram+0xe000,8*t->e.inventory_count);
        t->sprite_stage=2;break;
    case 0xed36:
        if(t->sprite_stage!=2)break;
        t->sprite_start=RD32(c,BUS+0x3e);
        if(t->sprite_start!=SAT_BASE+8*(t->e.inventory_count+4)||c->a[2]!=t->sprite_start){FAULT(c,c->last_pc,0x43102);break;}
        t->e.boundary_valid=1;memcpy(t->e.boundary_sat,c->ram+0xe000+8*t->e.inventory_count,32);
        t->sprite_stage=3;break;
    case 0xed3a:
        if(t->sprite_stage==3){
            t->sprite_stage=4;t->weapon_end=RD32(c,BUS+0x3e);
            /* Release temporary infinite-ammo projection before the
             * original effect stage can debit the vest. */
            for(unsigned i=0;i<5;i++)if(t->amounts[i]&&w(c->ram,0x1036+4*i)==t->kinds[i])put(c->ram,0x1038+4*i,t->amounts[i]);
            if(t->bank&&zt_native_sync(t->bank,c->ram,65536))FAULT(c,c->last_pc,0x43301);
        }
        break;
    case 0x167b0: if(!link_peers(t,c->ram))FAULT(c,c->last_pc,0x42901);break;
    case 0x16860:case 0x1688c:case 0x168a8: restore_pool(t,c->ram);break;
    case 0xd740: if(!t->native&&!t->world)break; /* fall through */
    case 0xd760: {
        if(t->e.sound_count>=8){FAULT(c,c->last_pc,0x38901);return;}
        unsigned i=t->e.sound_count++;t->e.sounds[i]=(uint16_t)c->d[0];
        /* Original weapon and wall-hit calls clear $2716/$2718 before
         * $D760; their return address is the native hold assignment.
         * Record the actual value after that instruction has executed. */
        if(c->last_pc==0xd760){
            unsigned caller=RD32(c,c->a[7]);
            switch(caller){
            case 0xa78e:case 0x12158:case 0x12192:case 0x123b0:case 0x124d6:
            case 0x128aa:case 0x12bca:case 0x12e9a:case 0x12ec6:case 0x12f7c:
            case 0x13012:case 0x13056:case 0x130f8:
                if(t->priority_pc){FAULT(c,c->last_pc,0x43701);return;}
                t->e.sound_preempt[i]=1;t->priority_pc=caller+6;t->priority_index=i;break;
            default:break;
            }
        }
        break;
    }
    case 0xd800:
        if(t->sprite_stage==4){
            t->injury=1;
            if(!(cheat_flags&ZT_MP_CHEAT_INVINCIBLE)&&t->bank&&!(w(c->ram,0x1064)&0x8000u)){
                if(zt_native_begin(t->bank,&t->vest,c->ram,65536,3,0)<0)FAULT(c,c->last_pc,0x43302);
            }
        }else if(t->native)FAULT(c,c->last_pc,0x39903);
        break;
    case 0xd804:if(t->injury&&(cheat_flags&ZT_MP_CHEAT_INVINCIBLE))c->z=0;break;
    case 0xd868:if(t->injury&&(cheat_flags&ZT_MP_CHEAT_HEALTH))put(c->ram,0xde4,w(c->ram,0xde6));break;
    case 0xd8d2:if(t->injury&&(cheat_flags&ZT_MP_CMD_NO_KNOCKBACK))memset(c->ram+0xdf0,0,4);break;
    case 0x240e:
        if(t->vest.open&&zt_native_finish(t->bank,&t->vest,c->ram,65536,c->rom,c->rom_len,1))FAULT(c,c->last_pc,0x43303);
        break;
    case 0xd7dc:if(t->native)FAULT(c,c->last_pc,0x39903);break;
    case 0x12138:case 0x12f4a:case 0x12fdc:case 0x130c6:case 0x1316a:{
        if(t->native)break;
        unsigned a=c->a[0],slot=(a-BUS-BASE)/REC;Target v;
        if(t->e.hit){FAULT(c,c->last_pc,0x38902);return;}
        if(a>=PEER_BUS&&a<PEER_BUS+t->peer_count*REC&&(a-PEER_BUS)%REC==0){
            v=t->peer_target[(a-PEER_BUS)/REC];
        }else if(a>=BUS+BASE&&(a-BUS-BASE)%REC==0&&slot<MAX&&
           (t->real_pool?(t->real_targets&bit(slot)):slot<t->count)){
            v=t->t[slot];
        }else{FAULT(c,c->last_pc,0x38902);return;}
        restore_pool(t,c->ram);
        t->e.hit=1;t->e.peer=v.peer;t->e.slot=v.slot;t->e.generation=v.gen;t->e.dx=(uint16_t)c->d[3];t->e.dy=(uint16_t)c->d[4];t->e.magnitude=(uint16_t)c->d[0];c->a[1]=0x13298;break;}
    case 0xa8b6: t->miss=1;restore_pool(t,c->ram);break;
    case 0x13466: restore_pool(t,c->ram);break;
    default:break;
    }
}
static uint32_t rd(ZTCpu*c,uint32_t a,unsigned n){
    Trace *t=current;
    if(a>=PEER_BUS&&a<PEER_BUS+PEER_MAX*REC){
        unsigned o=a-PEER_BUS;uint32_t v=0;
        if(!t||o+n>t->peer_count*REC){FAULT(c,c->last_pc,a);return 0;}
        for(unsigned i=0;i<n;i++)v=(v<<8)|t->peers[o+i];
        return v;
    }
    return 0;
}
static void wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)v;(void)n;if(a>=PEER_BUS&&a<PEER_BUS+PEER_MAX*REC)FAULT(c,c->last_pc,a);}
static void add(uint8_t*s,Trace*t,const uint8_t*record,unsigned x,unsigned y,unsigned floor,unsigned flags,Target target){
    unsigned a=BASE+REC*t->count;
    if(record)memcpy(s+a,record,REC);else memset(s+a,0,REC);
    lng(s,a,0);put(s,a+4,flags);lng(s,a+10,0x13298);put(s,a+32,x);put(s,a+34,y);s[a+50]=(uint8_t)floor;
    if(t->count)lng(s,a-REC,BUS+a);
    t->t[t->count++]=target;
}
int zt_mp_weapon_step(uint8_t*world,ZtMpActorLife*life,ZtMpCombatMember*m,unsigned shooter,uint64_t members,const ZtMpCombatMember roster[ZT_MP_ACTORS],unsigned dm,uint8_t pad,uint8_t prev,const uint8_t*rom,size_t len,ZtMpWeaponEvent*out){
    if(!world||!life||!m||!roster||!rom||len!=2097152||!out||shooter>=36||!(members&bit(shooter))||members>>36||dm>1||!life->initialized||life->snapshot.count>64||world[0x28fc]>=48||life->snapshot.level!=world[0x28fc]||!valid(m->ram,world[0x28fc]))return -1;
    int previous=!!(pad&0x80);pad&=0x7f;
    uint8_t*r=m->ram;unsigned k=kind(r);ZtMpWeaponEvent empty={.peer=36,.slot=64};
    if(!m->alive){*out=empty;return 1;}
    /* Native attribute zero means fists (also selected passive items).
     * Other native weapons can be selected/rendered, but unsupported fire
     * is explicitly masked, not executed against disposable actor RAM. */
    /* Native campaign entry $109E6 marks the active weapon unloaded.
     * $11C50-$11C92 loads the pending selection before sprite dispatch. */
    int unloaded=r[0x1050]==255&&r[0x1051]!=255&&w(r,0x1058)==32&&!w(r,0x105a);
    if(k>14||(!unloaded&&(r[0x1050]>14||rom[0x11c1c+r[0x1050]]!=r[0x1050]))||(r[0x1051]==255?r[0x1050]!=rom[0x11c1c+k]:r[0x1051]!=rom[0x11c1c+k])||w(r,0x1058)>32||w(r,0x105a)>(r[0x1050]==0||r[0x1050]==7?5u:zt_mp_weapon_supported(r[0x1050])?4u:0u))return 0;
    uint8_t*s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);
    struct zt_native_bank bank; if(m->bank){bank=*m->bank;if(zt_native_sync(&bank,s,65536))goto invalid;}
    /* Original $D992 and $128C2 wait on A6-32766 = FF0002,
     * not FF8002 (a map byte pair). No DMA reads the private scratch. */
    put(s,0x0002,0);put(s,0xeb6,w(world,0xeb6));
    memcpy(s+0x7bc6,world+0x7bc6,0x110+16*1024);unsigned floor=r[0x1029],x=w(r,0xdec),y=w(r,0xdee),grid=0x7cd6+1024*floor;
    lng(s,0x1024,BUS+grid);lng(s,0xe12,BUS+grid+cell(x,y));put(s,0x1028,floor);
    /* $167C4 consumes the original B9A6 center depth; $1266E also
     * uses its neighboring words. Preserve participant geometry scratch. */
    /* Presentation and link writes are isolated, never sent to live devices. */
    lng(s,0x3e,BUS+0xe000);put(s,0x42,0);put(s,0x2912,0);s[0x2e]=pad;s[0x32]=prev;
    Trace t={0};t.e=empty;t.e.kind=k;t.world=world;
    t.bank=m->bank?&bank:NULL;
    /* Expanded mode uses the centered 15-position carousel.
     * Legacy mode rotates the original five-slot inventory. */
    if((pad&32)&&!(prev&32)&&!w(s,0x105a)&&s[0x1051]==255){
        if(m->bank){
            if(zt_native_cycle(&bank,previous?-1:1,s,65536,rom,len))goto invalid;
            k=kind(s);t.e.kind=k;t.e.sounds[t.e.sound_count++]=0x6b;
        }else{
            /* Original $1125E rotates all five selection bytes, including
             * passive equipment and empty/fist slots. Previous is the host
             * enhancement, the inverse of the native forward rotation. */
            ZTItemInventoryR24 inv={0};unsigned mask=0;
            for(unsigned i=0;i<5;i++){unsigned q=s[0x104a+i];if(q>=5||(mask&(1u<<q)))goto invalid;mask|=1u<<q;inv.selected_slots[i]=(uint8_t)q;inv.slots[i].kind=(uint16_t)w(s,0x1036+4*i);if(inv.slots[i].kind>14)goto invalid;}
            for(unsigned i=0;i<(previous?4u:1u);i++)if(zt_item_cycle_r24(&inv,rom,len,NULL)!=ZT_ITEM_R24_CHANGED)goto invalid;
            memcpy(s+0x104a,inv.selected_slots,5);k=inv.slots[inv.selected_slots[0]].kind;s[0x1051]=inv.active_attribute;t.e.kind=k;t.e.sounds[t.e.sound_count++]=0x6b;
        }
    }
    if(s[0x1051]!=255||s[0x1050]!=rom[0x11c1c+k]||(s[0x1050]&&!zt_mp_weapon_supported(s[0x1050])))s[0x2e]&=(uint8_t)~16u;

    /* R399 direct effect path: native projectile/foam/mine actors are
     * allocated in the actual shared pool, not the temporary hitscan roster.
     * The caller owns the surrounding world and participant transaction. */
    t.native=zt_mp_native_effects_available()&&special(s[0x1050]);
    /* Original shared state, including destructible wall replacements. */
    memcpy(s+6,world+6,4);memcpy(s+0xff6,world+0xff6,2);
    memcpy(s+BASE,world+BASE,0x24ee - BASE);
    memcpy(s+0x272c,world+0x272c,6);
    memcpy(s+0x6340,world+0x6340,8);
    s[0xccd6]=world[0xccd6];
    if(!t.native){
        t.real_pool=1;t.tail=MAX;
        for(unsigned i=0;i<life->snapshot.count;i++){
            unsigned j=life->snapshot.order[i];
            if(j>=MAX||!zt_mp_life_matches(life,world[0x28fc],j,life->generation[j]))goto invalid;
            t.t[j]=(Target){36,j,life->generation[j]};t.real_targets|=bit(j);t.tail=j;
        }
        if(dm)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(i!=shooter&&(members&bit(i))&&roster[i].alive){
            const uint8_t *p=roster[i].ram;if(!valid(p,world[0x28fc]))goto invalid;
            unsigned q=t.peer_count++;uint8_t *a=t.peers+q*REC;
            put(a,4,0x40);lng(a,10,0x13298);put(a,32,w(p,0xdec));put(a,34,w(p,0xdee));a[50]=p[0x1029];
            if(q)lng(a-REC,0,PEER_BUS+q*REC);
            t.peer_target[q]=(Target){i,MAX,0};
        }
    }
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=observe;
    /* Preserve positive fuel/ammo across the native weapon routine, including the last-round removal branch. No empty weapon is filled. */
    for(unsigned i=0;i<5;i++){unsigned a=0x1036+4*i,kind0=w(s,a),q=w(s,a+2);if(q&&protected_kind(kind0)){t.amounts[i]=q;t.kinds[i]=kind0;if(q<512)put(s,a+2,512);}}
    /* Native sprite coordinator through the ordinary effect tail. Local SAT
     * records are relocated later. $1634 starts the next link at one. */
    unsigned seen=0;
    for(unsigned i=0;i<5;i++){unsigned q=s[0x104a+i];if(q>=5||(seen&(1u<<q)))goto deferred;seen|=1u<<q;}
    if(!module_dispatch)goto deferred;
    put(s,0x42,1);t.sprite_stage=1;
    current=&t;module_dispatch(&c,0xece2);current=NULL;
    if(t.sprite_stage!=4||c.fault||c.a[7]!=BUS+0xf004||t.vest.open||t.priority_pc){fprintf(stderr,"sprite/weapon %u stage=%u fault=%u pc=%x info=%x sp=%x\n",k,t.sprite_stage,c.fault,c.fault_pc,c.fault_info,c.a[7]);goto deferred;}
    unsigned end=w(s,0x3e)*65536u+w(s,0x40),weapon_end=t.weapon_end;
    if(weapon_end<t.sprite_start||weapon_end>t.sprite_start+64||(weapon_end-t.sprite_start)%8||end<weapon_end||end>weapon_end+sizeof t.e.tail_sat||(end-weapon_end)%8)goto deferred;
    t.e.sprite_kind=s[0x1050];t.e.sprite_count=(weapon_end-t.sprite_start)/8;
    memcpy(t.e.sprite_sat,s+t.sprite_start-BUS,8*t.e.sprite_count);
    t.e.tail_count=(end-weapon_end)/8;
    memcpy(t.e.tail_sat,s+weapon_end-BUS,8*t.e.tail_count);
    if(t.e.sprite_kind==0)t.e.sprite_source=(w(r,0x105c)<2&&w(r,0x105a)>=2&&w(s,0x105a))?0x16c038:0x16c2b8;
    /* The original list must be restored before any shared-state commit. */
    restore_pool(&t,s);
    if(m->bank&&zt_native_sync(&bank,s,65536))goto deferred;
    if(!zt_mp_native_world_commit(world,s,life))goto deferred;
    world[0xccd6]=s[0xccd6];
    if(m->bank)*m->bank=bank;
    memcpy(r+0x1074,s+0x1074,14);
    memcpy(r+0x2728,s+0x2728,2); /* native ground pickup retry after depletion */
    if(t.injury){
        static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1072,0x1074},{0x2728,0x272a},{0x8ce,0x910}};
        for(unsigned i=0;i<sizeof spans/sizeof *spans;i++)memcpy(r+spans[i][0],s+spans[i][0],spans[i][1]-spans[i][0]);
    }
    memcpy(r+0x1036,s+0x1036,0x105e - 0x1036);memcpy(r+0x105e,s+0x105e,0x1068-0x105e);memcpy(r+0x2716,s+0x2716,4);r[0x2e]=pad;r[0x32]=pad;
    *out=t.e;free(s);return 1;
invalid:free(s);return -1;
deferred:free(s);return 0;
}
/* Same R292 native kick contact helper as single player. Separate journal
 * allows concurrent equipped-weapon fire without consuming its ammunition. */
extern void zt_r292_kick(ZTCpu *,int) __attribute__((weak));
int zt_mp_quick_kick_step(const uint8_t *world,const ZtMpActorLife *life,const ZtMpCombatMember *m,unsigned shooter,uint64_t members,const ZtMpCombatMember roster[36],unsigned dm,unsigned action,const uint8_t *rom,size_t len,ZtMpWeaponEvent *out){
    if(!world||!life||!m||!m->ram||!roster||!rom||len!=2097152||!out||!zt_r292_kick||shooter>=36||!valid(m->ram,world[0x28fc])||(action!=1&&action!=2))return 0;
    Trace t={0};t.e.peer=36;t.e.slot=64;
    const uint8_t *r=m->ram;unsigned floor=r[0x1029],x=w(r,0xdec),y=w(r,0xdee),grid=0x7cd6+1024*floor;
    if(!m->alive||w(r,0xde2)){*out=t.e;return 1;}
    uint8_t *s=malloc(65536);if(!s)return 0;memcpy(s,r,65536);
    memcpy(s+0x7bc6,world+0x7bc6,0x110+16*1024);put(s,2,0);put(s,0x2912,0);lng(s,0x1024,BUS+grid);lng(s,0xe12,BUS+grid+cell(x,y));put(s,0x1028,floor);
    for(unsigned i=0;i<life->snapshot.count;i++){
        unsigned j=life->snapshot.order[i];const uint8_t *a=life->snapshot.record[j];unsigned ax=w(a,32),ay=w(a,34);
        if(a[50]!=floor||ax>=8192||ay>=8192||!(w(a,4)&0xc8u))continue;
        int vis=zt_mp_actor_sight(world,rom,len,floor,ax,ay,x,y);if(vis<0||t.count==MAX)goto fail;
        if(vis)add(s,&t,a,ax,ay,floor,w(a,4),(Target){36,j,life->generation[j]});
    }
    if(dm)for(unsigned i=0;i<36;i++)if(i!=shooter&&(members&bit(i))&&roster[i].alive){const uint8_t *p=roster[i].ram;if(!valid(p,world[0x28fc]))goto fail;if(p[0x1029]!=floor)continue;
        unsigned ax=w(p,0xdec),ay=w(p,0xdee);int vis=zt_mp_actor_sight(world,rom,len,floor,ax,ay,x,y);if(vis<0||t.count==MAX)goto fail;
        if(vis)add(s,&t,NULL,ax,ay,floor,0x40,(Target){i,64,0});
    }
    put(s,0x24e8,t.count);lng(s,0x24ea,t.count?BUS+BASE:0);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=BUS+0x8000;c.a[7]=BUS+0xf000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=observe;
    current=&t;zt_r292_kick(&c,(int)action);current=NULL;
    if(c.fault||c.a[7]!=BUS+0xf000||t.priority_pc)goto fail;
    *out=t.e;free(s);return 1;
fail:free(s);return 0;
}
/* Retail fist contact $12088..$120EA: projected forward depth, reciprocal
 * threshold (Tony=100, others=160), and lateral aperture. Directions are
 * the same Q8 ROM table used by original movement. No range approximation. */
static int bot_melee(unsigned k,const uint8_t *rom){return k<=14&&rom[0x11c1c+k]==0;}
static int fist_contact(int dx,int dy,int vx,int vy,unsigned ch){
    int dot=dx*vx+dy*vy,depth=dot>=0?dot/64:-((-dot+63)/64);
    if(depth<2)return 0;
    int reciprocal=65536/depth;
    if(reciprocal>32767||reciprocal<=(ch==3?100:160))return 0;
    int lateral=(dy*vx-dx*vy)/depth;
    return abs(lateral)<=reciprocal/8;
}
static unsigned bot_heading(const uint8_t*rom,int dx,int dy){
    int score=INT_MIN;unsigned heading=0;
    for(unsigned a=0;a<512;a++){int v=dx*sw(w(rom,0x8124+4*a))+dy*sw(w(rom,0x8126+4*a));if(v>score){score=v;heading=a;}}
    return heading;
}
static int fist_reach(const uint8_t*rom,const uint8_t*r,unsigned x,unsigned y,unsigned tx,unsigned ty,int aimed){
    int dx=(int)tx-(int)x,dy=(int)ty-(int)y;
    unsigned h=aimed?w(r,0xe04):bot_heading(rom,dx,dy);
    if(!dx&&!dy)return 0;
    return fist_contact(dx,dy,sw(w(rom,0x8124+4*h)),sw(w(rom,0x8126+4*h)),w(r,0x1030));
}
/* The native ground receipt dispatch maps tile properties to item IDs.
 * Prefer useful firearm supplies; never synthesize a pickup or debit. */
static int bot_gun(unsigned k){return k==8||k==10||k==12||k==14;}
static unsigned bot_amount(const ZtMpCombatMember*m,unsigned k,int*room){
    unsigned amount=0;*room=0;
    if(m->bank){const struct zt_bank*b=&m->bank->bank;for(unsigned i=0;i<15;i++){unsigned q=b->items[i].kind;if(q==k)amount+=b->items[i].amount;if(!q&&i!=b->reserved)*room=1;}}
    else for(unsigned i=0;i<5;i++){unsigned q=w(m->ram,0x1036+4*i);if(q==k)amount+=w(m->ram,0x1038+4*i);if(!q)*room=1;}
    return amount;
}
static int bot_low_ammo(const ZtMpCombatMember*m,const uint8_t*rom){
    for(unsigned k=8;k<=14;k+=2){int room;unsigned a=bot_amount(m,k,&room),cap=w(rom,0x11240+2*k);if(cap&&a>=cap/2)return 0;}
    return 1;
}
static unsigned bot_supply(const ZtMpCombatMember*m,const uint8_t*world,const uint8_t*rom,unsigned floor,unsigned from,const unsigned first[1024],const unsigned hops[1024]){
    unsigned goal=1024,best=UINT_MAX;
    for(unsigned c=0;c<1024;c++){
        if(c==from||first[c]>=1024)continue;
        unsigned prop=world[0x7bc6+world[0x7cd6+1024*floor+c]],k=prop>=0x19&&prop<=0x24?prop-0x18:prop==0x36?14:0;
        if(!bot_gun(k))continue;
        int room;unsigned a=bot_amount(m,k,&room),cap=w(rom,0x11240+2*k);
        if(!cap||a>=cap||(!a&&!room))continue;
        unsigned cost=hops[c]*256u+(a?0u:64u);
        if(cost<best){best=cost;goal=c;}
    }return goal;
}
static int bot_has_gun(const ZtMpCombatMember*m){for(unsigned k=8;k<=14;k+=2){int room;if(bot_amount(m,k,&room))return 1;}return 0;}
/* An unreachable hostile is a valid target only if it can be attacked now. */
static int bot_target(const uint8_t*world,const uint8_t*rom,size_t len,unsigned floor,unsigned x,unsigned y,unsigned ax,unsigned ay,const uint8_t*r,const unsigned first[1024],const unsigned *hops,int armed,unsigned k,unsigned *best,unsigned *rank,unsigned *tx,unsigned *ty){
    unsigned d=zt_mp_native_distance((uint16_t)(ax-x),(uint16_t)(ay-y));
    unsigned goal=cell(ax,ay);
    unsigned cost=d;
    if(hops&&first[goal]<1024){unsigned path=hops[goal]*256u;if(path>cost)cost=path;}
    if(cost>=*rank)return 1;
    if(first[goal]>=1024){
        if(!armed||(bot_melee(k,rom)&&!fist_reach(rom,r,x,y,ax,ay,0)))return 1;
        int vis=zt_mp_actor_sight(world,rom,len,floor,ax,ay,x,y);
        if(vis<0)return 0;
        if(!vis)return 1;
    }
    *rank=cost;*best=d;*tx=ax;*ty=ay;return 1;
}
/* Count unsuccessful forward attempts, not idle/aiming time. A temporary
 * avoided waypoint expires even when there is no alternative route. */
static void nav_observe(ZtMpBotNav*n,unsigned x,unsigned y,unsigned floor,int alive){
    if(!n->active||n->floor!=floor||!alive||abs((int)x-n->anchor_x)>512||abs((int)y-n->anchor_y)>512){
        *n=(ZtMpBotNav){.anchor_x=x,.anchor_y=y,.floor=floor,.active=(uint8_t)alive};return;
    }
    if(n->cooldown&&!--n->cooldown)n->avoid=0;
    if(abs((int)x-n->anchor_x)+abs((int)y-n->anchor_y)>=16){n->anchor_x=x;n->anchor_y=y;n->attempts=0;}
    else if(n->forward&&n->waypoint&&++n->attempts>=12){
        if(n->waypoint!=cell(x,y)+1){n->avoid=n->waypoint;n->cooldown=45;}
        n->waypoint=0;n->attempts=0;
    }
    n->forward=0;
}
/* Native $B4E4/E3F8 traversal classes; bot goals only, never mutate RAM.
 * +1/-1 here are floor indices, not elevator motion state signs. */
static unsigned floor_class(const uint8_t *world,unsigned floor,unsigned c){return world[0x7bc6+world[0x7cd6+1024*floor+c]];}
static int lift_class(unsigned p){return (p>=49&&p<=52)||(p>=80&&p<=91);}
static int lift_type(unsigned p){return p>=80&&p<=91?(int)((p-80)%4):(p>=49&&p<=52?(int)p-49:-1);}
static int lift_active(unsigned p){return lift_type(p)>0;}
static int stair_class(unsigned p){return p==23||p==63||p==71||p==79;}
static unsigned neighbor(unsigned c,unsigned d){unsigned x=c%32,y=c/32;switch(d){case 0:return x?c-1:1024;case 1:return x<31?c+1:1024;case 2:return y?c-32:1024;default:return y<31?c+32:1024;}}
/* The retail U-shaped ramp has a signed landing, its matching slope,
 * then a flat entrance. Identify the arrival-side exit by classes, not by
 * a fixed map coordinate. All retail stair variants are checked separately. */
static unsigned stair_exit_cell(const uint8_t *world,unsigned floor,unsigned c,int h){
    unsigned p=floor_class(world,floor,c);
    if(!stair_class(p)||(h!=-64&&h!=64))return 1024;
    unsigned flat=p==23?19u:p-2u,slope=h<0?flat-1:flat+1,landing=h<0?21u:22u;
    for(unsigned d=0;d<4;d++){
        unsigned a=neighbor(c,d);if(a>=1024||floor_class(world,floor,a)!=landing)continue;
        for(unsigned q=0;q<4;q++){
            unsigned b=neighbor(a,q);if(b>=1024||floor_class(world,floor,b)!=slope)continue;
            unsigned z=neighbor(b,q);if(z<1024&&floor_class(world,floor,z)==flat)return z;
        }
    }
    return 1024;
}
/* R411: collision triangles have two open sides, not four. Route through
 * their free half with a 128-unit diagonal clearance, rather than center
 * (which lies on the solid boundary for shapes 2/4). */
static unsigned shape_at(const uint8_t*world,const uint8_t*rom,unsigned floor,unsigned c){
    unsigned p=floor_class(world,floor,c),s=rom[0xe23e + p];return p&&s<6?s:0;
}
static unsigned sides(unsigned s){
    static const unsigned mask[]={15,0,9,5,6,10}; /* W E N S */
    return mask[s];
}
static void waypoint_xy(const uint8_t*world,const uint8_t*rom,unsigned floor,unsigned c,unsigned *x,unsigned *y){
    static const unsigned fx[]={128,128,64,64,192,192},fy[]={128,128,192,64,64,192};
    unsigned s=shape_at(world,rom,floor,c);*x=(c%32)*256+fx[s];*y=(c/32)*256+fy[s];
}
static unsigned waypoint_distance(const uint8_t*world,const uint8_t*rom,unsigned floor,unsigned c,unsigned x,unsigned y){
    unsigned tx,ty;waypoint_xy(world,rom,floor,c,&tx,&ty);return (unsigned)(abs((int)x-(int)tx)+abs((int)y-(int)ty));
}
static int triangle_routes(const uint8_t*world,const uint8_t*rom,unsigned floor,const uint8_t*pass,unsigned from,unsigned avoid,unsigned first[1024],unsigned *hops){
    unsigned q[1024],head=0,tail=0;
    if(from>=1024||!pass[from])return 0;
    for(unsigned i=0;i<1024;i++){first[i]=1024;if(hops)hops[i]=1024;}
    if(hops)hops[from]=0;
    first[from]=from;q[tail++]=from;
    while(head<tail){unsigned c=q[head++],m=sides(shape_at(world,rom,floor,c));
        for(unsigned d=0;d<4;d++){unsigned n=neighbor(c,d);
            if(n>=1024||n==avoid||!pass[n]||first[n]!=1024||!(m&(1u<<d))||!(sides(shape_at(world,rom,floor,n))&(1u<<(d^1))))continue;
            first[n]=c==from?n:first[c];if(hops)hops[n]=hops[c]+1;q[tail++]=n;
        }
    }return 1;
}
/* Search all floor regions; lift state sign is part of each node. */
#define GRAPH_N (16u*1024u*2u)
static unsigned lift_vestibule(const uint8_t*world,const uint8_t*rom,unsigned f,unsigned c){
    unsigned p=floor_class(world,f,c);if(!lift_active(p))return 1024;
    unsigned m=sides(shape_at(world,rom,f,c));
    for(unsigned d=0;d<4;d++){unsigned a=neighbor(c,d);if(a<1024&&lift_type(floor_class(world,f,a))==0&&(m&(1u<<d))&&(sides(shape_at(world,rom,f,a))&(1u<<(d^1))))return a;}
    return 1024;
}
static int graph_goal(const uint8_t*world,const uint8_t*rom,const uint8_t*r,unsigned from,unsigned floor,unsigned target,unsigned destcell,unsigned avoid,unsigned *trigger,int *direction,unsigned *stop){
    uint16_t q[GRAPH_N],edge[GRAPH_N];int8_t dir[GRAPH_N];uint8_t stops[GRAPH_N];
    uint8_t seen[GRAPH_N]={0},prop[16*1024],mask[16*1024];
    for(unsigned i=0;i<16*1024;i++){prop[i]=(uint8_t)floor_class(world,i/1024,i%1024);mask[i]=(uint8_t)sides(shape_at(world,rom,i/1024,i%1024));}
    unsigned root=2*(floor*1024+from)+(sw(w(r,0x1170))<0),head=0,tail=0;
    q[tail++]=(uint16_t)root;seen[root]=1;edge[root]=1024;dir[root]=0;stops[root]=0;
    while(head<tail){unsigned node=q[head++],idx=node/2,f=idx/1024,c=idx%1024,sign=node&1;
        if(f==target&&c==destcell&&edge[node]<1024){*trigger=edge[node];*direction=dir[node];*stop=stops[node];return 1;}
        for(unsigned d=0;d<4;d++){
            unsigned a=neighbor(c,d);if(a>=1024||(f==floor&&a==avoid)||!(mask[idx]&(1u<<d))||!(mask[f*1024+a]&(1u<<(d^1))))continue;
            unsigned p=prop[f*1024+a],z=a,g=f,sg=sign,t=1024;int delta=0;
            if(stair_class(p)){
                unsigned landing=prop[idx];if(landing!=21&&landing!=22)continue;
                delta=landing==22?1:-1;int df=(int)f+delta;if(df<0||df>=16||prop[1024*(unsigned)df+a]!=p)continue;
                if(stair_exit_cell(world,f,a,delta*64)>=1024)continue;
                g=(unsigned)df;z=stair_exit_cell(world,g,a,-delta*64);if(z>=1024)continue;t=a;
            }else if(lift_active(p)){
                int type=lift_type(p);delta=type==1?-1:type==2?1:sign?1:-1;
                int df=(int)f;unsigned terminal=delta>0?1u:2u;
                do{df+=delta;if(df<0||df>=16)break;int dt=lift_type(prop[(unsigned)df*1024+a]);if(dt<1){df=-1;break;}if((unsigned)dt==terminal)break;
                    /* Native vestibule entry stops motion and preserves sign.
                     * This edge represents a complete disembarkation, not a
                     * hypothetical stationary intermediate cabin. */
                    if(dt==3){unsigned v=lift_vestibule(world,rom,(unsigned)df,a);
                        if(v<1024){unsigned nn=2*((unsigned)df*1024+v)+(delta>0);
                            if(!seen[nn]){seen[nn]=1;edge[nn]=edge[node]<1024?edge[node]:(uint16_t)a;dir[nn]=edge[node]<1024?dir[node]:(int8_t)delta;stops[nn]=edge[node]<1024?stops[node]:(uint8_t)(df+1);q[tail++]=(uint16_t)nn;}
                        }
                    }
                }while(1);
                if(df<0||df>=16)continue;
                g=(unsigned)df;sg=delta>0;z=a;t=a;
            }
            unsigned nn=2*(g*1024+z)+sg;if(seen[nn])continue;
            seen[nn]=1;edge[nn]=edge[node]<1024?edge[node]:(uint16_t)t;dir[nn]=edge[node]<1024?dir[node]:(int8_t)delta;stops[nn]=edge[node]<1024?stops[node]:0;q[tail++]=(uint16_t)nn;
        }
    }return 0;
}
/* R414: evaluate the real exit region before committing to a stop. A
 * route that immediately boards the same shaft is not a reason to exit. */
static int lift_exit_needed(const uint8_t*world,const uint8_t*rom,const uint8_t*r,
    const ZtMpCombatMember roster[36],unsigned bot,uint64_t members,unsigned dm,
    unsigned humans,unsigned floor,unsigned shaft,unsigned vestibule){
    uint8_t pass[1024];unsigned first[1024];
    for(unsigned c=0;c<1024;c++){unsigned p=floor_class(world,floor,c);
        pass[c]=(uint8_t)(!lift_active(p)&&!stair_class(p)&&shape_at(world,rom,floor,c)!=1);}
    if(!triangle_routes(world,rom,floor,pass,vestibule,1024,first,NULL))return 0;
    unsigned best=17;int exit=0;
    for(unsigned i=0;i<(dm?36u:humans);i++)if(i!=bot&&(members&bit(i))&&roster[i].alive){
        const uint8_t*p=roster[i].ram;if(!valid(p,world[0x28fc]))continue;
        unsigned f=p[0x1029],z=cell(w(p,0xdec),w(p,0xdee)),d=(unsigned)abs((int)f-(int)floor);
        if(d>=best)continue;
        if(f==floor&&first[z]<1024){best=d;exit=1;continue;}
        unsigned trigger,stop;int direction;
        if(graph_goal(world,rom,r,vestibule,floor,f,z,1024,&trigger,&direction,&stop)){
            best=d;exit=trigger!=shaft;
        }
    }
    return exit;
}
static unsigned manhattan(unsigned a,unsigned b){return (unsigned)(abs((int)(a%32)-(int)(b%32))+abs((int)(a/32)-(int)(b/32)));}
/* Do not route through other transition tiles on the way to a selected one.
 * The first-hop field traverses accessible open and triangular cells; transition cells
 * are explicit endpoints, entered from a reachable adjacent cell. */
static int floor_goal(const uint8_t*world,const uint8_t*rom,const uint8_t*r,const uint8_t pass[1024],unsigned from,unsigned floor,unsigned target,unsigned selected,int selected_delta,ZtMpBotNav*nav,unsigned*tx,unsigned*ty,unsigned*waypoint){
    int delta=selected<1024?selected_delta:target>floor?1:-1,state=sw(w(r,0x1170)),h=sw(w(r,0x116e));
    unsigned here=floor_class(world,floor,from),avoid=nav&&nav->avoid?nav->avoid-1u:1024u;
    uint8_t walk[1024];unsigned first[1024];memcpy(walk,pass,sizeof walk);
    for(unsigned c=0;c<1024;c++){unsigned p=floor_class(world,floor,c);if(lift_active(p)||stair_class(p))walk[c]=0;}
    walk[from]=1;
    if(!triangle_routes(world,rom,floor,walk,from,avoid,first,NULL))return 0;
    unsigned next=1024,goal=1024,best=UINT_MAX,aimx=128,aimy=128;
    /* A stopped lift must be left before another entry. Keep the exit
     * waypoint until centered, rather than bouncing across its boundary. */
    if(lift_active(here)||(nav&&nav->lift_exit)){
        if(nav&&nav->lift_exit){unsigned e=nav->lift_exit-1u;
            if(e<1024&&first[e]<1024&&(!lift_active(here)||e!=from)){
                if(from!=e||abs((int)w(r,0xdec)-(int)(e%32*256+128))+abs((int)w(r,0xdee)-(int)(e/32*256+128))>48){goal=e;next=first[e];goto chosen;}
            }
            nav->lift_exit=0;
        }
        if(lift_active(here)){
            for(unsigned d=0;d<4;d++){unsigned c=neighbor(from,d);if(c<1024&&c!=avoid&&walk[c]){goal=next=c;break;}}
            if(goal>=1024)return 0;
            if(nav)nav->lift_exit=goal+1;
            goto chosen;
        }
    }
    for(unsigned c=0;c<1024;c++){
        if(selected<1024&&c!=selected)continue;
        if((int)floor+delta<0||(int)floor+delta>=16)continue;
        unsigned p=floor_class(world,floor,c),dest=floor_class(world,(unsigned)((int)floor+delta),c);
        if(!pass[c]||c==avoid)continue;
        int type=lift_type(p),direction=type==1?-1:type==2?1:type==3?(state<0?1:-1):0;
        int stairs=stair_class(p)&&stair_class(dest);
        if(!(direction==delta&&lift_class(dest))&&!stairs)continue;
        if(stairs&&p==dest&&(stair_exit_cell(world,floor,c,delta*64)>=1024||stair_exit_cell(world,(unsigned)((int)floor+delta),c,-delta*64)>=1024))continue;
        unsigned fx=128,fy=128;
        if(stairs){int high=(p==23||p==71)==(delta<0);if(p==23||p==63)fx=high?192:64;else fy=high?192:64;}
        if(c==from&&stairs&&((h==64)==(delta>0))){goal=next=c;aimx=fx;aimy=fy;break;}
        for(unsigned d=0;d<4;d++){
            unsigned a=neighbor(c,d);if(a>=1024||first[a]>=1024||a==avoid)continue;
            if(stairs){unsigned ap=floor_class(world,floor,a);
                /* The native stair landing sets the required signed height.
                 * Prefer that landing over cutting across the trigger wall. */
                if(ap!=(delta>0?22u:21u))continue;
                if(a==from&&((h==64)!=(delta>0)))continue;
            }
            unsigned cost=manhattan(from,a)+1;if(cost>=best)continue;
            best=cost;goal=c;next=a==from?c:first[a];aimx=next==c?fx:128;aimy=next==c?fy:128;
        }
    }
chosen:
    if(next>=1024)return 0;
    if(nav&&nav->goal==goal+1&&nav->waypoint==from+1&&from!=goal&&waypoint_distance(world,rom,floor,from,w(r,0xdec),w(r,0xdee))>48){next=from;aimx=aimy=128;}
    waypoint_xy(world,rom,floor,next,tx,ty);if(next==goal&&stair_class(floor_class(world,floor,next))){*tx=next%32*256+aimx;*ty=next/32*256+aimy;}*waypoint=next;
    if(nav){if(nav->waypoint!=next+1)nav->attempts=0;nav->waypoint=next+1;nav->goal=goal+1;}
    return 1;
}
/* R415: host-only patrol. Retain a reachable goal until centered; never
 * select an unseen region by teleporting or enter an active transition.
 * Prefer nearby unvisited cells, rotating ties per bot to spread search. */
static unsigned patrol_goal(ZtMpBotNav *nav,const uint8_t *world,const uint8_t *rom,
    unsigned floor,unsigned from,unsigned x,unsigned y,unsigned bot,const unsigned first[1024]){
    unsigned old=nav->patrol_goal?nav->patrol_goal-1u:1024u;
    if(old<1024&&first[old]<1024&&old!=from)return old;
    if(old==from&&waypoint_distance(world,rom,floor,from,x,y)>48)return old;
    for(unsigned sweep=0;sweep<2;sweep++){
        unsigned best=1024,cost=UINT_MAX;
        for(unsigned i=0;i<1024;i++){
            unsigned c=(i+bot*137u)%1024;
            if(c==from||first[c]>=1024||(nav->visited[c/8]&(1u<<(c%8))))continue;
            unsigned p=floor_class(world,floor,c);
            if(lift_class(p)||stair_class(p)||p==21||p==22||p==18||p==20||p==60||p==62||p==68||p==70||p==76||p==78)continue;
            unsigned d=manhattan(c,from);if(d<cost){best=c;cost=d;}
        }
        if(best<1024){nav->patrol_goal=best+1;return best;}
        memset(nav->visited,0,sizeof nav->visited);nav->visited[from/8]|=1u<<(from%8);
    }
    nav->patrol_goal=0;return 1024;
}
static int bot_command(const uint8_t*world,const ZtMpActorLife*life,const ZtMpCombatMember roster[36],unsigned bot,uint64_t members,unsigned dm,unsigned humans,const uint8_t*rom,size_t len,ZtMpBotNav*nav,ZtMpCommand*out){
    if(!world||!life||!roster||!rom||len!=2097152||!out||bot>=36||!(members&bit(bot))||members>>36||dm>1||!valid(roster[bot].ram,world[0x28fc])||life->snapshot.count>64)return 0;
    ZtMpCommand cmd={0};const uint8_t*r=roster[bot].ram;unsigned x=w(r,0xdec),y=w(r,0xdee),floor=r[0x1029],best=65536,tx=0,ty=0,k=kind(r);if(nav){
        unsigned stop=nav->lift_stop,shaft=nav->lift_shaft;
        int arrived=nav->active&&nav->floor!=floor&&abs((int)nav->floor-(int)floor)==1;
        nav_observe(nav,x,y,floor,roster[bot].alive&&!w(r,0xde2));
        if(arrived&&nav->active&&shaft==cell(x,y)+1&&lift_active(floor_class(world,floor,cell(x,y)))){nav->lift_stop=stop;nav->lift_shaft=shaft;}
        if(arrived&&nav->active){unsigned z=stair_exit_cell(world,floor,cell(x,y),sw(w(r,0x116e)));if(z<1024)nav->stair_exit=z+1;}
    }if(!roster[bot].alive||w(r,0xde2)){*out=cmd;return 1;}
    int lift_state=sw(w(r,0x1170)),backward=0,attack=0;
    if(lift_class(floor_class(world,floor,cell(x,y)))&&(lift_state==1||lift_state==-1)){
        if(nav){nav->waypoint=nav->goal=nav->lift_exit=0;nav->attempts=0;
            unsigned shaft=cell(x,y);
            if(lift_type(floor_class(world,floor,shaft))==3){
                unsigned v=lift_vestibule(world,rom,floor,shaft);
                if(v<1024&&lift_exit_needed(world,rom,r,roster,bot,members,dm,humans,floor,shaft,v)){
                    nav->lift_stop=floor+1;nav->lift_shaft=shaft+1;
                    waypoint_xy(world,rom,floor,v,&tx,&ty);backward=1;goto steer;
                }
            }
        }
        *out=cmd;return 1;
    }
    /* Native collision table: route through open sides of triangles;
     * the original movement routine still handles actual collision. */
    uint8_t pass[1024];unsigned first[1024],hops[1024],grid=0x7cd6+1024*floor,from=cell(x,y);
    for(unsigned i=0;i<1024;i++){unsigned p=world[0x7bc6+world[grid+i]],shape=rom[0xe23e + p];pass[i]=(uint8_t)(!p||shape!=1);}
    pass[from]=1;
    uint8_t local[1024];memcpy(local,pass,sizeof local);
    for(unsigned c=0;c<1024;c++){unsigned p=floor_class(world,floor,c);if(stair_class(p)||lift_active(p))local[c]=0;}
    local[from]=1;
    if(nav)nav->visited[from/8]|=1u<<(from%8);
    if(!triangle_routes(world,rom,floor,local,from,nav&&nav->avoid?nav->avoid-1u:1024u,first,hops))return 0;
    if(nav&&nav->stair_exit){
        unsigned goal=nav->stair_exit-1u;
        if(goal>=1024)nav->stair_exit=0;
        else if(from==goal&&sw(w(r,0x116e))==0&&
                abs((int)x-(int)(goal%32*256+128))+abs((int)y-(int)(goal/32*256+128))<=48){
            nav->stair_exit=nav->goal=nav->waypoint=0;nav->attempts=0;
        }else{
            /* Never choose the opposite landing before completing the exit.
             * The arrival trigger is allowed only as the starting cell. */
            uint8_t exitpass[1024];unsigned exitfirst[1024];memcpy(exitpass,pass,sizeof exitpass);
            for(unsigned c=0;c<1024;c++)if(stair_class(floor_class(world,floor,c))||lift_active(floor_class(world,floor,c)))exitpass[c]=0;
            exitpass[from]=1;
            if(!triangle_routes(world,rom,floor,exitpass,from,nav->avoid?nav->avoid-1u:1024u,exitfirst,NULL))return 0;
            unsigned next=exitfirst[goal];
            if(next>=1024){*out=cmd;return 1;}
            if(nav->goal==goal+1&&nav->waypoint==from+1&&from!=goal&&
                waypoint_distance(world,rom,floor,from,x,y)>48)next=from;
            waypoint_xy(world,rom,floor,next,&tx,&ty);
            if(nav->waypoint!=next+1)nav->attempts=0;
            nav->goal=goal+1;nav->waypoint=next+1;goto steer;
        }
    }
    /* Non-Tony bots stock up when no firearm is at half native capacity.
     * Use the same reachable graph as combat, not straight-line distance. */
    if(nav&&w(r,0x1030)!=3&&bot_low_ammo(&roster[bot],rom)){
        unsigned g=bot_supply(&roster[bot],world,rom,floor,from,first,hops);
        if(g<1024){unsigned next=first[g];
            if(nav->goal==g+1&&nav->waypoint==from+1&&from!=g&&waypoint_distance(world,rom,floor,from,x,y)>48)next=from;
            waypoint_xy(world,rom,floor,next,&tx,&ty);
            if(nav->waypoint!=next+1)nav->attempts=0;
            nav->goal=g+1;nav->waypoint=next+1;goto steer;
        }
    }
    unsigned rank=UINT_MAX;
    int melee=bot_melee(k,rom);
    /* Select a stocked gun via the original inventory cycle; Tony retains
     * his melee preference. Wait for native transition/cooldown and edge. */
    if(nav&&w(r,0x1030)!=3&&(!bot_gun(k)||r[0x104a]>=5||!w(r,0x1038+4*r[0x104a]))&&bot_has_gun(&roster[bot])){
        if(!(r[0x32]&32)&&!w(r,0x105a)&&r[0x1051]==255)cmd.pad=32;
        *out=cmd;return 1;
    }
    int armed=melee||(r[0x104a]<5&&zt_mp_weapon_supported(k)&&w(r,0x1038+4*r[0x104a]));
    for(unsigned i=0;i<life->snapshot.count;i++){
        unsigned j=life->snapshot.order[i];if(j>=64)return 0;const uint8_t*a=life->snapshot.record[j];
        if(a[50]!=floor||!(w(a,4)&0x40)||w(a,32)>=8192||w(a,34)>=8192||!w(a,54)||(w(a,54)&0x8000))continue;
        if(!bot_target(world,rom,len,floor,x,y,w(a,32),w(a,34),r,first,nav?hops:NULL,armed,k,&best,&rank,&tx,&ty))return 0;
    }
    if(dm)for(unsigned i=0;i<36;i++)if(i!=bot&&(members&bit(i))&&roster[i].alive){const uint8_t*p=roster[i].ram;if(!valid(p,world[0x28fc]))return 0;if(p[0x1029]!=floor)continue;if(!bot_target(world,rom,len,floor,x,y,w(p,0xdec),w(p,0xdee),r,first,nav?hops:NULL,armed,k,&best,&rank,&tx,&ty))return 0;}
    int follow=0;
    if(best==65536&&!dm){
        /* AvP-style teammate goal selection, but use ZT's native cells.
         * Only reachable living humans on this floor qualify. */
        for(unsigned i=0;i<humans&&i<36;i++)if(i!=bot&&(members&bit(i))&&roster[i].alive){
            const uint8_t*p=roster[i].ram;if(!valid(p,world[0x28fc]))return 0;if(p[0x1029]!=floor)continue;
            unsigned ax=w(p,0xdec),ay=w(p,0xdee),d=zt_mp_native_distance((uint16_t)(ax-x),(uint16_t)(ay-y));
            if(d<best&&first[cell(ax,ay)]<1024){best=d;tx=ax;ty=ay;follow=1;}
        }
    }
    /* If same-floor goals are exhausted, pursue a real other-floor player
     * through a reachable native lift or staircase. Never assign their floor. */
    int traversal=0;
    if(best==65536){unsigned diff=17,target=floor,selected=1024,stop=0;int delta=0;
        for(unsigned i=0;i<(dm?36u:humans)&&i<36;i++)if(i!=bot&&(members&bit(i))&&roster[i].alive){
            const uint8_t*p=roster[i].ram;if(!valid(p,world[0x28fc]))return 0;
            unsigned f=p[0x1029],d=(unsigned)abs((int)f-(int)floor),z=cell(w(p,0xdec),w(p,0xdee));
            if(d>=diff)continue;
            unsigned t,landing;int step;
            if(graph_goal(world,rom,r,from,floor,f,z,nav&&nav->avoid?nav->avoid-1u:1024u,&t,&step,&landing)){target=f;diff=d;selected=t;delta=step;stop=landing;}
        }
        if(selected>=1024)for(unsigned i=0;i<(dm?36u:humans)&&i<36;i++)if(i!=bot&&(members&bit(i))&&roster[i].alive){
            const uint8_t*p=roster[i].ram;unsigned f=p[0x1029],d=(unsigned)abs((int)f-(int)floor);if(d&&d<diff){diff=d;target=f;}
        }
        /* If left at an intermediate vestibule without a reachable target,
         * resume in the native saved direction, not a forced reversal. */
        if(selected>=1024&&lift_type(floor_class(world,floor,from))==0&&abs(lift_state)==2){
            for(unsigned d=0;d<4;d++){
                unsigned a=neighbor(from,d);
                if(a<1024&&lift_type(floor_class(world,floor,a))==3&&lift_vestibule(world,rom,floor,a)==from){
                    selected=a;delta=lift_state<0?1:-1;stop=0;break;
                }
            }
        }
        if(selected>=1024&&abs(lift_state)==2&&lift_active(floor_class(world,floor,from)))selected=from;
        unsigned waypoint;
        if(nav){nav->lift_stop=stop;nav->lift_shaft=stop?selected+1:0;}
        if((selected<1024||target!=floor)&&floor_goal(world,rom,r,pass,from,floor,target,selected,delta,nav,&tx,&ty,&waypoint)){traversal=1;follow=1;}
        else {
            int patrol=dm;
            if(!dm){patrol=1;for(unsigned i=0;i<humans;i++)if((members&bit(i))&&roster[i].alive){patrol=0;break;}}
            unsigned g=nav&&patrol?patrol_goal(nav,world,rom,floor,from,x,y,bot,first):1024;
            if(g>=1024){if(nav){nav->waypoint=nav->goal=0;nav->attempts=0;}*out=cmd;return 1;}
            waypoint_xy(world,rom,floor,g,&tx,&ty);follow=1;best=65535;
        }
    }else if(nav)nav->patrol_goal=0;
    int vis=traversal?0:zt_mp_actor_sight(world,rom,len,floor,tx,ty,x,y);if(vis<0)return 0;
    if(!traversal&&follow&&vis&&best<=384){if(nav){nav->waypoint=nav->goal=0;nav->attempts=0;}*out=cmd;return 1;}
    attack=!follow&&vis&&armed&&(!melee||fist_reach(rom,r,x,y,tx,ty,0));
    if(traversal){/* Already resolved a native movement waypoint. */}
    else if(!attack){unsigned goal=cell(tx,ty),next=first[goal];if(next>=1024){if(nav){nav->waypoint=nav->goal=0;nav->attempts=0;}*out=cmd;return 1;}
        /* Finish entering a cell before turning toward the next one. This
         * prevents premature corner cuts as soon as the cell index changes. */
        if(nav&&nav->goal==goal+1&&nav->waypoint==from+1&&from!=goal&&
           waypoint_distance(world,rom,floor,from,x,y)>48)next=from;
        if((next!=from||from!=goal) && !(!follow&&melee&&vis&&next==goal)){waypoint_xy(world,rom,floor,next,&tx,&ty);}
        if(nav){if(nav->waypoint!=next+1)nav->attempts=0;nav->waypoint=next+1;nav->goal=goal+1;}
    }else if(nav){nav->waypoint=nav->goal=0;nav->attempts=0;}
steer:;
    int dx=(int)tx-(int)x,dy=(int)ty-(int)y;unsigned heading=bot_heading(rom,dx,dy);
    int err=(int)((heading+512-w(r,0xe04)+256)&511)-256;
    if(backward&&abs(err)>128){err=(int)((heading+512-w(r,0xe04))&511)-256;backward=2;}
    int predicted=err-sw(w(r,0xe7e));
    if(attack){
        /* Aim with the same proportional native yaw path as a human analog
         * stick. Do not advance/fire during correction or while still turning.
         * Direct yaw removes digital turn momentum and prevents oscillation. */
        if(nav&&(abs(err)>4||abs(sw(w(r,0xe7e)))>2)){
            int step=err>16?16:err< -16?-16:err;
            cmd.pad=0x80;cmd.flags|=ZT_MP_CMD_DIRECT_YAW;
            cmd.turn=(int16_t)(step*32767/16);
            /* Round away from zero so proportional conversion produces step. */
            if(step>0&&step<16)cmd.turn++;else if(step<0&&step> -16)cmd.turn--;
        }else if(abs(err)<=4 && abs(sw(w(r,0xe7e)))<=4){
            if(!(r[0x32]&16)&&!w(r,0x105a)&&(!bot_melee(k,rom)||fist_reach(rom,r,x,y,tx,ty,1)))cmd.pad=16;
        }else if(predicted>4)cmd.pad=8;else if(predicted< -4)cmd.pad=4;
    }else if(predicted>12)cmd.pad=8;else if(predicted< -12)cmd.pad=4;
    else if(err>=-24&&err<=24)cmd.pad=backward==2?2:1;
    if(nav)nav->forward=(cmd.pad==1);
    *out=cmd;return 1;
}
int zt_mp_bot_command(const uint8_t*world,const ZtMpActorLife*life,const ZtMpCombatMember roster[36],unsigned bot,uint64_t members,unsigned dm,const uint8_t*rom,size_t len,ZtMpCommand*out){return bot_command(world,life,roster,bot,members,dm,bot<4?bot:4,rom,len,NULL,out);}
int zt_mp_bot_command_nav(const uint8_t*world,const ZtMpActorLife*life,const ZtMpCombatMember roster[36],unsigned bot,uint64_t members,unsigned dm,unsigned humans,const uint8_t*rom,size_t len,ZtMpBotNav*nav,ZtMpCommand*out){
    if(!nav||humans<1||humans>4)return 0;
    ZtMpBotNav next=*nav;
    if(!bot_command(world,life,roster,bot,members,dm,humans,rom,len,&next,out))return 0;
    *nav=next;return 1;
}
int zt_mp_armed_coordinator_tick(void *u,void *context,uint64_t members,void *const *actors,const ZtMpCommand *commands,uint64_t tick){
    ZtMpArmedDriver *d=u;ZtMpCombatWorld *world=context;ZtMpCombatMember m[36]={0};ZtMpCommand cmd[36];
    if(!d||!world||!actors||!commands||!members||members>>36||!d->humans||d->humans>4||d->deathmatch>1)return 0;
    ZtMpBotNav nav[36];memcpy(nav,world->bot_nav,sizeof nav);
    memcpy(cmd,commands,sizeof cmd);for(unsigned i=0;i<36;i++)if(members&bit(i)){if(!actors[i])return 0;m[i]=*(ZtMpCombatMember*)actors[i];}
    for(unsigned i=d->humans;i<36;i++)if(members&bit(i)){uint16_t flags=cmd[i].flags;if(!zt_mp_bot_command_nav(world->ram,&world->life,m,i,members,d->deathmatch,d->humans,d->base.rom,d->base.len,&nav[i],&cmd[i]))return 0;cmd[i].flags|=flags&(ZT_MP_CMD_RESPONSIVE|ZT_MP_CMD_NO_KNOCKBACK|ZT_MP_CHEAT_MASK);}
    if(zt_mp_gameplay_armed_tick_staged(world->ram,&world->life,&world->clock,tick,members,m,cmd,d->base.rom,d->base.len,d->base.hit,d->base.user,zt_mp_weapon_step,d->deathmatch,&world->result,d->spawn_stage)!=1)return 0;
    for(unsigned i=0;i<36;i++)if(!(members&bit(i))||!m[i].alive)nav[i]=(ZtMpBotNav){0};
    memcpy(world->bot_nav,nav,sizeof nav);
    for(unsigned i=0;i<36;i++)if(members&bit(i))((ZtMpCombatMember*)actors[i])->alive=m[i].alive;
    return 1;
}
int zt_mp_armed_session_tick(ZtMpSession*s,const ZtMpCommand*c){
    if(!s||s->ops.tick!=zt_mp_armed_coordinator_tick||!s->user)return 0;
    ZtMpArmedDriver *d=s->user;if(d->humans!=s->setup.humans||d->deathmatch!=s->setup.deathmatch)return 0;
    if(!zt_mp_tick(s,c))return 0;
    if(!s->setup.deathmatch)return 1;
    /* All committed kills on the final tick count even when the time or
     * score limit is reached. Slot order is deterministic. */
    for(unsigned l=0;l<48;l++)if(s->worlds[l].members){ZtMpCombatWorld *w=s->worlds[l].context;
        for(unsigned i=0;i<s->setup.humans+s->setup.bots;i++){uint64_t victims=w->result.pvp_defeated[i];while(victims){victims&=victims-1;if(s->score[i]<UINT_MAX)s->score[i]++;}if(s->setup.score_limit&&s->score[i]>=s->setup.score_limit)s->finished=1;}
    }
    return 1;
}
