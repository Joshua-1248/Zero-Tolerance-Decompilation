#include "zt_mp_lifecycle.h"
#include "zt_mp_gameplay.h"
#include "../../src/native_texture_clock_r209.h"
#include "../../src/native_m68k_rt_r158.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RAM 65536u
#define GRID 0x7cd6u
#define BUS 0xff0000u
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
static unsigned cell(const uint8_t*r){return (word(r,0xdee)>>8)*32+(word(r,0xdec)>>8);}
static int pose(const uint8_t*r,unsigned l){return r&&r[0x28fc]==l&&r[0x1029]<16&&word(r,0xdec)<8192&&word(r,0xdee)<8192&&word(r,0xe04)<512;}
static int living(const uint8_t*r){unsigned hp=word(r,0xde4);return hp&&hp<32768;}
struct ZtMpLifecycle {
    const ZtMpSession *owner; ZtMpSpawnStage spawn_stage; unsigned count,delay; uint64_t due[36],last_tick;
    uint64_t accepted; unsigned banked[36]; uint8_t seed[36][RAM]; struct zt_native_bank banks[36];
};
typedef struct {
    ZtMpSession s; ZtMpCombatMember members[36]; struct zt_native_bank banks[36];
    ZtMpCombatWorld worlds[48]; uint8_t ram[36+48][RAM];
} Scratch;
static int overlap(const void*a,size_t n,const void*b,size_t m){uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;return x<=y?y-x<n:x-y<m;}
/* Validate the complete roster before cloning. Even cross-level aliasing
 * must be rejected; a per-world check alone cannot catch it. */
static int session_ok(const ZtMpSession*s){
    if(!s||!s->running||s->faulted||s->finished||s->ops.tick!=zt_mp_armed_coordinator_tick||!s->user||s->setup.humans<1||s->setup.humans>4||s->setup.bots>32||s->setup.deathmatch>1||s->ticks==UINT64_MAX)return 0;
    const ZtMpArmedDriver*d=s->user;
    if(!d->base.rom||d->base.len!=2097152||!d->base.hit||d->humans!=s->setup.humans||d->deathmatch!=s->setup.deathmatch)return 0;
    unsigned n=s->setup.humans+s->setup.bots;uint64_t all=0;const void*ptr[48+2*36];size_t size[48+2*36];unsigned np=0;
    for(unsigned l=0;l<48;l++){
        const ZtMpWorld*w=&s->worlds[l];if(!w->members)continue;
        if(!w->context||(w->members>>n)||(all&w->members))return 0;
        const ZtMpCombatWorld*v=w->context;
        if(!v->ram||v->ram[0x28fc]!=l||!v->life.initialized||v->life.snapshot.level!=l||v->life.snapshot.count>64)return 0;
        ptr[np]=v->ram;size[np++]=RAM;all|=w->members;
        for(unsigned i=0;i<n;i++)if((w->members&bit(i))&&s->level[i]!=l)return 0;
    }
    if(all!=(bit(n)-1))return 0;
    for(unsigned i=0;i<n;i++){
        const ZtMpCombatMember*m=s->actors[i];
        if(!m||!pose(m->ram,s->level[i])||m->alive>1)return 0;
        ptr[np]=m->ram;size[np++]=RAM;if(m->bank){ptr[np]=m->bank;size[np++]=sizeof *m->bank;}
    }
    for(unsigned i=0;i<np;i++)for(unsigned j=0;j<i;j++)if(overlap(ptr[i],size[i],ptr[j],size[j]))return 0;
    return 1;
}
ZtMpLifecycle*zt_mp_lifecycle_create(const ZtMpSession*s,unsigned delay){
    if(!session_ok(s)||s->ticks||!delay||delay>3600)return NULL;
    ZtMpLifecycle*t=calloc(1,sizeof *t);if(!t)return NULL;t->owner=s;t->count=s->setup.humans+s->setup.bots;t->delay=delay;
    for(unsigned i=0;i<t->count;i++){
        const ZtMpCombatMember*m=s->actors[i];ZtMpInventoryActor a;
        if(!m->alive||!living(m->ram)||word(m->ram,0xde2)||(!m->bank&&(!zt_mp_inventory_capture(m->ram,&a)||a.character>4))||word(m->ram,0x1030)>4){free(t);return NULL;}
        memcpy(t->seed[i],m->ram,RAM);if(m->bank){t->banked[i]=1;t->banks[i]=*m->bank;if(zt_native_sync(&t->banks[i],m->ram,RAM)){free(t);return NULL;}}
    }
    return t;
}
void zt_mp_lifecycle_free(ZtMpLifecycle*t){free(t);}
int zt_mp_lifecycle_spawn_stage(ZtMpLifecycle*t,ZtMpSpawnStage f){if(!t||t->last_tick)return 0;t->spawn_stage=f;return 1;}
uint64_t zt_mp_lifecycle_due(const ZtMpLifecycle*t,unsigned i){return t&&i<t->count?t->due[i]:0;}
int zt_mp_lifecycle_bot_needs_choice(const ZtMpLifecycle*t,unsigned id){
    if(!t||id<t->owner->setup.humans||id>=t->count||!t->owner->setup.deathmatch||!t->owner->setup.deathmatch_bot_random_respawn||t->owner->setup.character[4+id-t->owner->setup.humans]!=ZT_MP_RANDOM_CHARACTER||!t->due[id]||t->due[id]>t->owner->ticks+1||(t->accepted&bit(id)))return 0;
    const ZtMpCombatMember*m=t->owner->actors[id];return m&&!m->alive;
}
int zt_mp_lifecycle_choose(ZtMpLifecycle*t,unsigned id,const ZtMpCombatMember*seed){
    if(!t||id>=t->count||!t->owner->setup.deathmatch)return 0;
    if(id>=t->owner->setup.humans){if(!seed||!zt_mp_lifecycle_bot_needs_choice(t,id))return 0;}
    else if(!t->owner->setup.deathmatch_character_select||!t->due[id]||t->due[id]>t->owner->ticks)return 0;
    const ZtMpCombatMember *old=t->owner->actors[id];if(!old||old->alive)return 0;
    if(seed){if(!seed->alive||!seed->ram||!living(seed->ram)||word(seed->ram,0xde2)||word(seed->ram,0x1030)>=5||t->banked[id]!=(seed->bank!=NULL))return 0;
        if(seed->bank){struct zt_native_bank b=*seed->bank;if(zt_native_sync(&b,seed->ram,RAM))return 0;t->banks[id]=b;}
        memcpy(t->seed[id],seed->ram,RAM);memset(t->seed[id]+0x28ec,1,5);
    }
    t->accepted|=bit(id);return 1;
}
static int occupied(const Scratch*x,unsigned level,unsigned floor,unsigned c,unsigned id){
    const ZtMpCombatWorld*w=&x->worlds[level];
    for(unsigned i=0;i<36;i++)if(i!=id&&(x->s.worlds[level].members&bit(i))&&x->members[i].alive){const uint8_t*r=x->members[i].ram;if(r[0x1029]==floor&&cell(r)==c)return 1;}
    for(unsigned i=0;i<w->life.snapshot.count;i++){
        unsigned j=w->life.snapshot.order[i];if(j>=64)return 1;const uint8_t*r=w->life.snapshot.record[j];
        if(r[50]==floor&&word(r,32)<8192&&word(r,34)<8192&&(word(r,32)>>8)+32*(word(r,34)>>8)==c)return 2;
    }return 0;
}
static int spawn(const ZtMpLifecycle*t,Scratch*x,unsigned id){
    ZtMpCombatMember*m=&x->members[id];unsigned level=x->s.level[id],floor=m->ram[0x1029];const uint8_t*w=x->worlds[level].ram,*seed=t->seed[id];
    unsigned preferred=seed[0x28fc]==level&&seed[0x1029]==floor?cell(seed):cell(m->ram),best,grid=GRID+1024*floor;
    uint8_t used[1024];
    for(unsigned c=0;c<1024;c++)used[c]=(uint8_t)occupied(x,level,floor,c,id);
    const ZtMpArmedDriver*d=x->s.user;
    if(!zt_mp_spawn_native(w,d->base.rom,d->base.len,floor,used,preferred,x->s.setup.deathmatch,seed[0x28fc]==level&&seed[0x1029]==floor,&best))return 0;
    memcpy(m->ram,seed,RAM);m->ram[0x28fc]=(uint8_t)level;put(m->ram,0x1028,floor);
    put(m->ram,0xdec,256*(best%32)+128);put(m->ram,0xdee,256*(best/32)+128);
    lng(m->ram,0x1024,BUS+grid);lng(m->ram,0xe12,BUS+grid+best);lng(m->ram,0xe16,BUS+grid+best);
    m->ram[0x2e]=m->ram[0x32]=0;static const unsigned reset[]={0xdf0,0xdf2,0xe1a,0xe1c,0xe20,0xe24,0xe26,0xe28,0xe2a,0xe2c,0xe2e,0xe30,0xe32,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e,0x1170,0x1072};
    for(unsigned i=0;i<sizeof reset/sizeof *reset;i++)put(m->ram,reset[i],0);
    if(m->bank)*m->bank=t->banks[id];
    if(x->s.setup.deathmatch)memset(m->ram+0x28ec,1,5);
    m->alive=1;return 1;
}
/* Original $1E0FA..$1E128: one completion reminder clock per shared
 * world, with native $1E0C2 queue capacity for each living participant.
 * Delivery is a local multiplayer policy: no device or global queue writes.
 * Validate every destination before publishing any change. */
static int objective_message(uint8_t *world,uint64_t members,ZtMpCombatMember roster[ZT_MP_ACTORS],unsigned message){
    if(!world||!roster||!members||members>>ZT_MP_ACTORS)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&bit(i)){
        ZtMpCombatMember *m=&roster[i];
        if(!m->ram||m->alive>1||m->ram==world||m->ram[0x28fc]!=world[0x28fc])return 0;
        if(m->alive&&word(m->ram,0x90e)>16)return 0;
    }
    if(message)for(unsigned i=0;i<ZT_MP_ACTORS;i++)if((members&bit(i))&&roster[i].alive){
        uint8_t *r=roster[i].ram;unsigned n=word(r,0x90e);
        if(n<16){lng(r,0x8ce +4*n,message);put(r,0x90e,n+1);}
    }
    return 1;
}
int zt_mp_objective_reminder_scratch(uint8_t *world,uint64_t members,ZtMpCombatMember roster[ZT_MP_ACTORS]){
    if(!world)return 0;
    unsigned timer=word(world,0x272c),next=timer,message=0;
    if(timer==105){next=104;message=0x1e7ea;}
    else if(timer==1){next=225;message=0x1e64c;}
    else if(timer)next=timer-1;
    if(!objective_message(world,members,roster,message))return 0;
    put(world,0x272c,next);return 1;
}
/* $57EAC/$57EB8 enqueue the initial completion notice. The world owns
 * the objective latch; the host routes the notice to private text queues
 * when the shared actor stage first raises that latch. */
int zt_mp_objective_complete_scratch(uint8_t *world,uint64_t members,ZtMpCombatMember roster[ZT_MP_ACTORS],unsigned before){
    if(!world)return 0;
    return objective_message(world,members,roster,!before&&word(world,0x272c)==225?0x1e7b8:0);
}
/* Native $23C2: phase and per-level animated texture descriptors. The
 * caller owns a private transaction; reject malformed records before commit. */
int zt_mp_world_phase_scratch(uint8_t *r){
    if(!r)return 0;
    put(r,0xeb6,word(r,0xeb6)+1);
    return zt_r209_texture_apply(r)==0;
}
/* $13182 uses private equipment state and the authoritative world phase. */
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
/* Run the original $1A40 preamble and $1CBC on disposable state. A
 * synthetic field advances only the native wait word at $1A38. Stop before
 * any mode-specific audio, inventory, region or roster operations. */
typedef struct { ZtMpFadePlan plan; unsigned words, control; } FadeCapture;
static void fade_write(ZTCpu *c,uint32_t a,uint32_t v,unsigned n){
    FadeCapture *f=c->user;
    if(n!=2){FAULT(c,c->last_pc,a);return;}
    if(a==0xc00004u&&v==0xc000u&&!f->control&&f->words==0&&f->plan.count<ZT_MP_FADE_MAX_FIELDS){f->control=1;return;}
    if(a==0xc00006u&&v==0&&f->control==1){f->control=2;return;}
    if(a==0xc00000u||a==0xc00002u){
        if(f->control!=2||f->words>=64||a!=(0xc00000u+2*(f->words&1u))){FAULT(c,c->last_pc,a);return;}
        ZtMpFadeFrame *frame=&f->plan.frame[f->plan.count];
        frame->field=(uint16_t)f->plan.fields;frame->colors[f->words++]=(uint16_t)v;
        if(f->words==64){f->plan.count++;f->words=0;f->control=0;}
        return;
    }
    FAULT(c,c->last_pc,a);
}
static void fade_boundary(ZTCpu *c){
    FadeCapture *f=c->user;
    if(c->last_pc==0x1a38u){
        if(f->control||f->words||++f->plan.fields>ZT_MP_FADE_MAX_FIELDS){FAULT(c,c->last_pc,0x448);return;}
        put(c->ram,0,word(c->ram,0)+1);
    }else if(c->last_pc==0x1a5au||c->last_pc==0x1ac4u||c->last_pc==0x1ad6u){
        f->plan.branch=(ZtMpTransitionBranch)c->last_pc;FAULT(c,c->last_pc,0x448);
    }
}
int zt_mp_transition_capture(const uint8_t *ram,const uint8_t *rom,unsigned len,uint16_t request,ZtMpFadePlan *out){
    if(!ram||!rom||len!=2097152u||!request||!out||!module_dispatch)return 0;
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,ram,RAM);put(s,0x2722,request);
    FadeCapture f={0};ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=len;c.a[6]=0xff8000;c.a[7]=0xffef00;
    c.irq_at=INT64_MAX;c.step_limit=1000000;c.user=&f;c.io_write=fade_write;c.raster_hook=fade_boundary;
    module_dispatch(&c,0x1a40,0);
    int ok=c.fault&&c.fault_info==0x448&&f.plan.branch==(ZtMpTransitionBranch)c.fault_pc&&f.plan.branch!=ZT_MP_TRANSITION_NONE&&
        !f.control&&!f.words&&f.plan.count&&word(s,0x2722)==0&&word(s,0x7f6)==2;
    if(ok)*out=f.plan;
    free(s);return ok;
}

/* $57F98..$5802A serializes the original five physical slots. Stop before
 * $5802E, which encodes a password, advances the objective and recounts.
 * Expanded inventory must be preserved separately by the future loader. */
static void campaign_inventory_boundary(ZTCpu *c){
    if(c->last_pc==0x5802eu)FAULT(c,c->last_pc,0x449);
}
static void campaign_checkpoint_boundary(ZTCpu *c){
    if(c->last_pc==0x58048u)FAULT(c,c->last_pc,0x450);
}
static int campaign_capture(const uint8_t *ram,const uint8_t *rom,unsigned len,ZtMpCampaignInventory *out,ZtMpCampaignCheckpoint *checkpoint){
    if(!ram||!rom||len!=2097152u||!out||!module_dispatch||word(ram,0xde4)>100)return 0;
    for(unsigned i=0;i<5;i++){
        unsigned kind=word(ram,0x1036+4*i),amount=word(ram,0x1038+4*i);
        if(kind>14||amount>32767)return 0;
        if(kind&&(!word(rom,0x11240+2*kind)||amount>word(rom,0x11240+2*kind)))return 0;
    }
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,ram,RAM);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff2732;
    c.irq_at=INT64_MAX;c.step_limit=20000;c.raster_hook=checkpoint?campaign_checkpoint_boundary:campaign_inventory_boundary;
    module_dispatch(&c,0x57f98u,0);
    int ok=c.fault&&c.fault_pc==(checkpoint?0x58048u:0x5802eu)&&c.fault_info==(checkpoint?0x450u:0x449u)&&c.a[7]==0xffef00u;
    if(ok){ZtMpCampaignInventory result;memcpy(result.kinds,s+0x28f1,5);memcpy(result.quantities,s+0x28f6,5);result.health=s[0x28fb];*out=result;if(checkpoint){memcpy(checkpoint->checkpoint,s+0x2732,9);checkpoint->completed_level=s[0x28fc];}}
    free(s);return ok;
}

int zt_mp_campaign_inventory_capture(const uint8_t *ram,const uint8_t *rom,unsigned len,ZtMpCampaignInventory *out){
    return campaign_capture(ram,rom,len,out,NULL);
}
int zt_mp_campaign_checkpoint_capture(const uint8_t *ram,const uint8_t *rom,unsigned len,ZtMpCampaignCheckpoint *out){
    if(!ram||!rom||len!=2097152u||!out||word(ram,0x271c)>2)return 0;
    /* Retail $586B4 loops 56 times over a 54-byte permutation. The
     * following MOVEM opcode bytes $48,$A7 are read as the last two bit
     * destinations. The native spill is within disposable guest RAM.
     * Accept that exact retail form, as well as the synthetic 56-entry
     * permutation used by the existing independent encoder fixtures. */
    unsigned retail=rom[0x5862a + 54]==0x48&&rom[0x5862a + 55]==0xa7;
    unsigned count=retail?54:56;uint64_t seen=0;
    for(unsigned i=0;i<count;i++){
        unsigned j=rom[0x5862a + i];if(j>=count||(seen&(UINT64_C(1)<<j)))return 0;
        seen|=UINT64_C(1)<<j;
    }
    ZtMpCampaignCheckpoint result={0};
    if(!campaign_capture(ram,rom,len,&result.inventory,&result))return 0;
    *out=result;return 1;
}

/* $1A9C..$1AB8 increments the region unless the next region is 3.
 * The checkpoint retains quantized values; $E78 replaces loader slots
 * and quantities with the original item-ID low bytes and quantity high bytes. */
int zt_mp_campaign_region_plan(const uint8_t *ram,const uint8_t *rom,unsigned len,ZtMpCampaignRegionPlan *out){
    if(!ram||!rom||!out||len!=2097152u||word(ram,0x6dc)!=0||word(ram,0x271c)>2)return 0;
    ZtMpCampaignRegionPlan plan={0};
    if(!zt_mp_campaign_checkpoint_capture(ram,rom,len,&plan.checkpoint))return 0;
    unsigned region=word(ram,0x271c);
    if(region==2){plan.next_region=2;plan.entry_pc=0x976;*out=plan;return 1;}
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,ram,RAM);
    put(s,0x271c,region+1);s[0x28fc]=(uint8_t)((region+1)*16);s[0x28fb]=s[0xde5];
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=len;c.a[6]=0xff8000;c.a[7]=0xffef00;
    c.irq_at=INT64_MAX;c.step_limit=64;
    module_dispatch(&c,0xe78,0);
    int ok=!c.fault&&c.a[7]==0xffef04u;
    if(ok){plan.next_region=(uint16_t)(region+1);plan.entry_pc=0x102c;plan.loader_valid=1;
        memcpy(plan.loader_bytes,s+0x28f1,12);*out=plan;}
    free(s);return ok;
}

/* The animated list is length-prefixed (length includes its own word),
 * with a zero word terminator. Bound it to the native list buffer before
 * executing the original DBF loops; do not let malformed lengths wrap RAM. */
static void region_prefix_boundary(ZTCpu *c){
    if(c->last_pc==0x1136u)FAULT(c,c->last_pc,0x452);
}
static void region_metadata_boundary(ZTCpu *c){
    if(c->last_pc==0x1154u)FAULT(c,c->last_pc,0x453);
}
static int region_load_stage(const uint8_t *ram,const uint8_t *rom,unsigned len,const ZtMpCampaignRegionPlan *plan,uint8_t *out_ram,int metadata){
    if(!ram||!rom||!plan||!out_ram||len!=2097152u||!module_dispatch||
       overlap(out_ram,RAM,ram,RAM)||overlap(out_ram,RAM,rom,len)||overlap(out_ram,RAM,plan,sizeof *plan))return 0;
    if(word(ram,0x6dc)!=0||word(ram,0x271c)>1||plan->loader_valid!=1||
       plan->entry_pc!=0x102c||plan->next_region!=word(ram,0x271c)+1||
       plan->loader_bytes[11]!=16*plan->next_region||plan->loader_bytes[10]>100)return 0;
    for(unsigned i=0;i<5;i++)if(plan->loader_bytes[i]>14)return 0;
    unsigned src=plan->next_region==1?0x160424u:0x16602cu;
    unsigned p=src+22800u,dest=0xbcd6u;
    for(;;){
        if(p>len-2||dest>0xccd4u)return 0;
        unsigned n=word(rom,p);
        if(!n){p+=2;dest+=2;break;}
        if(n<6||(n&1u)||n>len-p||n>0xccd4u-dest)return 0;
        p+=n;dest+=n;
    }
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,ram,RAM);
    memcpy(s+0x28f1,plan->loader_bytes,12);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=len;c.a[6]=0xff8000;c.a[7]=0xffef00;
    c.irq_at=INT64_MAX;c.step_limit=metadata?500000:100000;c.raster_hook=metadata?region_metadata_boundary:region_prefix_boundary;
    module_dispatch(&c,0x102c,0);
    int ok=c.fault&&c.fault_pc==(metadata?0x1154u:0x1136u)&&c.fault_info==(metadata?0x453u:0x452u)&&c.a[7]==0xffef00u&&
        word(s,0x271c)==plan->next_region&&word(s,0x1028)==0;
    if(metadata)ok=ok&&c.a[0]==BUS+0x62c6u&&(c.d[7]&0xffffu)==0xffffu&&c.a[1]>BUS+0x7bc6u&&c.a[1]<=BUS+0x7cc6u;
    else ok=ok&&c.a[0]==p&&c.a[1]==BUS+dest;
    if(ok)memcpy(out_ram,s,RAM);
    free(s);return ok;
}

int zt_mp_campaign_region_load_prefix(const uint8_t *ram,const uint8_t *rom,unsigned len,const ZtMpCampaignRegionPlan *plan,uint8_t *out_ram){
    return region_load_stage(ram,rom,len,plan,out_ram,0);
}
/* Execute the original reverse tile lookup loop in sequence, before $1154. */
int zt_mp_campaign_region_load_metadata(const uint8_t *ram,const uint8_t *rom,unsigned len,const ZtMpCampaignRegionPlan *plan,uint8_t *out_ram){
    return region_load_stage(ram,rom,len,plan,out_ram,1);
}

extern int zt_r424_equipment_scope(ZTCpu *,struct zt_native_bank *,unsigned,void (*)(ZTCpu *,uint32_t,uint32_t)) __attribute__((weak));
static uint32_t equipment_read(ZTCpu*c,uint32_t a,unsigned n){(void)n;if(a>=0xc00000u&&a<=0xc00007u)return 0;FAULT(c,c->last_pc,a);return 0;}
static void equipment_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)v;(void)n;if(a>=0xc00000u&&a<=0xc00007u)return;FAULT(c,c->last_pc,a);}
int zt_mp_equipment_tick(ZtMpCombatMember*m,const uint8_t*rom,size_t len,unsigned phase,unsigned flags){
    if(!m||!m->ram||!rom||len!=2097152)return 0;
    if(!m->alive||word(m->ram,0xde2))return 1;
    uint8_t *r=m->ram;const unsigned kinds[]={9,6,1};unsigned active=0;
    for(unsigned i=0;i<3;i++)if(word(r,0x105eu+2*i)<0x8000u){
        unsigned p=word(r,0x105eu+2*i),owned=0;active=1;
        if(m->bank){for(unsigned j=0;j<15;j++)if(m->bank->bank.items[j].kind==kinds[i]&&m->bank->bank.items[j].amount)owned=1;}
        else if(p<5&&word(r,0x1036+4*p)==kinds[i]&&word(r,0x1038+4*p))owned=1;
        if(!owned)return 0;
    }
    if(!active)return 1;
    if(!module_dispatch||!zt_r424_equipment_scope)return 1; /* historical fixtures */
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,r,RAM);
    struct zt_native_bank bank;if(m->bank){bank=*m->bank;if(zt_native_sync(&bank,s,RAM)){free(s);return 0;}}
    put(s,2,0);put(s,0xeb6,phase);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=equipment_read;c.io_write=equipment_write;
    if(zt_r424_equipment_scope(&c,m->bank?&bank:NULL,!!(flags&ZT_MP_CHEAT_ITEMS),module_dispatch)){
        fprintf(stderr,"MP equipment fault pc=%x info=%x sp=%x\n",c.fault_pc,c.fault_info,c.a[7]);free(s);return 0;
    }
    memcpy(r+0x1036,s+0x1036,0x1072-0x1036);memcpy(r+0xeaa,s+0xeaa,0xeb6-0xeaa);memcpy(r+0x1096,s+0x1096,4);memcpy(r+0x2728,s+0x2728,2);
    if(m->bank)*m->bank=bank;
    free(s);return 1;
}
extern int zt_r425_toggle_scope(ZTCpu *,struct zt_native_bank *,unsigned) __attribute__((weak));
/* Host equipment key actions use the same helper as the SP loop head.
 * VDP writes are disposable: rendering calls original environment setup. */
int zt_mp_equipment_toggle(ZtMpCombatMember *m,const uint8_t *rom,size_t len,unsigned flags){
    flags&=ZT_MP_CMD_EQUIPMENT;
    if(!flags)return 1;
    if(!m||!m->ram||!rom||len!=2097152||!zt_r425_toggle_scope)return 0;
    if(!m->alive||word(m->ram,0xde2))return 1;
    uint8_t *s=malloc(RAM);if(!s)return 0;memcpy(s,m->ram,RAM);
    struct zt_native_bank bank;if(m->bank){bank=*m->bank;if(zt_native_sync(&bank,s,RAM)){free(s);return 0;}}
    put(s,2,0);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=equipment_read;c.io_write=equipment_write;
    const unsigned kinds[]={6,9,1,0};
    for(unsigned i=0;i<4;i++)if(flags&(4096u<<i)){
        unsigned kind=kinds[i];if(i==3){unsigned slot=s[0x104a];kind=slot<5?word(s,0x1036+4*slot):0;}
        if(zt_r425_toggle_scope(&c,m->bank?&bank:NULL,kind)<0){fprintf(stderr,"MP equipment toggle fault kind=%u pc=%x info=%x\n",kind,c.fault_pc,c.fault_info);free(s);return 0;}
    }
    memcpy(m->ram+0x1036,s+0x1036,0x1072-0x1036);memcpy(m->ram+0xeaa,s+0xeaa,0xeb6-0xeaa);memcpy(m->ram+0x1096,s+0x1096,4);memcpy(m->ram+0x2728,s+0x2728,2);
    if(m->bank)*m->bank=bank;
    free(s);return 1;
}
/* Propagate the committed native priority calls to each listener's private
 * radio state, in the same order as the audible journal. A remote shot
 * must not leave stale speech active when it interrupts a local message. */
static void radio_priority(Scratch *x,unsigned level){
    ZtMpCombatWorld *w=&x->worlds[level];const ZtMpCombatResult *r=&w->result;
    uint64_t members=x->s.worlds[level].members;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if((members&bit(i))&&w->radio_voice[i].valid){
        uint8_t *ram=x->members[i].ram;unsigned hold=0,preempt=0;
        for(unsigned j=0;j<r->behavior.attack_count;j++)if((r->listeners[j]&bit(i))&&r->behavior.attack[j].sound&&r->behavior.attack[j].sound_preempt){preempt=1;hold=r->behavior.attack[j].sound_hold;}
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if(r->weapon_listeners[j]&bit(i)){
            const ZtMpWeaponEvent *e=&r->weapons[j];
            for(unsigned k=0;k<e->sound_count;k++)if(e->sounds[k]&&e->sound_preempt[k]){preempt=1;hold=e->sound_hold[k];}
            e=&r->kicks[j];for(unsigned k=0;k<e->sound_count;k++)if(e->sounds[k]&&e->sound_preempt[k]){preempt=1;hold=e->sound_hold[k];}
        }
        if(preempt){put(ram,0x2716,0);put(ram,0x2718,hold);}
    }
}
int zt_mp_lifecycle_tick(ZtMpLifecycle*t,ZtMpSession*s,const ZtMpCommand commands[36],uint64_t*out){
    if(!t||!commands||!out||t->owner!=s||!session_ok(s)||t->last_tick!=s->ticks||t->count!=s->setup.humans+s->setup.bots)return 0;
    Scratch*x=malloc(sizeof *x);if(!x)return 0;x->s=*s;uint64_t due[36],respawn=0;memcpy(due,t->due,sizeof due);
    for(unsigned i=0;i<t->count;i++){
        ZtMpCombatMember*m=s->actors[i];if(t->banked[i]!=(m->bank!=NULL)){free(x);return 0;}
        x->members[i]=*m;x->members[i].ram=x->ram[i];memcpy(x->ram[i],m->ram,RAM);if(m->bank){x->banks[i]=*m->bank;x->members[i].bank=&x->banks[i];}x->s.actors[i]=&x->members[i];
    }
    for(unsigned l=0;l<48;l++)if(s->worlds[l].members){ZtMpCombatWorld*w=s->worlds[l].context;x->worlds[l]=*w;x->worlds[l].ram=x->ram[36+l];memcpy(x->ram[36+l],w->ram,RAM);x->s.worlds[l].context=&x->worlds[l];}
    const ZtMpArmedDriver *driver=s->user;
    for(unsigned i=0;i<t->count;i++)if(!zt_mp_equipment_toggle(&x->members[i],driver->base.rom,driver->base.len,commands[i].flags)){free(x);return 0;}
    /* Native $1442 recounts before $1464 schedules reminders.
     * A newly completed objective must enter the radio queue before display. */
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members){
        ZtMpCombatWorld *w=&x->worlds[l];unsigned before=word(w->ram,0x272c);
        if(!zt_mp_objective_periodic_scratch(w->ram,&w->life)||!zt_mp_objective_complete_scratch(w->ram,x->s.worlds[l].members,x->members,before)){free(x);return 0;}
    }
    /* Native $1464 first schedules shared objective reminders, then
     * processes each participant's private display queue. */
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members){
        ZtMpCombatWorld *w=&x->worlds[l];
        if(!zt_mp_objective_reminder_scratch(w->ram,x->s.worlds[l].members,x->members)){free(x);return 0;}
    }
    /* $1464 calls the radio display before player input. Advance only
     * on the same scratch/commit boundary as gameplay. */
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members)memset(x->worlds[l].radio_voice,0,sizeof x->worlds[l].radio_voice);
    for(unsigned i=0;i<t->count;i++)if(x->members[i].alive){ZtMpCombatWorld *w=&x->worlds[x->s.level[i]];if(!zt_mp_radio_tick_voice(x->members[i].ram,driver->base.rom,driver->base.len,w->radio_tiles[i],&w->radio_valid[i],&w->radio_voice[i])){fprintf(stderr,"MP radio stage rejected: member=%u tick=%llu queue=%u timer=%u\n",i,(unsigned long long)s->ticks+1,word(x->members[i].ram,0x90e),word(x->members[i].ram,0x910));free(x);return 0;}}
    /* Native radio ($1464) precedes texture clock ($1642). */
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members&&!zt_mp_world_phase_scratch(x->worlds[l].ram)){free(x);return 0;}
    /* Carry discovery into the native frame position on scratch only. */
    ZtMpArmedDriver staged=*driver;staged.spawn_stage=t->spawn_stage;x->s.user=&staged;
    if(!zt_mp_armed_session_tick(&x->s,commands)){free(x);return 0;}
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members)radio_priority(x,l);
    /* Actor/weapon objective completion occurs after the current radio
     * display stage. Queue the initial notice for the next frame. */
    for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members&&!zt_mp_objective_complete_scratch(x->worlds[l].ram,x->s.worlds[l].members,x->members,x->worlds[l].result.objective_before_actor)){free(x);return 0;}
    /* $16EC follows doors, before commit or respawn. */
    for(unsigned i=0;i<t->count;i++){ZtMpCombatWorld *w=&x->worlds[x->s.level[i]];if(!zt_mp_equipment_tick(&x->members[i],driver->base.rom,driver->base.len,word(w->ram,0xeb6),commands[i].flags)){free(x);return 0;}}
    /* Native $1728 follows the completed frame. Record pending state once
     * per co-op world; $1A40 is not called and guest RAM is not changed. */
    if(!s->setup.deathmatch)for(unsigned l=0;l<48;l++)if(x->s.worlds[l].members){
        ZtMpCombatWorld *w=&x->worlds[l];const ZtMpActorBehaviorEffects *e=&w->result.behavior;
        w->pending_transition=zt_mp_transition_actor_tail(w->pending_transition,e->transition_timer_writes,e->transition_timer,(uint16_t)word(w->ram,0x6dc));
    }
    if(s->setup.deathmatch)for(unsigned i=0;i<t->count;i++){
        if(x->members[i].alive){due[i]=0;continue;}
        if(!due[i]){if(UINT64_MAX-x->s.ticks<t->delay){free(x);return 0;}due[i]=x->s.ticks+t->delay;}
        if(!x->s.finished&&due[i]<=x->s.ticks&&(!s->setup.deathmatch_character_select||i>=s->setup.humans||(t->accepted&bit(i)))&&spawn(t,x,i)){due[i]=0;respawn|=bit(i);x->worlds[x->s.level[i]].radio_valid[i]=0;x->worlds[x->s.level[i]].radio_voice[i]=(ZtMpRadioVoice){0};}
    }
    for(unsigned i=0;i<t->count;i++){ZtMpCombatMember*m=s->actors[i];memcpy(m->ram,x->members[i].ram,RAM);if(m->bank)*m->bank=x->banks[i];m->alive=x->members[i].alive;}
    for(unsigned l=0;l<48;l++)if(s->worlds[l].members){ZtMpCombatWorld*w=s->worlds[l].context;uint8_t*r=w->ram;*w=x->worlds[l];w->ram=r;memcpy(r,x->worlds[l].ram,RAM);s->worlds[l].ticks=x->s.worlds[l].ticks;}
    memcpy(s->score,x->s.score,sizeof s->score);s->ticks=x->s.ticks;s->finished=x->s.finished;memcpy(t->due,due,sizeof due);t->last_tick=s->ticks;t->accepted&=~respawn;*out=respawn;free(x);return 1;
}
