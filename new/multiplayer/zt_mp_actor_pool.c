#include "zt_mp_actor_pool.h"
#include "zt_mp_transition.h"
#include "../../src/native_m68k_rt_r158.h"
#include "../../src/native_preferences_r319.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define POOL 0x11e8u
#define COUNT 0x24e8u
#define HEAD 0x24eau
#define BUS 0xff0000u
static unsigned word(const uint8_t *p){return (unsigned)p[0]*256u+p[1];}
static uint32_t lng(const uint8_t *p){return (uint32_t)word(p)*65536u+word(p+2);}
static void w(uint8_t *p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static void l(uint8_t *p,uint32_t v){w(p,v>>16);w(p+2,v);}
static unsigned offset(unsigned i){return POOL+i*ZT_MP_NATIVE_RECORD;}
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
/* The allocator searches nonzero status words, not the linked list. Require
 * both views to agree before running the bounded equivalent of its loop. */
static int capture(const uint8_t *r,ZtMpActorSnapshot *s){
    if(!zt_mp_actor_snapshot(r,s))return 0;
    for(unsigned i=0;i<64;i++)if((word(r+offset(i)+4)!=0)!=((s->occupied&bit(i))!=0))return 0;
    return 1;
}
int zt_mp_pool_refresh(const uint8_t *r,ZtMpActorLife *life){
    ZtMpActorSnapshot s;
    return r&&life&&capture(r,&s)&&zt_mp_life_update(life,&s);
}
static int matches(const uint8_t *r,const ZtMpActorLife *life){
    ZtMpActorSnapshot s;
    if(!r||!life||!life->initialized||!capture(r,&s)||s.level!=life->snapshot.level||s.count!=life->snapshot.count||s.occupied!=life->snapshot.occupied)return 0;
    for(unsigned i=0;i<s.count;i++){
        unsigned k=s.order[i];
        if(k!=life->snapshot.order[i]||!life->generation[k]||memcmp(s.record[k],life->snapshot.record[k],ZT_MP_NATIVE_RECORD))return 0;
    }
    return 1;
}
static int commit(uint8_t *r,uint8_t *scratch,ZtMpActorLife *life){
    ZtMpActorLife next=*life;
    if(!zt_mp_pool_refresh(scratch,&next))return 0;
    memcpy(r+POOL,scratch+POOL,HEAD+4-POOL);*life=next;return 1;
}
int zt_mp_pool_allocate(uint8_t *r,ZtMpActorLife *life,unsigned *slot,uint64_t *gen){
    if(!slot||!gen||!matches(r,life))return -1;
    if(life->snapshot.count==64)return 0;
    unsigned i=0;while(i<64&&(life->snapshot.occupied&bit(i)))i++;
    if(i==64||life->generation[i]==UINT64_MAX)return -1;
    uint8_t *s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);
    uint8_t *p=s+offset(i);uint8_t *link=i?s+offset(i-1):s+HEAD;
    l(p,lng(link));l(link,BUS+offset(i));w(s+COUNT,life->snapshot.count+1);
    l(p+10,0x13298);l(p+14,0x13298);l(p+18,0x13298);l(p+22,0x13526);l(p+26,0x13298);
    p[48]=0;p[31]=0;p[50]=s[0x1029];p[62]=(uint8_t)(i+1);w(p+4,1);
    int ok=commit(r,s,life);free(s);if(!ok)return -1;
    *slot=i;*gen=life->generation[i];return 1;
}
int zt_mp_pool_remove(uint8_t *r,ZtMpActorLife *life,unsigned level,unsigned slot,uint64_t gen){
    if(!matches(r,life)||!zt_mp_life_matches(life,level,slot,gen))return -1;
    unsigned i=0;while(i<life->snapshot.count&&life->snapshot.order[i]!=slot)i++;
    if(i==life->snapshot.count)return -1;
    uint8_t *s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);
    uint8_t *p=s+offset(slot);uint8_t *link=i?s+offset(life->snapshot.order[i-1]):s+HEAD;
    l(link,lng(p));l(p,0);w(p+4,0);w(s+COUNT,life->snapshot.count-1);
    int ok=commit(r,s,life);free(s);return ok?1:-1;
}
static int packet_ok(const ZtMpHitPacket *p){return p&&p->mode<=ZT_MP_HIT_MARKED&&p->id<=255;}
int zt_mp_hit_decode(const uint8_t *b,size_t len,ZtMpHitPacket *out){
    if(!b||!out||len!=8||(b[0]!=6&&b[0]!=7&&b[0]!=26))return 0;
    *out=(ZtMpHitPacket){b[0]==26?ZT_MP_HIT_FIRE:b[0]==7?ZT_MP_HIT_MARKED:ZT_MP_HIT_ORDINARY,b[1],(uint16_t)word(b+2),(uint16_t)word(b+4),(uint16_t)word(b+6)};return 1;
}
int zt_mp_hit_encode(const ZtMpHitPacket *p,uint8_t *b,size_t len){
    if(!packet_ok(p)||!b||len!=8)return 0;
    b[0]=(uint8_t)(p->mode==ZT_MP_HIT_FIRE?26:p->mode==ZT_MP_HIT_MARKED?7:6);b[1]=(uint8_t)p->id;w(b+2,p->dx);w(b+4,p->dy);w(b+6,p->magnitude);return 1;
}
int zt_mp_hit_resolve(const ZtMpActorLife *life,unsigned level,const ZtMpHitPacket *p,ZtMpHitTarget *out){
    if(!packet_ok(p)||!p->id||!out||!life||!life->initialized||life->snapshot.level!=level||level>=ZT_MP_LEVELS||life->snapshot.count>64)return -1;
    uint64_t seen=0;ZtMpHitTarget next={0};int found=0;
    for(unsigned i=0;i<life->snapshot.count;i++){
        unsigned k=life->snapshot.order[i];if(k>=64||(seen&bit(k))||!zt_mp_life_matches(life,level,k,life->generation[k]))return -1;
        seen|=bit(k);const uint8_t *r=life->snapshot.record[k];
        if(!found&&!(word(r+4)&0x20u)&&r[62]==p->id){next=(ZtMpHitTarget){level,k,life->generation[k],lng(r+10)};found=1;}
    }
    if(seen!=life->snapshot.occupied)return -1;
    if(found)*out=next;
    return found;
}
int zt_mp_hit_target_current(const ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t){
    ZtMpHitTarget now;
    return t&&zt_mp_hit_resolve(life,t->level,p,&now)==1&&now.slot==t->slot&&now.generation==t->generation&&now.callback==t->callback;
}
int zt_mp_hit_from_sender(unsigned id,unsigned fire_flag,unsigned marked_flag,uint16_t dx,uint16_t dy,uint16_t magnitude,ZtMpHitPacket *out){
    if(!out||id>255||fire_flag>255||marked_flag>255)return 0;
    *out=(ZtMpHitPacket){fire_flag?ZT_MP_HIT_FIRE:marked_flag?ZT_MP_HIT_MARKED:ZT_MP_HIT_ORDINARY,id,dx,dy,magnitude};return 1;
}
typedef struct { ZtMpNativeLinkHit hit; void *user; unsigned mode; } LinkDelivery;
static int deliver(void *u,uint8_t *r,const uint8_t *rom,size_t len,unsigned fire,uint16_t mag,uint16_t dx,uint16_t dy){
    LinkDelivery *d=u;
    if(fire!=(d->mode==ZT_MP_HIT_FIRE))return -1;
    return d->hit(d->user,r,rom,len,d->mode,mag,dx,dy);
}
int zt_mp_hit_player(uint8_t *r,struct zt_native_bank *bank,unsigned level,const ZtMpHitPacket *p,const uint8_t *rom,size_t len,ZtMpNativeLinkHit hit,void *user){
    if(!packet_ok(p)||p->id||!hit)return -1;
    LinkDelivery d={hit,user,p->mode};
    return zt_mp_native_hit(r,bank,level,p->mode==ZT_MP_HIT_FIRE,p->magnitude,p->dx,p->dy,rom,len,deliver,&d);
}

/* Word NEG, EXT.L, LSL.L #8, optional DIVS.W (overflow retains dividend).
 * Only the low word survives the subsequent MULS.W. Avoid implementation-
 * defined signed narrowing and signed shift for native negative values. */
static int32_t signed_word(unsigned x){x&=65535u;return x&32768u?(int32_t)x-65536:(int32_t)x;}
static int32_t hit_axis(unsigned direction,int32_t divisor,unsigned strength,unsigned shift){
    int32_t n=signed_word(0u-direction)*256;
    if(divisor){int32_t q=n/divisor;if(q>=-32768&&q<=32767)n=q;}
    int32_t product=signed_word((unsigned)n)*(int32_t)(strength>>shift);
    /* Native ASR.L #8 rounds toward negative infinity. */
    return product>=0?product/256:-((-product+255)/256);
}
int zt_mp_hit_npc_local(uint8_t *r,ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t){
    if(!matches(r,life)||!zt_mp_hit_target_current(life,p,t)||r[0x26f0])return -1;
    unsigned reaction=0,health=0,active=0;
    switch(t->callback){
    case 0x13298: return 1; /* original RTS */
    case 0x1570c: health=1;reaction=1;break;
    case 0x187c8:case 0x18b12:active=1;break;
    case 0x1afc6:active=2;break;
    case 0x18832:case 0x18b7c:case 0x1a1cc:case 0x1b030:
    case 0x1b890:case 0x1b9bc:reaction=1;break;
    case 0x1901c:case 0x194fc:case 0x19a04:case 0x1a8c8:break;
    default:return 0; /* unverified external side effects, no partial commit */
    }
    uint8_t next[ZT_MP_NATIVE_RECORD];memcpy(next,r+offset(t->slot),sizeof next);
    w(next+42,0);w(next+44,0);
    if(active){next[52]=(uint8_t)(active==1?2:10);next[53]=(uint8_t)(active==1?0:10);}
    unsigned strength=(uint16_t)(1024u-p->magnitude);
    if(!(strength&32768u)){
        int32_t divisor=signed_word((uint16_t)(zt_mp_native_distance((uint16_t)(0u-p->dx),(uint16_t)(0u-p->dy))+1u));
        if(active){
            unsigned old=word(next+54);
            if(old&32768u){if(active==2)return 0; /* neighboring actors/sound */}
            else{
                unsigned after=(uint16_t)(old-strength);
                if(after&32768u){
                    if(active==1&&strength>=824)return 0; /* spawn effects */
                    if(active==2)l(next+10,0x1b030); /* native death callback */
                }else if(active==2)return 0; /* native neighboring-actor reaction */
                w(next+54,after);
            }
        }
        w(next+42,(unsigned)hit_axis(p->dx,divisor,strength,active?3u:4u));
        w(next+44,(unsigned)hit_axis(p->dy,divisor,strength,active?3u:4u));
        if(health){w(next+54,word(next+54)-strength);next[52]=2;}
        if(reaction)next[53]=(uint8_t)(next[53]+1u);
    }
    memcpy(r+offset(t->slot),next,sizeof next);
    memcpy(life->snapshot.record[t->slot],next,sizeof next);
    return 1;
}

/* R378: original $A5C RNG, shared by the level, not per participant. */
static uint32_t world_rng(uint8_t *r){uint32_t n=lng(r+6)*UINT32_C(0xbb40e673)+1u;l(r+6,n);return n;}
static int32_t normalized_axis(unsigned direction,int32_t divisor){
    int32_t n=signed_word(0u-direction)*256;
    if(divisor){int32_t q=n/divisor;if(q>=-32768&&q<=32767)n=q;}
    return signed_word((unsigned)n);
}
/* The three active callback branches use the original single-machine mode.
 * Link transport is intentionally NOT executed by this local coordinator. */
static int hit_npc_world(uint8_t *r,ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t,ZtMpHitEffects *out,const ZtMpActorPeer *peers,const ZtMpActorPeerVelocity *vel){
    if(!out||!matches(r,life)||!zt_mp_hit_target_current(life,p,t)||r[0x26f0]||word(r+0x2912))return -1;
    uint8_t *s=malloc(65536);if(!s)return -1;
    memcpy(s,r,65536);ZtMpActorLife next=*life;ZtMpHitEffects effects={0};
    int rc=zt_mp_hit_npc_local(s,&next,p,t);
    if(rc!=0)goto done;
    if(t->callback!=0x187c8&&t->callback!=0x18b12&&t->callback!=0x1afc6)goto done;
    uint8_t *a=s+offset(t->slot);
    unsigned strength=(uint16_t)(1024u-p->magnitude),old=word(a+54);
    unsigned after=(uint16_t)(old-strength);
    int32_t divisor=signed_word((uint16_t)(zt_mp_native_distance((uint16_t)(0u-p->dx),(uint16_t)(0u-p->dy))+1u));
    int32_t dx=normalized_axis(p->dx,divisor),dy=normalized_axis(p->dy,divisor);
    w(a+42,0);w(a+44,0);
    if(t->callback!=0x1afc6){
        /* $157CA spawns up to five effects, bounded by the original 16-effect
         * counter and physical actor pool. It retains the target's generation. */
        if(strength<824||strength&32768u||old&32768u||!(after&32768u))goto done;
        if(word(s+0xff6)>16)goto done;
        a[52]=2;a[53]=0;w(a+54,after);
        if(!zt_mp_pool_refresh(s,&next)){rc=-1;goto done;}
        unsigned count=(strength-824)/64+2;
        for(unsigned i=0;i<count&&word(s+0xff6)<16;i++){
            unsigned slot;uint64_t generation;
            int alloc=zt_mp_pool_allocate(s,&next,&slot,&generation);
            if(alloc<0){rc=-1;goto done;}if(!alloc)break;
            uint8_t *b=s+offset(slot);w(s+0xff6,word(s+0xff6)+1);
            w(b+32,word(a+32));w(b+34,word(a+34));
            l(b+18,88268);l(b+14,88574);l(b+22,88558);
            uint32_t random=world_rng(s);
            w(b+42,(unsigned)dx+((random>>5)&127u)-64u);
            w(b+44,(unsigned)dy+((random>>12)&127u)-64u);
            w(b+46,((random>>19)&15u)-9u);w(b+36,((random>>23)&15u)-8u);b[52]=0;
            effects.spawned|=bit(slot);
            if(!zt_mp_pool_refresh(s,&next)){rc=-1;goto done;}
        }
        a[48]=(uint8_t)(p->mode!=ZT_MP_HIT_ORDINARY);
    }else{
        /* $1AB6C traverses the original ordered actor list; $1ABE0 uses
         * the neighbor's owner pointer for distance and destination. Only
         * validated pointers to occupied records are accepted in this scope. */
        if(strength&32768u||(!(old&32768u)&&(after&32768u)))goto done;
        a[52]=10;a[53]=10;if(!(old&32768u))w(a+54,after);
        for(unsigned i=0;i<next.snapshot.count;i++){
            unsigned slot=next.snapshot.order[i];uint8_t *b=s+offset(slot);
            if(slot==t->slot||lng(b+18)!=108842||b[52]>=8||zt_mp_native_distance((uint16_t)(word(b+32)-word(a+32)),(uint16_t)(word(b+34)-word(a+34)))>1024)continue;
            uint32_t owner=lng(b+6);unsigned x,y,vx,vy;
            if(peers&&owner==BUS+0x119cu){
                /* Project the retained participant, not the shooter. */
                unsigned selected,stored=next.owner_peer[slot];
                int found=zt_mp_actor_nearest(peers,next.snapshot.level,b[50],(uint16_t)word(b+32),(uint16_t)word(b+34),&selected);
                if(found==0&&(!p||b[50]!=a[50]))continue; /* no eligible proxy on that floor */
                if(found!=1)goto done;
                if(next.owner_generation[slot]==next.generation[slot]&&stored&&stored<=ZT_MP_ACTORS){
                    const ZtMpActorPeer *q=&peers[stored-1];
                    if(q->active&&q->alive&&q->level==next.snapshot.level&&q->floor==b[50]&&q->x<8192&&q->y<8192)selected=stored-1;
                }
                x=peers[selected].x;y=peers[selected].y;vx=vel?vel[selected].dx:0;vy=vel?vel[selected].dy:0;
                next.owner_peer[slot]=(uint8_t)(selected+1);next.owner_generation[slot]=next.generation[slot];
            }else{
                if(owner<BUS+POOL||owner>=BUS+offset(64)||(owner-BUS-POOL)%76)goto done;
                unsigned k=(owner-BUS-POOL)/76;if(!(next.snapshot.occupied&bit(k)))goto done;
                const uint8_t *c=s+offset(k);x=word(c+32);y=word(c+34);vx=word(c+42);vy=word(c+44);
            }
            uint32_t random=world_rng(s);
            int32_t distance=signed_word(zt_mp_native_distance((uint16_t)(word(b+32)-x),(uint16_t)(word(b+34)-y)));
            int32_t coarse=distance>=0?distance/128:-((-distance+127)/128);
            b[53]=(uint8_t)(coarse+(int32_t)((random>>16)&15u));b[52]=8;
            random=world_rng(s);uint32_t shifted=(random>>4)|(random&0x80000000u?0xf0000000u:0);
            w(b+56,(shifted&511u)-256u+x+vx);
            w(b+58,((shifted>>16)&511u)-256u+y+vy);
            effects.alerted|=bit(slot);
        }
        /* $1ABC8 sets D0 to 113 even when $D740 suppresses playback. */
        strength=113;
        if(a[50]==s[0x1029])effects.sound=113;
    }
    w(a+42,(unsigned)hit_axis(p->dx,divisor,strength,3));w(a+44,(unsigned)hit_axis(p->dy,divisor,strength,3));
    if(!zt_mp_pool_refresh(s,&next)){rc=-1;goto done;}rc=1;
done:
    if(rc==1){memcpy(r,s,65536);*life=next;*out=effects;}
    free(s);return rc;
}

int zt_mp_hit_npc_world(uint8_t *r,ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t,ZtMpHitEffects *out){
    return hit_npc_world(r,life,p,t,out,NULL,NULL);
}
int zt_mp_hit_npc_world_live(uint8_t *r,ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t,ZtMpHitEffects *out,const ZtMpActorPeer *peers,const ZtMpActorPeerVelocity *vel){
    if(!peers)return -1;
    return hit_npc_world(r,life,p,t,out,peers,vel);
}

/* R379: native distance metric, deterministic multiplayer peer policy.
 * Native coordinates are 0..8191, so the original word sum cannot wrap. */
int zt_mp_actor_nearest(const ZtMpActorPeer peers[ZT_MP_ACTORS],unsigned level,unsigned floor,uint16_t x,uint16_t y,unsigned *out){
    if(!peers||!out||level>=ZT_MP_LEVELS||floor>15||x>=8192||y>=8192)return -1;
    unsigned best=ZT_MP_ACTORS,dist=65536;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++){
        const ZtMpActorPeer *p=&peers[i];
        if(!p->active||!p->alive||p->level!=level||p->floor!=floor)continue;
        if(p->x>=8192||p->y>=8192)return -1;
        unsigned d=zt_mp_native_distance((uint16_t)(p->x-x),(uint16_t)(p->y-y));
        if(d<dist){dist=d;best=i;}
    }
    if(best==ZT_MP_ACTORS)return 0;
    *out=best;return 1;
}
static int32_t half_floor(int32_t n){return n>=0?n/2:-((-n+1)/2);}
/* Original $145AA: tile lookup, diagonal then Y then X fallback,
 * adjacent-wall margin, finally local-player separation. Restrict to an
 * interior domain so every native map access is within its floor. */
static int solid(const uint8_t *r,const uint8_t *rom,unsigned floor,int32_t x,int32_t y){
    unsigned index=(unsigned)(y/256)*32u+(unsigned)(x/256);
    return rom[0x14858u+r[0x7bc6u+r[0x7cd6u+floor*1024u+index]]]!=0;
}
static int inner(int32_t x){return x>=256&&x<7936;}
static int actor_move(uint8_t *r,uint8_t *a,const uint8_t *rom,const ZtMpActorPeer *p,int32_t dx,int32_t dy){
    int32_t x=word(a+32),y=word(a+34);unsigned floor=a[50];
    if(!inner(x)||!inner(y)||!inner(x+dx)||!inner(y+dy)||floor>15)return 0;
    if(!solid(r,rom,floor,x+dx,y+dy)){x+=dx;y+=dy;}
    else if(!solid(r,rom,floor,x,y+dy))y+=dy;
    else if(!solid(r,rom,floor,x+dx,y))x+=dx;
    if((x&255)<32){if(solid(r,rom,floor,x-256,y))x=(x&~255)+32;}
    else if((x&255)>223){if(solid(r,rom,floor,x+256,y))x=(x&~255)+223;}
    if((y&255)<32){if(solid(r,rom,floor,x,y-256))y=(y&~255)+32;}
    else if((y&255)>223){if(solid(r,rom,floor,x,y+256))y=(y&~255)+223;}
    if(p){
        unsigned d=(uint16_t)(zt_mp_native_distance((uint16_t)(x-p->x),(uint16_t)(y-p->y))+1u);
        if(d&&d<32){x=p->x+(x-p->x)*32/(int32_t)d;y=p->y+(y-p->y)*32/(int32_t)d;}
    }
    w(a+32,(unsigned)x);w(a+34,(unsigned)y);
    return 1;
}
static int reaction_move(uint8_t *r,uint8_t *a,const uint8_t *rom,const ZtMpActorPeer *p){
    int32_t dx=signed_word(word(a+42)),dy=signed_word(word(a+44));
    if(!actor_move(r,a,rom,p,dx,dy))return 0;
    w(a+42,(unsigned)half_floor(dx));w(a+44,(unsigned)half_floor(dy));return 1;
}
/* $13D42 point collision returns a class, not a boolean wall tile.
 * For triangular tiles use the native inclusive diagonal comparisons. */
static unsigned debris_collision(const uint8_t *s,const uint8_t *rom,unsigned floor,int x,int y){
    unsigned tile=s[0x7cd6u+floor*1024u+(unsigned)(y/256)*32u+(unsigned)(x/256)];
    unsigned cls=rom[0xe23eu+s[0x7bc6u+tile]], fx=(unsigned)x&255u,fy=(unsigned)y&255u;
    switch(cls){case 2:return fx>fy;case 3:return fx>255u-fy;case 4:return fx<fy;case 5:return fx<255u-fy;default:return cls;}
}
/* $166E8 samples the segment interior at native distance/64 intervals.
 * $166A0 requires all five rays (center, +/-28 X and Y) clear. */
static int sight_ray(const uint8_t *s,const uint8_t *rom,unsigned floor,int x,int y,int tx,int ty){
    unsigned count=zt_mp_native_distance((uint16_t)(x-tx),(uint16_t)(y-ty))/64u;
    if(count<2)return 1;
    int dx=(tx-x)/(int)count,dy=(ty-y)/(int)count;
    for(unsigned i=1;i<count;i++){
        x+=dx;y+=dy;
        if(x<0||x>=8192||y<0||y>=8192)return -1;
        if(debris_collision(s,rom,floor,x,y))return 0;
    }
    return 1;
}
int zt_mp_actor_sight(const uint8_t *s,const uint8_t *rom,size_t len,unsigned floor,unsigned target_x,unsigned target_y,unsigned actor_x,unsigned actor_y){
    if(!s||!rom||len<0xe33eu||floor>15||target_x>=8192||target_y>=8192||actor_x<28||actor_x>=8192-28||actor_y<28||actor_y>=8192-28)return -1;
    static const int offsets[5][2]={{0,0},{28,0},{-28,0},{0,28},{0,-28}};
    for(unsigned i=0;i<5;i++){
        int rc=sight_ray(s,rom,floor,(int)target_x,(int)target_y,(int)actor_x+offsets[i][0],(int)actor_y+offsets[i][1]);
        if(rc!=1)return rc;
    }
    return 1;
}
/* System Link $1649C: clear sight first, native distance second.
 * Stable participant order extends the original local-wins-ties rule. */
int zt_mp_actor_link_target(const uint8_t *ram,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],unsigned level,unsigned floor,uint16_t x,uint16_t y,unsigned *out){
    unsigned nearest;int rc=zt_mp_actor_nearest(peers,level,floor,x,y,&nearest);
    if(rc!=1)return rc;
    if(!ram||!rom||!out||len<0xe33eu)return -1;
    unsigned best=nearest,dist=65536;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++){
        const ZtMpActorPeer *p=&peers[i];
        if(!p->active||!p->alive||p->level!=level||p->floor!=floor)continue;
        if(zt_mp_actor_sight(ram,rom,len,floor,p->x,p->y,x,y)==1){unsigned d=zt_mp_native_distance((uint16_t)(p->x-x),(uint16_t)(p->y-y));if(d<dist){dist=d;best=i;}}
    }
    *out=best;return 1;
}
static int debris_wall(const uint8_t *s,const uint8_t *a,unsigned tile){
    unsigned env=word(s+0x271c);
    if(!env)return tile==1||tile==110||tile==111||(tile>=145&&tile<=150);
    if(env!=1)return 0;
    return tile==1||tile==143||tile==163||(signed_word(word(a+36))>=0&&(tile==3||tile==162||(tile>=6&&tile<=8)));
}
static int32_t floor16(int32_t n){return n>=0?n/16:-((-n+15)/16);}
/* Native $158CC: horizontal sweep, vertical settling, post-impact fade.
 * Returns 2 for the native $159EE removal tail, 1 for record update. */
static int debris_step(uint8_t *s,uint8_t *a,const uint8_t *rom){
    a[31]=0;
    if(!a[52]){
        int32_t dx=signed_word(word(a+42)),dy=signed_word(word(a+44));
        if(dx||dy){
            unsigned floor=a[50];int32_t x=signed_word(word(a+32))*16,y=signed_word(word(a+34))*16;
            if(floor>15||x<0||x>=8192*16||y<0||y>=8192*16)return 0;
            for(unsigned i=0;i<16;i++){
                int nx=floor16(x+dx),ny=floor16(y+dy);
                if(nx<0||nx>=8192||ny<0||ny>=8192)return 0;
                unsigned cls=debris_collision(s,rom,floor,nx,ny);
                if(cls){
                    unsigned tile=s[0x7cd6u+floor*1024u+(unsigned)(ny/256)*32u+(unsigned)(nx/256)];
                    if(cls>=6||debris_wall(s,a,tile)){
                        if(word(s+0xff6))w(s+0xff6,word(s+0xff6)-1u);
                        return 2;
                    }
                    l(a+26,0x16f02);w(a+32,(unsigned)floor16(x));w(a+34,(unsigned)floor16(y));
                    w(a+46,0);w(a+42,0);w(a+44,0);a[52]=1;a[53]=0;return 1;
                }
                x+=dx;y+=dy;
            }
            w(a+32,(unsigned)floor16(x));w(a+34,(unsigned)floor16(y));
            w(a+42,(unsigned)(dx-half_floor(half_floor(dx))));w(a+44,(unsigned)(dy-half_floor(half_floor(dy))));
        }
        if(word(a+36)==0xffe0)return 1;
        unsigned h=(uint16_t)(word(a+36)+word(a+46));w(a+36,h);
        if(signed_word(h)<=-32){w(a+36,0xffe0);w(a+42,0);w(a+44,0);l(a+26,0x16f2c);a[52]=2;a[53]=0;}
        else w(a+46,word(a+46)-2u);
    }else{
        if(!((word(s+0xeb6)+a[62])&7u)&&signed_word(word(a+36))>-16)w(a+36,word(a+36)-1u);
        unsigned inc=(uint8_t)half_floor(signed_word((uint16_t)(word(s+0xff6)+1u)));
        unsigned sum=a[53]+inc;a[53]=(uint8_t)sum;
        if(sum>255){if(word(s+0xff6))w(s+0xff6,word(s+0xff6)-1u);return 2;}
    }
    return 1;
}
/* Living hit-stun exit $1ABD8/$1ABE0. Native NPC owner pointers are
 * validated; the original local-player proxy is replaced by the selected
 * participant pose and optional velocity, not the camera player's velocity. */
static int actor_owner(const uint8_t *s,const uint8_t *a,const ZtMpActorPeer *p,const ZtMpActorLife *life,const ZtMpActorPeerVelocity *v,unsigned *pose){
    unsigned x=0,y=0,dx=0,dy=0;uint32_t owner=lng(a+6);
    if(owner==BUS+0x119cu){if(!p)return 0;x=p->x;y=p->y;dx=v?v->dx:0;dy=v?v->dy:0;}
    if(owner!=BUS+0x119cu){
        if(owner<BUS+POOL||owner>=BUS+offset(64)||(owner-BUS-POOL)%76)return 0;
        unsigned k=(owner-BUS-POOL)/76;
        if(!(life->snapshot.occupied&bit(k)))return 0;
        const uint8_t *b=s+offset(k);if(!word(b+4)||b[50]!=a[50]||word(b+32)>=8192||word(b+34)>=8192)return 0;
        x=word(b+32);y=word(b+34);dx=word(b+42);dy=word(b+44);
    }
    pose[0]=x;pose[1]=y;pose[2]=dx;pose[3]=dy;return 1;
}
static int reaction_exit(uint8_t *s,uint8_t *a,const ZtMpActorPeer *p,const ZtMpActorLife *life,const ZtMpActorPeerVelocity *v){
    unsigned pose[4];if((word(a+54)&32768u)||!actor_owner(s,a,p,life,v,pose))return 0;
    unsigned x=pose[0],y=pose[1],dx=pose[2],dy=pose[3];
    uint32_t random=world_rng(s);
    a[53]=(uint8_t)(zt_mp_native_distance((uint16_t)(word(a+32)-x),(uint16_t)(word(a+34)-y))/128u+((random>>16)&15u));a[52]=8;
    random=world_rng(s);uint32_t shifted=(random>>4)|(random&0x80000000u?0xf0000000u:0);
    w(a+56,(shifted&511u)-256u+x+dx);w(a+58,((shifted>>16)&511u)-256u+y+dy);return 1;
}
/* $16084/$1642C: every eight ticks the retail offline selector writes
 * the local-player proxy. In a detached world that proxy denotes the
 * participant selected at the start of this actor tick. Do not touch
 * the camera RAM. The distance check follows the new owner assignment.
 * Out-of-range fallback is dispatched through the native record. */
/* $160BE dispatches the actor's fallback pointer. $14454 restores the
 * first empty tile in native search order, then unlinks in offline mode.
 * Restrict to interior cells; other callbacks and edge accesses defer.
 * Return 2 to request native unlink in the enclosing list transaction. */
static int pursuit_fallback(uint8_t *s,const uint8_t *a){
    switch(lng(a+22)){
    case 0x13298:return 1;
    case 0x13526:case 0x13554:return 2;
    case 0x14a56:case 0x14454:{
        unsigned x=word(a+32),y=word(a+34),floor=a[50];
        int soldier=lng(a+22)==0x14a56;
        if(!inner(x)||!inner(y)||floor>15||(soldier&&word(s+0x2912)))return 0;
        unsigned cell=0x7cd6u+floor*1024u+(y/256u)*32u+x/256u;
        static const int delta[]={0,-1,1,-32,32,31,33,-31,-33};
        for(unsigned i=0;i<sizeof delta/sizeof delta[0];i++){
            unsigned at=(unsigned)((int)cell+delta[i]);
            if(!s[at]){s[at]=s[0x62c6u+a[soldier?70:71]];return 2;}
        }
        /* The living-soldier no-space branch calls the objective routine.
         * Only accept its native locked-objective early return here. */
        return soldier&&!word(s+0x272c)?0:2;
    }
    default:return 0;
    }
}
/* Live typed soldier: native nearest-player selection at the tail, after movement. */
static int pursuit_tail(uint8_t *s,uint8_t *a,const ZtMpActorPeer *p,unsigned dist,ZtMpActorBehaviorEffects *effects,unsigned slot,ZtMpActorLife *life,const ZtMpActorPeer *live_peers){
    if(!((word(s+0xeb6)+a[62])&7u)){
        if(live_peers){
            unsigned selected;
            int rc=zt_mp_actor_nearest(live_peers,life->snapshot.level,a[50],(uint16_t)word(a+32),(uint16_t)word(a+34),&selected);
            if(rc<0)return 0;
            if(!rc){l(a+6,0);life->owner_peer[slot]=0;life->owner_generation[slot]=0;effects->rescanned|=bit(slot);return pursuit_fallback(s,a);}
            p=&live_peers[selected];life->owner_peer[slot]=(uint8_t)(selected+1);life->owner_generation[slot]=life->generation[slot];
        }
        l(a+6,BUS+0x119cu);
        dist=zt_mp_native_distance((uint16_t)(word(a+32)-p->x),(uint16_t)(word(a+34)-p->y));
        effects->rescanned|=bit(slot);
    }
    if(dist<2560)return 1;
    int rc=pursuit_fallback(s,a);if(rc)effects->fallback|=bit(slot);return rc;
}
/* Native $1A9FC/$1AA76: project the local-player callback arguments,
 * and journal the original D740 sound command before any device dispatch.
 * Do not turn an NPC owner into a participant hit. */
typedef struct { ZtMpActorRoute route; void *user; int live; const ZtMpActorPeer *peers; const ZtMpActorPeerVelocity *vel; } CombatRoute;
static int attack_event(uint8_t *s,const uint8_t *a,const ZtMpActorPeer *p,const ZtMpActorAttackPeer *profile,ZtMpActorLife *life,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,unsigned kind,const CombatRoute *route){
    if(!profile||effects->attack_count>=ZT_MP_NATIVE_SLOTS)return 0;
    uint32_t owner=lng(a+6);unsigned target=ZT_MP_NATIVE_SLOTS;
    if(kind!=ZT_MP_ATTACK_DEATH&&kind!=ZT_MP_ATTACK_CORPSE_SOUND&&kind!=ZT_MP_ATTACK_ALERT&&owner!=BUS+0x119cu){
        if(!route||owner<BUS+POOL||owner>=BUS+offset(64)||(owner-BUS-POOL)%76)return 0;
        target=(owner-BUS-POOL)/76;
        if(target==slot||!(life->snapshot.occupied&bit(target)))return 0;
        const uint8_t *b=s+offset(target);
        if(!word(b+4)||b[50]!=a[50]||word(b+32)>=8192||word(b+34)>=8192)return 0;
    }
    ZtMpActorAttackEvent *e=&effects->attack[effects->attack_count++];
    e->kind=kind;e->slot=slot;e->peer=target<64?ZT_MP_ACTORS:peer;e->floor=a[50];e->generation=life->generation[slot];
    e->x=(uint16_t)word(a+32);e->y=(uint16_t)word(a+34);
    if(target<64){e->target_slot=target;e->target_generation=life->generation[target];e->target_x=(uint16_t)word(s+offset(target)+32);e->target_y=(uint16_t)word(s+offset(target)+34);}
    if(kind==ZT_MP_ATTACK_DEATH)e->sound=39;
    else if(kind==ZT_MP_ATTACK_CORPSE_SOUND)e->sound=54;
    else if(kind==ZT_MP_ATTACK_ALERT)e->sound=113;
    else if(kind==ZT_MP_ATTACK_WINDUP)e->sound=30;
    else {
        unsigned x=target<64?word(s+offset(target)+32):p->x,y=target<64?word(s+offset(target)+34):p->y;
        e->dx=(uint16_t)(e->x-x);e->dy=(uint16_t)(e->y-y);
        if(kind==ZT_MP_ATTACK_MELEE){e->hit=1;e->magnitude=900;e->sound=27;e->player_pain=target>=64;}
        else {
            unsigned limit=(profile->modifier&0x8000u)?(profile->status?379u:512u):(profile->status?768u:1024u);
            if(limit!=1024u&&((world_rng(s)>>8)&1023u)>=limit)e->sound=30;
            else {unsigned magnitude=2u*zt_mp_native_distance(e->dx,e->dy);
                if(magnitude<1024u){e->hit=1;e->magnitude=(uint16_t)magnitude;e->sound=30;}}
        }
    }
    if(e->hit&&target<64){
        /* Native direct callback is not a packet lookup. Limit the reused
         * receiver to record-local callbacks with identical semantics, and
         * prove the unique ID resolves back to the exact owner. No spawning
         * or other list mutations here; original traversal order is retained. */
        const uint8_t *b=s+offset(target);uint32_t cb=lng(b+10);
        if(cb!=0x1afc6&&cb!=0x13298&&cb!=0x1570c&&cb!=0x18832&&cb!=0x18b7c&&cb!=0x1a1cc&&cb!=0x1b030&&cb!=0x1b890&&cb!=0x1b9bc&&cb!=0x1901c&&cb!=0x194fc&&cb!=0x19a04&&cb!=0x1a8c8)return 0;
        if(!b[62]||!zt_mp_pool_refresh(s,life))return 0;
        ZtMpHitPacket packet={ZT_MP_HIT_ORDINARY,b[62],e->dx,e->dy,e->magnitude};ZtMpHitTarget t;
        if(zt_mp_hit_resolve(life,life->snapshot.level,&packet,&t)!=1||t.slot!=target||t.generation!=e->target_generation)return 0;
        int rc=zt_mp_hit_npc_local(s,life,&packet,&t);
        if(rc==0&&cb==0x1afc6){
            ZtMpHitEffects hit={0};rc=route->live?zt_mp_hit_npc_world_live(s,life,&packet,&t,&hit,route->peers,route->vel):zt_mp_hit_npc_world(s,life,&packet,&t,&hit);
            if(rc==1){if(hit.spawned)return 0;e->target_sound=113;}
        }
        if(rc!=1)return 0;
    }
    return !route||route->route(route->user,e)==1;
}
/* $57E0C: authoritative objective count, HUD redraw request and native
 * message queue. VDP writes are deferred as an event, not executed here. */
static int death_objective(uint8_t *s,const ZtMpActorLife *life,ZtMpActorAttackEvent *event){
    if(word(s+0x272c))return 1;
    unsigned floor=word(s+0x272a),n=0;
    if(floor>15)return 0;
    for(unsigned i=0;i<life->snapshot.count;i++){
        const uint8_t *b=s+offset(life->snapshot.order[i]);
        if(b[50]==floor&&(word(b+4)&20u)==20u)n++;
    }
    for(unsigned i=0;i<1024;i++){
        unsigned prop=s[0x7bc6u+s[0x7cd6u+floor*1024u+i]];
        if((prop>=41&&prop<=43)||(prop>=101&&prop<=107))n++;
    }
    if(n>99)n=99;
    event->objective_remaining=n;
    if(n!=word(s+0x2730)){if(word(s+0x0002))return 0;event->objective_redraw=1;}
    unsigned q=word(s+0x090e);if(!n&&q>16)return 0;
    w(s+0x272e,n);
    if(!n){
        w(s+0x272c,225);event->objective_complete=1;
        if(q<16){w(s+0x090e,q+1);l(s+0x08ceu+4u*q,124856);}
    }
    return 1;
}
/* Original $1442..$1452 gate, before radio and phase advance. The
 * same $57E0C count is used by death callbacks and the periodic stage.
 * The detached world has no VDP; redraw is owned by private presentation. */
int zt_mp_objective_periodic_scratch(uint8_t *s,const ZtMpActorLife *life){
    if(!s||!life)return 0;
    if(word(s+0x272c)||(word(s+0xeb6)&63u))return 1;
    if(!matches(s,life))return 0;
    ZtMpActorAttackEvent event={0};
    return death_objective(s,life,&event);
}
/* $1AAE4/$1B8D8: original death-to-corpse transition. */
static int death_step(uint8_t *s,uint8_t *a,ZtMpActorLife *life,ZtMpActorBehaviorEffects *effects,unsigned slot,const CombatRoute *route){
    if(!route)return 0;
    ZtMpActorPeer dummy={0};ZtMpActorAttackPeer profile={0};
    if(!attack_event(s,a,&dummy,&profile,life,effects,slot,ZT_MP_ACTORS,ZT_MP_ATTACK_DEATH,route))return 0;
    w(a+4,word(a+4)&0xff2fu);l(a+18,a[48]?0x1b97au:0x1aeb4u);a[31]=0;
    l(a+10,a[48]?0x1b9bcu:0x1b030u);l(a+22,0x14454u);l(a+14,a[48]?0x1b952u:0x1ae9eu);
    w(a+42,0);w(a+44,0);
    if(a[48]){l(a+66,0x1cb96au);a[71]=53;}else a[52]=11;
    if(!death_objective(s,life,&effects->attack[effects->attack_count-1]))return 0;
    effects->deaths|=bit(slot);return 1;
}
/* $1AF2A: original soldier corpse gives two or three units of kind 10.
 * Only the local-player owner path is supported; receipt and HUD-owned
 * message queue are routed into the enclosing private participant state. */
static int corpse_pickup(uint8_t *s,uint8_t *a,ZtMpActorLife *life,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,const CombatRoute *route){
    if(!route||lng(a+6)!=BUS+0x119cu||effects->attack_count>=ZT_MP_NATIVE_SLOTS)return 0;
    ZtMpActorAttackEvent *e=&effects->attack[effects->attack_count++];
    *e=(ZtMpActorAttackEvent){.kind=ZT_MP_ATTACK_PICKUP,.slot=slot,.peer=peer,.floor=a[50],.generation=life->generation[slot],.x=(uint16_t)word(a+32),.y=(uint16_t)word(a+34),.magnitude=(uint16_t)((2u+((world_rng(s)>>8)&1u))*256u)};
    int rc=route->route(route->user,e);
    if(rc==2){a[52]=12;e->sound=105;return 1;}
    return rc==1;
}
/* $1AEB4/$1B97A corpse updates after the death conversion. */
static int corpse_step(uint8_t *s,uint8_t *a,const uint8_t *rom,const ZtMpActorPeer *p,ZtMpActorLife *life,const ZtMpActorPeerVelocity *v,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,const CombatRoute *route){
    a[31]=0;
    int32_t dx=signed_word(word(a+42)),dy=signed_word(word(a+44));
    dx=dx==-32768?16384:dx/2;dy=dy==-32768?16384:dy/2;
    w(a+42,(unsigned)dx);w(a+44,(unsigned)dy);
    if((dx||dy)&&!actor_move(s,a,rom,p,dx,dy))return 0;
    unsigned pose[4];
    if(lng(a+18)==0x1aeb4){
        if(!actor_owner(s,a,p,life,v,pose))return 0;
        unsigned dist=zt_mp_native_distance((uint16_t)(word(a+32)-pose[0]),(uint16_t)(word(a+34)-pose[1]));
        if(dist<96){if(a[52]==11&&!corpse_pickup(s,a,life,effects,slot,peer,route))return 0;effects->corpses|=bit(slot);return 1;}
    }
    if(!((word(s+0xeb6)+a[62])&3u)){l(a+6,BUS+0x119cu);effects->rescanned|=bit(slot);}
    if(!actor_owner(s,a,p,life,v,pose))return 0;
    unsigned dist=zt_mp_native_distance((uint16_t)(word(a+32)-pose[0]),(uint16_t)(word(a+34)-pose[1]));
    effects->corpses|=bit(slot);
    if(dist>=1536){int rc=pursuit_fallback(s,a);if(rc)effects->fallback|=bit(slot);return rc;}
    unsigned x=word(a+32),y=word(a+34);if(x>=8192||y>=8192||a[50]>15)return 0;
    unsigned prop=s[0x7bc6u+s[0x7cd6u+a[50]*1024u+(y/256u)*32u+x/256u]];
    unsigned axis=prop==6||prop==131?35u:prop==7||prop==132?33u:0;
    if(axis){
        unsigned q=a[axis],next=q;
        if(q>64&&q<128)next=64;else if(q>=128&&q<192)next=192;
        if(next!=q){a[axis]=(uint8_t)next;ZtMpActorAttackPeer profile={0};if(!attack_event(s,a,p,&profile,life,effects,slot,peer,ZT_MP_ATTACK_CORPSE_SOUND,route))return 0;}
    }
    return 1;
}
/* $1A958: waypoint movement in states 8 and 9. Quiet attack
 * preparation, periodic retarget and living recovery; action ticks defer. */
static int pursuit_step(uint8_t *s,uint8_t *a,const uint8_t *rom,const ZtMpActorPeer *p,ZtMpActorLife *life,const ZtMpActorPeerVelocity *v,const ZtMpActorAttackPeer *profile,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,const CombatRoute *route,const ZtMpActorPeer *live_peers){
    unsigned pose[4];if(!actor_owner(s,a,p,life,v,pose))return 0;
    unsigned ox=word(a+32),oy=word(a+34);
    int32_t dx=half_floor(signed_word(word(a+56)-ox)),dy=half_floor(signed_word(word(a+58)-oy));
    if(dx>32)dx=32;else if(dx< -32)dx=-32;
    if(dy>32)dy=32;else if(dy< -32)dy=-32;
    if(!actor_move(s,a,rom,p,dx,dy))return 0;
    unsigned moved_x=(uint16_t)(word(a+32)-ox),moved_y=(uint16_t)(word(a+34)-oy);
    w(a+42,moved_x*2u);w(a+44,moved_y*2u);a[31]=0;
    if(!actor_owner(s,a,p,life,v,pose))return 0;
    unsigned dist=zt_mp_native_distance((uint16_t)(word(a+32)-pose[0]),(uint16_t)(word(a+34)-pose[1]));
    if(a[52]==8){
        if(zt_mp_native_distance((uint16_t)moved_x,(uint16_t)moved_y)<=4||a[53]==1){a[52]=9;a[53]=10;}
        else{
            a[53]=(uint8_t)(a[53]-1u);
            if(dist<=64&&!attack_event(s,a,p,profile,life,effects,slot,peer,ZT_MP_ATTACK_MELEE,route))return 0;
            int rc=pursuit_tail(s,a,p,dist,effects,slot,life,live_peers);if(!rc)return 0;
            effects->pursuit|=bit(slot);return rc;
        }
    }
    a[53]=(uint8_t)(a[53]-1u);
    if(!a[53]){
        if(!reaction_exit(s,a,p,life,v))return 0;
        effects->recovered|=bit(slot);
    }else{
        if(a[53]==6){
            int clear=zt_mp_actor_sight(s,rom,0x14958u,a[50],pose[0],pose[1],word(a+32),word(a+34));
            if(clear<0)return 0;
            if(clear){
                if(!attack_event(s,a,p,profile,life,effects,slot,peer,ZT_MP_ATTACK_RANGED,route))return 0;
                effects->windup|=bit(slot);return 1;
            }
            if(!reaction_exit(s,a,p,life,v))return 0;
            effects->obstructed|=bit(slot);effects->recovered|=bit(slot);
            effects->windup|=bit(slot);return 1;
        }
        if(a[53]>=4&&a[53]<=5&&!attack_event(s,a,p,profile,life,effects,slot,peer,ZT_MP_ATTACK_WINDUP,route))return 0;
        int rc=pursuit_tail(s,a,p,dist,effects,slot,life,live_peers);if(!rc)return 0;
        effects->windup|=bit(slot);return rc;
    }
    effects->windup|=bit(slot);return 1;
}
/* $1AB6C/$1ABE0 has no floor filter. A live cross-floor neighbor
 * with a valid participant proxy receives its own owner projection. */
static int patrol_alert(uint8_t *s,uint8_t *a,const ZtMpActorPeer *p,ZtMpActorLife *life,const ZtMpActorPeerVelocity *v,const ZtMpActorAttackPeer *profile,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,const CombatRoute *route,const ZtMpActorPeer *live_peers,const ZtMpActorPeerVelocity *live_vel){
    if(!profile)return 0;
    for(unsigned i=0;i<life->snapshot.count;i++){
        unsigned k=life->snapshot.order[i];uint8_t *b=s+offset(k);
        if(k==slot||!word(b+4)||lng(b+18)!=0x1a92a||b[52]>=8||zt_mp_native_distance((uint16_t)(word(b+32)-word(a+32)),(uint16_t)(word(b+34)-word(a+34)))>1024)continue;
        if(b[50]!=a[50]){
            if(!live_peers)continue;
            if(lng(b+6)!=BUS+0x119cu){
                /* Native group alert follows the neighbor's own NPC owner.
                 * Validate the occupied, same-neighbor-floor record before
                 * enabling this path; unresolved owners retain the old defer. */
                unsigned pose[4];
                if(!actor_owner(s,b,p,life,v,pose))continue;
            }
        }
        const ZtMpActorPeer *owner=p;
        const ZtMpActorPeerVelocity *owner_vel=v;
        if(live_peers&&lng(b+6)==BUS+0x119cu){
            unsigned selected,stored=life->owner_peer[k];
            int found=zt_mp_actor_nearest(live_peers,life->snapshot.level,b[50],(uint16_t)word(b+32),(uint16_t)word(b+34),&selected);
            if(found==0&&(!p||b[50]!=a[50]))continue; /* no eligible proxy on that floor */
            if(found!=1)return 0;
            if(life->owner_generation[k]==life->generation[k]&&stored&&stored<=ZT_MP_ACTORS){
                const ZtMpActorPeer *q=&live_peers[stored-1];
                if(q->active&&q->alive&&q->level==life->snapshot.level&&q->floor==b[50]&&q->x<8192&&q->y<8192)selected=stored-1;
            }
            owner=&live_peers[selected];owner_vel=live_vel?&live_vel[selected]:NULL;
            life->owner_peer[k]=(uint8_t)(selected+1);life->owner_generation[k]=life->generation[k];
        }
        if(!reaction_exit(s,b,owner,life,owner_vel))return 0;
        effects->alerted|=bit(k);
    }
    if(!attack_event(s,a,p,profile,life,effects,slot,peer,ZT_MP_ATTACK_ALERT,route)||!reaction_exit(s,a,p,life,v))return 0;
    effects->alerted|=bit(slot);return 1;
}
/* $1AC4E..$1AD96: eight patrol directions; at cell centers native
 * collision property and secondary table determine a clockwise turn.
 * Otherwise walk 16 units, set velocity, test predicted position and sight,
 * then run the original periodic owner/range tail. */
static int patrol_step(uint8_t *s,uint8_t *a,const uint8_t *rom,const ZtMpActorPeer *p,ZtMpActorLife *life,const ZtMpActorPeerVelocity *v,const ZtMpActorAttackPeer *profile,ZtMpActorBehaviorEffects *effects,unsigned slot,unsigned peer,const CombatRoute *route,const ZtMpActorPeer *live_peers,const ZtMpActorPeerVelocity *live_vel){
    static const int dxs[8]={0,-16,-16,-16,0,16,16,16},dys[8]={-16,-16,0,16,16,16,0,-16};
    unsigned pose[4],x=word(a+32),y=word(a+34),state=a[52];
    if(state>=8||!inner(x)||!inner(y)||!actor_owner(s,a,p,life,v,pose))return 0;
    unsigned dist=zt_mp_native_distance((uint16_t)(x-pose[0]),(uint16_t)(y-pose[1]));
    a[31]=0;effects->patrol|=bit(slot);
    if(dist<=300)return patrol_alert(s,a,p,life,v,profile,effects,slot,peer,route,live_peers,live_vel);
    int dx=dxs[state],dy=dys[state];
    if((x&255u)==128&&(y&255u)==128){
        int nx=(int)x+16*dx,ny=(int)y+16*dy;
        if(nx<0||nx>=8192||ny<0||ny>=8192)return 0;
        unsigned prop=s[0x7bc6u+s[0x7cd6u+1024u*a[50]+32u*(unsigned)(ny/256)+(unsigned)(nx/256)]];
        if(rom[0x14858u+prop]||rom[0x1a224u+0]){ /* secondary table indexed by the zero result of the first lookup */
            a[52]=(uint8_t)((state+1)&7u);return 1;
        }
    }
    int nx=(int)x+dx,ny=(int)y+dy;
    if(!inner(nx)||!inner(ny))return 0;
    w(a+32,(unsigned)nx);w(a+34,(unsigned)ny);w(a+42,(unsigned)(dx*2));w(a+44,(unsigned)(dy*2));
    unsigned projected=zt_mp_native_distance((uint16_t)(nx+32*dx-pose[0]),(uint16_t)(ny+32*dy-pose[1]));
    if(projected<=384){
        int clear=zt_mp_actor_sight(s,rom,0x14958u,a[50],pose[0],pose[1],(unsigned)nx,(unsigned)ny);
        if(clear<0)return 0;
        if(clear&&!patrol_alert(s,a,p,life,v,profile,effects,slot,peer,route,live_peers,live_vel))return 0;
    }
    dist=zt_mp_native_distance((uint16_t)(nx-pose[0]),(uint16_t)(ny-pose[1]));
    return pursuit_tail(s,a,p,dist,effects,slot,life,live_peers);
}
/* R399: optional native callback bridge. The generated original is not
 * modified. Only an explicitly linked native dispatch object enables this
 * path. Native local-player projection is a nearest-participant policy. */
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
int zt_mp_native_effects_available(void){return module_dispatch!=NULL;}
static int native_actor_cb(uint32_t cb){
    switch(cb){
    case 0x14c2a:case 0x14c40:case 0x182fc:case 0x1887a:case 0x18bc4:case 0x19060:
    case 0x19540:case 0x19a48:case 0x1a324:case 0x1b078:
    case 0x186b8:case 0x18ad0:case 0x18f5c:case 0x1943c:case 0x19958:
    case 0x19fd2:case 0x1a808:case 0x1b6a2:
    case 0x13adc:case 0x13e42:case 0x13ec0:case 0x13f7c:case 0x14076:
    case 0x14196:case 0x1423a:case 0x142c6:case 0x156d2:case 0x15ac4:
    case 0x15b1e:case 0x15f6e:return 1;
    default:return 0;
    }
}
/* Shared write spans of the native actor/weapon pool. Other guest state is
 * never published by this bridge. Map mutation, allocation and RNG are
 * included; local player/UI/sound-driver/stack state are not. */
static const unsigned native_span[][2]={{6,10},{0xff6,0xff8},{POOL,HEAD+4},{0x272c,0x2732},{0x7cd6,0xbcd6}};
int zt_mp_native_world_commit(uint8_t *r,const uint8_t *s,ZtMpActorLife *life){
    ZtMpActorLife next=*life;
    if(!zt_mp_pool_refresh(s,&next))return 0;
    for(unsigned i=0;i<sizeof native_span/sizeof *native_span;i++)memcpy(r+native_span[i][0],s+native_span[i][0],native_span[i][1]-native_span[i][0]);
    *life=next;return 1;
}
typedef struct {ZtMpActorAttackEvent e[64];unsigned count,slot,peer,floor;uint64_t gen;unsigned guard,oldphase,pain_pending,explosion_branch;unsigned transition_writes,actor_timer_writes;uint32_t transition_pc;
    const ZtMpActorPeer *peers; const ZtMpActorPeerVelocity *vel; const ZtMpActorAttackPeer *profiles; unsigned level;
    unsigned assigned_peer; /* set only by native owner assignment */
    unsigned area_replay_peer,area_replay_seen; /* one-based participant */
    const CombatRoute *receipt_route; unsigned routed,pickup_return,pickup_accepted;
} NativeTrace;
static _Thread_local NativeTrace *native_trace;
static uint32_t native_rd(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void native_wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
/* Reproject only player-local context at original selector entry. */
static void native_project_peer(uint8_t *s,unsigned floor,unsigned peer,const ZtMpActorPeer *peers,const ZtMpActorPeerVelocity *vel,const ZtMpActorAttackPeer *profiles){
    const ZtMpActorPeer*p=&peers[peer];
    w(s+0x1028,floor);l(s+0x1024,BUS+0x7cd6+1024*floor);
    w(s+0xdec,p->x);w(s+0xdee,p->y);w(s+0xe06,p->x>>8);w(s+0xe08,p->y>>8);
    l(s+0xe12,BUS+0x7cd6+1024*floor+(p->y>>8)*32+(p->x>>8));
    w(s+0xe1a,profiles[peer].modifier);w(s+0xeb2,profiles[peer].status);
    w(s+0xe00,vel?vel[peer].dx:0);w(s+0xe02,vel?vel[peer].dy:0);
    w(s+0x119c+32,p->x);w(s+0x119c+34,p->y);w(s+0x119c+36,profiles[peer].modifier);
    w(s+0x119c+42,vel?vel[peer].dx:0);w(s+0x119c+44,vel?vel[peer].dy:0);
    s[0x119c+50]=(uint8_t)floor;l(s+0x119c+10,0xd800);
}
static void native_actor_hook(ZTCpu *c){
    NativeTrace *t=native_trace;unsigned pc=c->last_pc;
    /* $16294 first mutates the shared map/actor pool, then $1633C begins
     * the local player-only damage branch. NPC hit callbacks may use the
     * local proxy to select pursuit coordinates. Replay those callbacks
     * against the SAME canonical proxy, switching only at the exact
     * local damage boundary. This keeps RNG and all shared writes exact. */
    if(pc==0x1633c&&t->area_replay_peer){
        if(t->area_replay_seen++){FAULT(c,pc,0x49401);return;}
        t->peer=t->area_replay_peer-1;
        native_project_peer(c->ram,t->floor,t->peer,t->peers,t->vel,t->profiles);
    }
    /* Native corpse receipt calls operate on disposable world RAM. Route
     * the receipt to the real private inventory at the call boundary and
     * return its outcome to the original corpse consumption branch. */
    if(t->receipt_route&&pc==0x11084){
        unsigned ret=RD32(c,c->a[7]);
        if(ret==0x1874c||ret==0x1a06e||ret==0x1a0e0||ret==0x1b73e||ret==0x1b7b0){
            if(t->pickup_return||t->count>=64){FAULT(c,pc,0x49402);return;}
            while(t->routed<t->count){if(!t->receipt_route->route(t->receipt_route->user,&t->e[t->routed++])){FAULT(c,pc,0x49403);return;}}
            const uint8_t *a=c->ram+offset(t->slot);
            ZtMpActorAttackEvent *e=&t->e[t->count++];
            *e=(ZtMpActorAttackEvent){.kind=ZT_MP_ATTACK_PICKUP,.slot=t->slot,.peer=t->peer,.floor=a[50],.generation=t->gen,.x=(uint16_t)word(a+32),.y=(uint16_t)word(a+34),.magnitude=(uint16_t)word(c->ram+0x1034),.target_slot=(uint16_t)c->d[0]};
            int rc=t->receipt_route->route(t->receipt_route->user,e);t->routed++;
            if(rc!=1&&rc!=2){FAULT(c,pc,0x49404);return;}
            t->pickup_accepted=rc==2;t->pickup_return=ret;
            if(rc==2)e->sound=105;
        }
    }
    if(t->pickup_return&&pc==t->pickup_return){
        c->d[7]=(c->d[7]&0xffff0000u)|(t->pickup_accepted?0u:0xffffu);
        t->pickup_return=0;
    }
    if(pc==0xd740&&t->pickup_accepted&&(uint16_t)c->d[0]==105){
        unsigned ret=RD32(c,c->a[7]);
        if(ret==0x18768||ret==0x1a08a||ret==0x1a0fc||ret==0x1b75a||ret==0x1b7cc)return;
    }
    /* Use the original selector's policy at its actual call boundary,
     * after any movement earlier in the callback. The native selector
     * returns the ordinary local-player proxy. */
    if(t->peers&&!t->area_replay_peer&&(pc==0x1642c||pc==0x1649c)&&c->a[0]==BUS+offset(t->slot)){
        const uint8_t *a=c->ram+offset(t->slot);unsigned peer;
        int rc=pc==0x1642c?zt_mp_actor_nearest(t->peers,t->level,a[50],(uint16_t)word(a+32),(uint16_t)word(a+34),&peer):
            zt_mp_actor_link_target(c->ram,c->rom,c->rom_len,t->peers,t->level,a[50],(uint16_t)word(a+32),(uint16_t)word(a+34),&peer);
        if(rc<0){FAULT(c,pc,0x45601);return;}
        if(rc==1){native_project_peer(c->ram,a[50],peer,t->peers,t->vel,t->profiles);t->peer=peer;}
    }
    if(t->peers&&pc==0x16096&&c->a[0]==BUS+offset(t->slot))
        t->assigned_peer=c->a[1]==BUS+0x119cu?t->peer+1u:0;
    if(zt_mp_transition_producer(pc)){t->transition_writes++;t->transition_pc=pc;}
    if(zt_mp_transition_actor_producer(pc))t->actor_timer_writes++;
    if(zt_r319_is_player_pain(pc,c->d[0]&255u,c->a[3]))t->pain_pending=1;
    if(pc==0xd806&&t->guard){w(c->ram+0xde2,t->oldphase);t->guard=0;return;}
    /* $140E8 -> $28B4 writes private effect state, not actor-pool RAM.
     * Capture the actual native call (not a guessed tile or distance gate).
     * The caller continues through the original unlink routine. */
    if(pc==0x14114)t->explosion_branch=1;
    /* Native $A78E/$1413C set the channel-15 hold after the sound call.
     * Capture the resulting word, not a replacement timing constant. */
    if(((t->explosion_branch&&(pc==0xa794||pc==0x14142))||pc==0x13de8||pc==0x13e5e||pc==0x13edc)&&t->count){
        ZtMpActorAttackEvent *e=&t->e[t->count-1];
        if(e->kind==ZT_MP_ATTACK_NATIVE_SOUND&&e->sound_preempt)e->sound_hold=word(c->ram+0x2718);
    }
    if(pc==0x28b4){
        if(t->count>=64){FAULT(c,pc,0x39901);return;}
        const uint8_t *a=c->ram+offset(t->slot);
        t->e[t->count++]=(ZtMpActorAttackEvent){.kind=ZT_MP_ATTACK_NATIVE_EFFECT,
            .slot=t->slot,.peer=t->peer,.floor=a[50],.generation=t->gen,
            .x=(uint16_t)word(a+32),.y=(uint16_t)word(a+34),.magnitude=(uint16_t)c->d[0]};
        return;
    }
    if(pc!=0xd740&&pc!=0xd760&&pc!=0xd800&&pc!=0xd7dc)return;
    unsigned fire=pc==0xd7dc,injury=fire||pc==0xd800;
    /* Fire's nested ordinary entry is part of the same native injury. */
    unsigned nested=pc==0xd800&&RD32(c,c->a[7])==0xd7ee;
    if(pc==0xd800){t->oldphase=word(c->ram+0xde2);w(c->ram+0xde2,1);t->guard=1;}
    if(nested)return;
    if(t->count>=64){FAULT(c,pc,0x39901);return;}
    ZtMpActorAttackEvent *e=&t->e[t->count++];
    e->kind=injury?(fire?ZT_MP_ATTACK_NATIVE_FIRE:ZT_MP_ATTACK_NATIVE_HIT):ZT_MP_ATTACK_NATIVE_SOUND;
    e->slot=t->slot;e->peer=t->peer;e->floor=t->floor;e->generation=t->gen;
    const uint8_t *a=c->ram+offset(t->slot);
    if(pc==0xd740&&c->a[0]>=BUS+POOL&&c->a[0]<BUS+offset(64)&&(c->a[0]-BUS-POOL)%76==0)a=c->ram+(c->a[0]-BUS);
    e->x=(uint16_t)word(a+32);e->y=(uint16_t)word(a+34);e->floor=a[50];
    if(injury){e->hit=1;e->magnitude=(uint16_t)c->d[0];e->dx=(uint16_t)c->d[3];e->dy=(uint16_t)c->d[4];}
    else {e->sound=(uint16_t)c->d[0];e->player_pain=t->pain_pending&&e->sound==27;t->pain_pending=0;
        /* Original $A6BC reads the projected local player's map, and the
         * link-disabled sound path plays to that local context. Preserve it. */
        uint32_t caller=RD32(c,c->a[7]);
        if(t->explosion_branch&&((pc==0xd760&&caller==0xa78e)||(pc==0xd740&&caller==0x1413a))){
            e->floor=t->floor;e->sound_preempt=1;
        }
        /* Original $13DCC/$13E42/$13EC0 clear both priority words
         * before calling $D740; capture the hold at the next native boundary. */
        if(pc==0xd740&&(caller==0x13de0||caller==0x13e56||caller==0x13ed4))e->sound_preempt=1;
    }
}
/* Scratch-only diagnostic: the native world commit still excludes transition
 * words until the host owns the complete consumer. Do not mistake a trace
 * of a speculative proxy callback for a committed campaign transition. */
static void trace_transition(const NativeTrace *t,const uint8_t *s,uint32_t cb){
    if(!t->transition_writes||!getenv("ZT_MP_TRACE_TRANSITIONS"))return;
    unsigned mode=word(s+0x6dc),timer=word(s+0x2724),request=word(s+0x2722);
    ZtMpTransitionPreview p=zt_mp_transition_preview((uint16_t)timer,(uint16_t)request,(uint16_t)mode);
    fprintf(stderr,"MP scratch transition cb=%06x slot=%u proxy=%u producer=%06x writes=%u mode=%u timer=%u request=%u next_timer=%u next_request=%u branch=%06x (not committed)\n",cb,t->slot,t->peer,t->transition_pc,t->transition_writes,mode,timer,request,p.countdown,p.request,(unsigned)p.branch);
}
/* Re-run the same guest callback with a different local-player proxy only
 * for explicitly identified area-effect callbacks. All world writes must
 * agree before the extra injury events can be accepted. */
static int native_run_actor(uint8_t*s,const uint8_t*r,unsigned slot,unsigned floor,unsigned peer,uint32_t cb,const uint8_t*rom,size_t len,const ZtMpActorPeer*peers,const ZtMpActorPeerVelocity*vel,const ZtMpActorAttackPeer*profiles,NativeTrace*trace){
    memcpy(s,r,65536);unsigned a=offset(slot);
    w(s+2,0);w(s+0x2912,0);native_project_peer(s,floor,peer,peers,vel,profiles);
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=BUS+0x8000;c.a[7]=BUS+0xef00;c.a[0]=BUS+a;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=native_rd;c.io_write=native_wr;c.raster_hook=native_actor_hook;
    native_trace=trace;module_dispatch(&c,cb,0);native_trace=NULL;
    if(c.fault||c.a[7]!=BUS+0xef04||trace->guard){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"native callback %06x fault=%x info=%x sp=%x events=%u\n",cb,c.fault_pc,c.fault_info,c.a[7],trace->count);return 0;}trace_transition(trace,s,cb);return 1;
}
static int native_actor_step(uint8_t *r,ZtMpActorLife *life,unsigned slot,uint32_t cb,const uint8_t *rom,size_t len,const ZtMpActorPeer *peers,const ZtMpActorPeerVelocity *vel,const ZtMpActorAttackPeer *profiles,const CombatRoute *route,ZtMpActorBehaviorEffects *out){
    if(!module_dispatch||!native_actor_cb(cb)||!route||!profiles||len!=2097152)return 0;
    unsigned a=offset(slot),floor=r[a+50],peer;
    int found=route->live?zt_mp_actor_link_target(r,rom,len,peers,life->snapshot.level,floor,(uint16_t)word(r+a+32),(uint16_t)word(r+a+34),&peer):zt_mp_actor_nearest(peers,life->snapshot.level,floor,(uint16_t)word(r+a+32),(uint16_t)word(r+a+34),&peer);
    /* $16084 changes the owner only on the native eight-phase gate.
     * Retain a previously committed proxy identity before running the next
     * callback; actual selector calls below may still change the projection. */
    if(route->live&&lng(r+a+6)==BUS+0x119cu&&
       life->owner_generation[slot]==life->generation[slot]&&life->owner_peer[slot]&&life->owner_peer[slot]<=ZT_MP_ACTORS){
        unsigned k=life->owner_peer[slot]-1u;
        const ZtMpActorPeer *p=&peers[k];
        if(found==1&&p->active&&p->alive&&p->level==life->snapshot.level&&p->floor==floor&&p->x<8192&&p->y<8192)peer=k;
        else {life->owner_peer[slot]=0;life->owner_generation[slot]=0;}
    }
    unsigned off_floor=found==0,proxy_floor=floor;
    /* Native $131E8 has no floor gate. For these audited callbacks use an
     * actual living local-player projection even when the actor is off-floor.
     * $1657A selects the actor's own map independently of the local map. */
    /* Native boss death callbacks are not gated by player floor. A lethal
     * hit may be committed just before the last participant leaves. Let the
     * recovered death branch arm the original campaign countdown, using
     * a real living local context on its actual floor. Do not extend this
     * exception to ordinary live pursuit. */
    /* $1A3AA starts the first defeat delay; $1A404 advances it
     * and $1A40C restores 1000 HP. Neither branch needs a same-floor
     * target. Let both run until the native recovery ends. */
    int boss_reaction=(word(r+a+54)&0x8000u)&&
        (((cb==0x18bc4||cb==0x19060)&&r[a+52]==2)||
         (cb==0x1a324&&(r[a+52]==4||(r[a+52]==6&&!r[a+65]))));
    if(off_floor&&(cb==0x14076||cb==0x15ac4||cb==0x1423a||cb==0x14196||boss_reaction)){
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if(peers[j].active&&peers[j].alive&&peers[j].level==life->snapshot.level){
            peer=j;proxy_floor=peers[j].floor;found=1;break;
        }
    }
    if(found==0&&route->live){r[a+31]++;return 1;}
    if(found!=1)return 0;
    uint8_t *s=malloc(65536);if(!s)return 0;
    NativeTrace trace={.slot=slot,.peer=peer,.floor=proxy_floor,.gen=life->generation[slot]};
    if(route->live&&(cb==0x186b8||cb==0x19fd2||cb==0x1b6a2))trace.receipt_route=route;
    if(route->live&&!off_floor&&cb!=0x13e42&&cb!=0x13ec0&&cb!=0x14196){trace.peers=peers;trace.vel=vel;trace.profiles=profiles;trace.level=life->snapshot.level;}
    int ran=native_run_actor(s,r,slot,proxy_floor,peer,cb,rom,len,peers,vel,profiles,&trace);
    if(!ran||trace.pickup_return){free(s);return 0;}
    if(cb==0x13e42||cb==0x13ec0||(cb==0x14196&&r[a+30]==1)){
        uint8_t *q=malloc(65536);if(!q){free(s);return 0;}
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if(j!=peer&&peers[j].active&&peers[j].alive&&peers[j].level==life->snapshot.level&&peers[j].floor==floor){
            NativeTrace other={.slot=slot,.peer=j,.floor=floor,.gen=life->generation[slot]};
            unsigned start_peer=j;
            if(cb==0x14196){
                start_peer=peer;other.peer=peer;other.area_replay_peer=j+1;
                other.peers=peers;other.vel=vel;other.profiles=profiles;
                /* Do not enable native selector interception on this replay:
                 * canonical $14196 does not enable it either. */
            }
            if(!native_run_actor(q,r,slot,floor,start_peer,cb,rom,len,peers,vel,profiles,&other)||
               (cb==0x14196&&other.area_replay_seen!=1)){free(q);free(s);return 0;}
            for(unsigned k=0;k<sizeof native_span/sizeof *native_span;k++)if(memcmp(q+native_span[k][0],s+native_span[k][0],native_span[k][1]-native_span[k][0])){if(getenv("ZT_MP_TRACE_DEFER")){fprintf(stderr,"area divergence cb=%x slot=%u peer=%u other=%u span=%x\n",cb,slot,peer,j,native_span[k][0]);for(unsigned z=native_span[k][0];z<native_span[k][1];z++)if(q[z]!=s[z])fprintf(stderr," %04x %02x/%02x old=%02x\n",z,s[z],q[z],r[z]);}free(q);free(s);return 0;}
            if(other.actor_timer_writes!=trace.actor_timer_writes||(trace.actor_timer_writes&&word(q+0x2724)!=word(s+0x2724))){free(q);free(s);return 0;}
            for(unsigned k=0;k<other.count;k++)if(other.e[k].hit){if(trace.count>=64){free(q);free(s);return 0;}trace.e[trace.count++]=other.e[k];}
        }
        free(q);
    }
    ZtMpActorLife next=*life;
    if(!zt_mp_pool_refresh(s,&next)||trace.count>64-out->attack_count){free(s);return 0;}
    /* Original list loop captures next before calling. Reject removal of
     * any other scheduled slot until list-mutation order is modeled. */
    uint64_t removed=life->snapshot.occupied&~next.snapshot.occupied;
    if(removed&~bit(slot)){fprintf(stderr,"area removed cb=%x slot=%u mask=%llx\n",cb,slot,(unsigned long long)removed);free(s);return 0;}
    for(unsigned i=trace.routed;i<trace.count;i++)if(trace.e[i].floor>=16||!route->route(route->user,&trace.e[i])){fprintf(stderr,"actor route rejected cb=%x slot=%u event=%u kind=%u peer=%u\n",cb,slot,i,trace.e[i].kind,trace.e[i].peer);free(s);return 0;}
    if(!zt_mp_native_world_commit(r,s,life)){free(s);return 0;}
    /* Commit only native $16096 assignments, never a selector that merely
     * checks proximity. Clear when the native owner is no longer the proxy. */
    if(route->live){
        if(!(life->snapshot.occupied&bit(slot))||lng(s+a+6)!=BUS+0x119cu){life->owner_peer[slot]=0;life->owner_generation[slot]=0;}
        else if(trace.assigned_peer){life->owner_peer[slot]=(uint8_t)trace.assigned_peer;life->owner_generation[slot]=life->generation[slot];}
    }
    /* Journal only a successful canonical callback; outer transaction owns rollback. */
    if(trace.actor_timer_writes){out->transition_timer_writes+=trace.actor_timer_writes;out->transition_timer=(uint16_t)word(s+0x2724);}
    for(unsigned i=0;i<trace.count;i++)out->attack[out->attack_count++]=trace.e[i];
    out->peer[slot]=trace.peer;if(removed)out->gate.removed|=bit(slot);
    free(s);return 1;
}
/* Native hit callbacks for the remaining retail actor templates. Keep the
 * original typed paths first; the surrounding transaction owns all writes. */
int zt_mp_native_npc_hit(uint8_t *r,ZtMpActorLife *life,const ZtMpHitPacket *p,const ZtMpHitTarget *t,const uint8_t *rom,size_t len,ZtMpHitEffects *out){
    if(!module_dispatch||!rom||len!=2097152||!out||!matches(r,life)||!zt_mp_hit_target_current(life,p,t))return 0;
    switch(t->callback){
    case 0x1575c:case 0x18f9e:case 0x1947e:case 0x1999a:case 0x1a154:case 0x1a84a:case 0x1b824:break;
    default:return 0;
    }
    uint8_t *s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);
    unsigned a=offset(t->slot),floor=s[a+50];if(floor>=16){free(s);return -1;}
    w(s+2,0);w(s+0x1028,floor);l(s+0x1024,BUS+0x7cd6+1024*floor);w(s+0x2912,0);
    s[0x26f0]=(uint8_t)(p->mode==ZT_MP_HIT_FIRE);s[0x26f1]=(uint8_t)(p->mode==ZT_MP_HIT_MARKED);
    NativeTrace trace={.slot=t->slot,.floor=floor,.gen=t->generation,.peer=ZT_MP_ACTORS};
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=BUS+0x8000;c.a[7]=BUS+0xef00;c.a[0]=BUS+a;c.d[0]=p->magnitude;c.d[3]=p->dx;c.d[4]=p->dy;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=native_rd;c.io_write=native_wr;c.raster_hook=native_actor_hook;
    native_trace=&trace;module_dispatch(&c,t->callback,0);native_trace=NULL;
    ZtMpActorLife next=*life;ZtMpHitEffects effects={0};
    if(c.fault||c.a[7]!=BUS+0xef04||trace.guard||!zt_mp_pool_refresh(s,&next)){free(s);return 0;}
    trace_transition(&trace,s,t->callback);
    for(unsigned j=0;j<trace.count;j++){if(trace.e[j].hit||effects.sound){free(s);return 0;}effects.sound=trace.e[j].sound;}
    effects.spawned=next.snapshot.occupied&~life->snapshot.occupied;
    if(!zt_mp_native_world_commit(r,s,life)){free(s);return 0;}
    *out=effects;free(s);return 1;
}
/* Original $131E8 list stage, after its single-player proxy preamble.
 * Snapshot traversal is valid here because supported callbacks do not
 * allocate or remove other slots. All changes and the clock commit together. */
static int actor_pass(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer *peers,const ZtMpActorPeerVelocity *vel,const ZtMpActorAttackPeer *profiles,const CombatRoute *route,ZtMpActorBehaviorEffects *out){
    if(!clock||!out||!tick||!matches(r,life)||word(r+0x2912)||
       (clock->initialized&&(clock->level!=life->snapshot.level||tick<=clock->last_tick)))return -1;
    uint8_t *s=malloc(65536);if(!s)return -1;memcpy(s,r,65536);
    ZtMpActorLife next=*life;ZtMpActorBehaviorEffects effects={0};int rc=1;
    for(unsigned i=0;i<64;i++)effects.peer[i]=ZT_MP_ACTORS;
    for(unsigned i=0;i<life->snapshot.count;i++){
        unsigned slot=life->snapshot.order[i];uint8_t *a=s+offset(slot);int remove=0;
        w(a+38,word(a+32));w(a+40,word(a+34));
        if((word(a+32)>=8192||word(a+34)>=8192||a[50]>15)&&!(word(a+4)&32u))remove=1;
        else{
            a[31]=(uint8_t)(a[31]-1u);
            if(a[31]&128u){
                uint32_t cb=lng(a+18);effects.gate.due|=bit(slot);
                if(cb==0x13298){}
                else if(peers&&cb==0x158cc){int d=debris_step(s,a,rom);if(!d){rc=0;break;}remove=d==2;effects.debris|=bit(slot);}
                else if(peers&&rom&&len>=0x14958u&&(cb==0x1aeb4||cb==0x1b97a)&&route){
                    unsigned peer;int found=zt_mp_actor_nearest(peers,life->snapshot.level,a[50],(uint16_t)word(a+32),(uint16_t)word(a+34),&peer);
                    if(found==0&&route&&route->live){a[31]++;continue;}
                    if(found!=1){rc=found;break;}
                    int d=corpse_step(s,a,rom,&peers[peer],&next,vel?&vel[peer]:NULL,&effects,slot,peer,route);if(!d){rc=0;break;}remove=d==2;effects.peer[slot]=peer;
                }
                else if(peers&&rom&&len>=0x14958u&&cb==0x1a92a&&a[52]==10&&a[53]==1&&(word(a+54)&32768u)&&route){
                    a[53]=0;if(!death_step(s,a,&next,&effects,slot,route)){rc=0;break;}
                }
                else if(peers&&rom&&len>=0x14958u&&cb==0x1a92a&&((a[52]>=8&&a[52]<=10)||(len>=0x1a324u&&a[52]<8))){
                    unsigned peer;int found=zt_mp_actor_nearest(peers,life->snapshot.level,a[50],(uint16_t)word(a+32),(uint16_t)word(a+34),&peer);
                    const ZtMpActorPeer *live_peers=route&&route->live?peers:NULL;
                    if(found==0&&live_peers){
                        next.owner_peer[slot]=0;next.owner_generation[slot]=0;
                        /* The lethal $1A92A reaction countdown/knockback does
                         * not require a living target. The timer==1 corpse
                         * branch above already handles the final conversion. */
                        if(a[52]==10&&a[53]>1&&(word(a+54)&32768u)){
                            if(!reaction_move(s,a,rom,NULL)){rc=0;break;}
                            a[53]--;a[31]=0;effects.reactions|=bit(slot);continue;
                        }
                        /* Valid NPC owners can run without a local-player proxy.
                         * On the native retarget gate $1642C returns NULL when
                         * no player is on this floor; $16084 runs the fallback. */
                        unsigned pose[4];
                        if(!(word(a+54)&32768u)&&lng(a+6)!=BUS+offset(slot)&&actor_owner(s,a,NULL,&next,NULL,pose)){
                            /* The native firing routine uses global accuracy
                             * modifiers. Use an actual living world participant
                             * for this context, not a fabricated player pose. */
                            ZtMpActorAttackPeer neutral={0};const ZtMpActorAttackPeer *profile=&neutral;
                            for(unsigned j=0;j<ZT_MP_ACTORS;j++)if(peers[j].active&&peers[j].alive&&peers[j].level==life->snapshot.level){profile=&profiles[j];break;}
                            if(a[52]<8){int d=patrol_step(s,a,rom,NULL,&next,NULL,profile,&effects,slot,ZT_MP_ACTORS,route,live_peers,vel);if(!d){rc=0;break;}remove=d==2;}
                            else if(a[52]!=10){int d=pursuit_step(s,a,rom,NULL,&next,NULL,profile,&effects,slot,ZT_MP_ACTORS,route,live_peers);if(!d){rc=0;break;}remove=d==2;}
                            else{
                                if(a[53]==1){if(!reaction_exit(s,a,NULL,&next,NULL)){rc=0;break;}effects.recovered|=bit(slot);}
                                else {if(!reaction_move(s,a,rom,NULL)){rc=0;break;}a[53]=(uint8_t)(a[53]-1u);}
                                a[31]=0;effects.reactions|=bit(slot);
                            }
                            if(remove){if(!zt_mp_pool_refresh(s,&next)||zt_mp_pool_remove(s,&next,life->snapshot.level,slot,life->generation[slot])!=1){rc=-1;break;}effects.gate.removed|=bit(slot);}
                            continue;
                        }
                        a[31]++;continue;
                    }
                    if(found!=1){rc=found;break;}
                    if(live_peers&&lng(a+6)==BUS+0x119cu){
                        unsigned k=next.owner_peer[slot];
                        if(next.owner_generation[slot]==next.generation[slot]&&k&&k<=ZT_MP_ACTORS){
                            const ZtMpActorPeer *p=&peers[k-1];
                            if(p->active&&p->alive&&p->level==life->snapshot.level&&p->floor==a[50]&&p->x<8192&&p->y<8192)peer=k-1;
                        }
                        next.owner_peer[slot]=(uint8_t)(peer+1);next.owner_generation[slot]=next.generation[slot];
                    }
                    if(a[52]<8){int d=patrol_step(s,a,rom,&peers[peer],&next,vel?&vel[peer]:NULL,profiles?&profiles[peer]:NULL,&effects,slot,peer,route,live_peers,vel);if(!d){rc=0;break;}effects.peer[slot]=peer;remove=d==2;}
                    else if(a[52]!=10){int d=pursuit_step(s,a,rom,&peers[peer],&next,vel?&vel[peer]:NULL,profiles?&profiles[peer]:NULL,&effects,slot,peer,route,live_peers);if(!d){rc=0;break;}effects.peer[slot]=peer;remove=d==2;}
                    else {if(a[53]==1){if(!reaction_exit(s,a,&peers[peer],&next,vel?&vel[peer]:NULL)){rc=0;break;}effects.recovered|=bit(slot);}
                    else {if(!reaction_move(s,a,rom,&peers[peer])){rc=0;break;}a[53]=(uint8_t)(a[53]-1u);}
                    a[31]=0;effects.reactions|=bit(slot);effects.peer[slot]=peer;}
                 }else if(peers&&route&&zt_mp_native_effects_available()&&native_actor_cb(cb)){
                    if(!zt_mp_pool_refresh(s,&next)||!native_actor_step(s,&next,slot,cb,rom,len,peers,vel,profiles,route,&effects)){rc=0;break;}
                }else{if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"actor defer level=%u slot=%u cb=%06x state=%u timer=%u floor=%u x=%u y=%u\n",life->snapshot.level,slot,cb,a[52],a[53],a[50],word(a+32),word(a+34));rc=0;break;}
            }
        }
        if(remove||lng(a+6)!=BUS+0x119cu){next.owner_peer[slot]=0;next.owner_generation[slot]=0;}
        if(remove){
            if(!zt_mp_pool_refresh(s,&next)||zt_mp_pool_remove(s,&next,life->snapshot.level,slot,life->generation[slot])!=1){rc=-1;break;}
            effects.gate.removed|=bit(slot);
        }
    }
    if(rc!=1&&getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"actor transaction rejected level=%u tick=%llu due=%016llx\n",life->snapshot.level,(unsigned long long)tick,(unsigned long long)effects.gate.due);
    if(rc==1&&!zt_mp_pool_refresh(s,&next))rc=-1;
    if(rc==1){memcpy(r,s,65536);*life=next;*clock=(ZtMpActorClock){tick,life->snapshot.level,1};*out=effects;}
    free(s);return rc;
}
int zt_mp_actor_gate_pass(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,ZtMpActorGateEffects *out){
    if(!out)return -1;
    ZtMpActorBehaviorEffects effects;int rc=actor_pass(r,life,clock,tick,NULL,0,NULL,NULL,NULL,NULL,&effects);if(rc==1)*out=effects.gate;return rc;
}
int zt_mp_actor_behavior_pass(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *out){
    if(!peers||!rom||len<0x14958u)return -1;
    return actor_pass(r,life,clock,tick,rom,len,peers,NULL,NULL,NULL,out);
}

int zt_mp_actor_behavior_pass_motion(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *out){
    if(!peers||!vel||!rom||len<0x14958u)return -1;
    return actor_pass(r,life,clock,tick,rom,len,peers,vel,NULL,NULL,out);
}

int zt_mp_actor_behavior_pass_attacks(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],const ZtMpActorAttackPeer profiles[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *out){
    if(!peers||!profiles||!rom||len<0x14958u)return -1;
    return actor_pass(r,life,clock,tick,rom,len,peers,vel,profiles,NULL,out);
}

int zt_mp_actor_behavior_pass_combat(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],const ZtMpActorAttackPeer profiles[ZT_MP_ACTORS],ZtMpActorRoute route,void *user,ZtMpActorBehaviorEffects *out){
    if(!peers||!profiles||!rom||len<0x14958u||!route)return -1;
    CombatRoute cr={route,user,0,NULL,NULL};return actor_pass(r,life,clock,tick,rom,len,peers,vel,profiles,&cr,out);
}

int zt_mp_actor_behavior_pass_live(uint8_t *r,ZtMpActorLife *life,ZtMpActorClock *clock,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],const ZtMpActorAttackPeer profiles[ZT_MP_ACTORS],ZtMpActorRoute route,void *user,ZtMpActorBehaviorEffects *out){
    if(!peers||!profiles||!rom||len<0x14958u||!route)return -1;
    CombatRoute cr={route,user,1,peers,vel};return actor_pass(r,life,clock,tick,rom,len,peers,vel,profiles,&cr,out);
}
