#include "native_noclip_r245.h"
/* Native Zero Tolerance host cheats. Original 68000 routines remain intact;
 * switches are sampled only while the game is parked at a host VBlank. */
#include "native_cheats_r165.h"
#include "native_items_r367.h"
#include "native_game_r158.h"
#include <stdio.h>
#include <string.h>

void zt_r165_cheats_defaults(ZTR165Cheats *c){ if(c)memset(c,0,sizeof *c); }
int zt_r165_cheats_load(ZTR165Cheats *c,const char *path){
    char line[96];FILE *f;
    if(!c||!path)return -1;
    f=fopen(path,"r");if(!f)return -1;
    while(fgets(line,sizeof line,f)){
        int v;
        if(sscanf(line,"infinite_health=%d",&v)==1&&(v==0||v==1))c->infinite_health=v;
        if(sscanf(line,"infinite_ammo=%d",&v)==1&&(v==0||v==1))c->infinite_ammo=v;
        if(sscanf(line,"invincibility=%d",&v)==1&&(v==0||v==1))c->invincibility=v;
        if(sscanf(line,"no_clip=%d",&v)==1&&(v==0||v==1))c->no_clip=v;
        if(sscanf(line,"infinite_items=%d",&v)==1&&(v==0||v==1))c->infinite_items=v;
    }
    return fclose(f)==0?0:-1;
}
int zt_r165_cheats_save(const ZTR165Cheats *c,const char *path){
    FILE *f;
    if(!c||!path)return -1;
    f=fopen(path,"w");if(!f)return -1;
    if(fprintf(f,"# R165 cheats; all off by default\ninfinite_health=%d\ninfinite_ammo=%d\ninvincibility=%d\nno_clip=%d\ninfinite_items=%d\n",
        !!c->infinite_health,!!c->infinite_ammo,!!c->invincibility,!!c->no_clip,!!c->infinite_items)<0){fclose(f);return -1;}
    return fclose(f)==0?0:-1;
}
/* The original damage entry $D800 tests $FF0DE2 before $D804 BEQ.
 * With the cheat active, force the original branch to its no-damage RTS
 * at $D806. This suppresses the entire pain, injury and impulse routine,
 * instead of restoring health after the fact. */
void zt_r165_skip_damage_when_invincible(ZTCpu *c){
    ZTR158Game *g=c?(ZTR158Game *)c->user:NULL;
    if(g&&g->cheats.invincibility&&zt_r164_in_gameplay(g)) c->z=0;
}
/* The original routine saved pre-hit health $FF0DE4 to $FF0DE6 at $D85E,
 * then subtracted damage at $D864. Restore it before downstream death checks.
 * Ordinary hit reaction/knockback is retained for Infinite Health alone. */
void zt_r165_restore_health_after_hit(ZTCpu *c){
    ZTR158Game *g=c?(ZTR158Game *)c->user:NULL;
    if(g&&g->cheats.infinite_health&&zt_r164_in_gameplay(g)){
        c->ram[0x0DE4]=c->ram[0x0DE6];
        c->ram[0x0DE5]=c->ram[0x0DE7];
    }
}
/* $D8CA/D8CE write *attack-generated* residual velocity $FF0DF0/F2.
 * Clear just that fresh hit impulse at $D8D2, not player movement targets,
 * normal momentum or camera position. Non-damage forces are untouched. */
void zt_r165_clear_hit_knockback(ZTCpu *c){
    ZTR158Game *g=c?(ZTR158Game *)c->user:NULL;
    if(g&&g->disable_player_knockback&&zt_r164_in_gameplay(g)){
        c->ram[0x0DF0]=c->ram[0x0DF1]=0;
        c->ram[0x0DF2]=c->ram[0x0DF3]=0;
    }
}
/* The original item structure is five (kind,quantity) 16-bit pairs at
 * FF1036..FF1049. Most weapon kinds use a 99-unit cap (ROM $11240), but
 * flamethrower kind 13 uses 10 units and shares the quarter-unit debit
 * instructions with the extinguisher. Classify weapons by kind, not capacity.
 * The game still executes the original weapon/fire effects and timers. */
int zt_r165_ammo_write_filter(ZTCpu *c,uint32_t offset,uint16_t value){
    ZTR158Game *g=c?(ZTR158Game *)c->user:NULL;
    unsigned slot,kind;uint16_t old;
    if(!g||!zt_r164_in_gameplay(g))return 0;
    if(!g->cheats.infinite_ammo&&!g->cheats.infinite_items)return 0;
    if(offset<0x1038u||offset>0x1048u||(offset-0x1038u)%4u)return 0;
    slot=(offset-0x1038u)/4u;
    kind=((uint16_t)c->ram[0x1036u+slot*4u]<<8)|c->ram[0x1037u+slot*4u];
    if(kind==0u||kind>=15u)return 0;
    old=((uint16_t)c->ram[offset]<<8)|c->ram[offset+1u];
    if(c==&g->cpu&&g->r315_real_campaign&&!c->in_irq&&g->cheats.infinite_items&&kind==4u&&(c->last_pc==0x12528u||c->last_pc==0x12900u)&&old)return 1;
    if(!g->cheats.infinite_ammo||!zt_r367_weapon(kind))return 0;
    /* R369: the shared fuel subtraction can wrap if a positive quantity
     * smaller than one quarter unit was allowed by the comparison hook.
     * Block only those real weapon fuel debits; never block a fuel pickup. */
    if(kind==13u)return c==&g->cpu&&g->r315_real_campaign&&!c->in_irq&&old&&
        (c->last_pc==0x12528u||c->last_pc==0x12900u||c->last_pc==0x10b32u);
    return value<old;
}
void zt_r165_ammo_prevent_last_round(ZTR158Game *g){
    if(!g || !g->cheats.infinite_ammo || !zt_r164_in_gameplay(g))return;

    for(unsigned i=0;i<5;i++){
        uint32_t p=0x1036u+i*4u;
        unsigned kind=((unsigned)g->ram[p]<<8)|g->ram[p+1u];
        if(kind>0u&&kind<15u&&0x11240u+2u*kind+1u<g->cpu.rom_len){
            uint32_t cap=((unsigned)g->cpu.rom[0x11240u+2u*kind]<<8)|
                          g->cpu.rom[0x11240u+2u*kind+1u];
            uint32_t amount=((unsigned)g->ram[p+2u]<<8)|g->ram[p+3u];
            /* Do not refill indiscriminately: only prevent a 1-round
             * original subtract from taking the final round. */
            if(zt_r367_weapon(kind)&&kind!=13u&&cap==0x6300u&&amount>0u&&amount<0x200u){
                g->ram[p+2u]=2u;g->ram[p+3u]=0u;
            }
        }
    }

}
int zt_r165_game_set_options(ZTR158Game *g,int health,int ammo,int invincible,
                             int no_knockback,int intro_skip){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK){pthread_mutex_unlock(&g->lock);return -1;}
    g->cheats.infinite_health=!!health;
    g->cheats.infinite_ammo=!!ammo;
    g->cheats.invincibility=!!invincible;
    g->disable_player_knockback=!!no_knockback;
    g->skip_intro_parts=!!intro_skip;
    zt_r165_ammo_prevent_last_round(g);
    pthread_mutex_unlock(&g->lock);return 0;
}

/* R245: no-clipping is applied at the original $DDB2 player displacement
 * probe, after D0/D4 contain the proposed coordinates. Keep original input,
 * momentum, tile events, and movement updates; skip only wall/corner tests.
 * Bound the camera to the interior 30x30 cells so the original renderer
 * cannot run outside the 32x32 authored map. No scratch/diagnostic CPU. */
int zt_r245_noclip_move(ZTCpu *c){
    ZTR158Game *g=c?c->user:NULL;
    if(!g||c!=&g->cpu||!g->cheats.no_clip||!zt_r164_in_gameplay(g)||c->in_irq||RD16(c,0xff0de2u))return 0;
    int x=(int16_t)c->d[0],y=(int16_t)c->d[4];
    x=zt_r245_bound_coordinate(x);
    y=zt_r245_bound_coordinate(y);
    WR16(c,0xff0decu,(unsigned)x);WR16(c,0xff0deeu,(unsigned)y);
    return 1;
}
int zt_r245_set_noclip(ZTR158Game *g,int enabled){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK){pthread_mutex_unlock(&g->lock);return -1;}
    g->cheats.no_clip=!!enabled;
    pthread_mutex_unlock(&g->lock);return 0;
}
/* Identity of the actual active player's floor, not the map being viewed.
 * $FF1028 is the local floor index; $FF28FC includes the campaign world.
 * $FF1030 is character selection and $FF1024 the current map pointer. */
static int r245_scope(const ZTR158Game *g){
    unsigned level=256u*g->ram[0x1028]+g->ram[0x1029];
    unsigned ch=256u*g->ram[0x1030]+g->ram[0x1031];
    uint32_t grid=((uint32_t)g->ram[0x1024]<<24)|((uint32_t)g->ram[0x1025]<<16)|((uint32_t)g->ram[0x1026]<<8)|g->ram[0x1027];
    return level<16u&&ch<5u&&grid==0xff7cd6u+1024u*level&&g->ram[0x28fc]<0x30u&&
        g->ram[0x0de2]==0u&&g->ram[0x0de3]==0u;
}
int zt_r245_request_kill(ZTR158Game *g){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK||!zt_r164_in_gameplay(g)||!r245_scope(g)){
        pthread_mutex_unlock(&g->lock);return -1;
    }
    g->r245_kill_pending=1;g->r245_kill_level=g->ram[0x28fc];
    g->r245_kill_character=g->ram[0x1031];g->r245_kill_grid=RD32(&g->cpu,0xff1024u);
    g->r245_kill_status=0;g->r245_kill_active=0;g->r245_kill_dormant=0;
    pthread_mutex_unlock(&g->lock);return 0;
}
/* Original $57E0C counts active actors with flags & $14 == $14 on the
 * selected floor, plus enemy markers in the grid. Use the ten actual
 * mobile descriptors ($AB0C, stride 38) to identify enemies, including
 * their paired marker/corpse tile types. $A9CE uses the same corpse
 * mapping via ROM $AA0C and the current world's inverse tile table. */
void zt_r245_service_kill(ZTR158Game *g){
    if(!g||!g->r245_kill_pending)return;
    g->r245_kill_pending=0;g->r245_kill_status=2; /* rejected unless complete */
    ZTCpu *c=&g->cpu;
    if(!r245_scope(g)||g->r245_kill_level!=g->ram[0x28fc]||g->r245_kill_character!=g->ram[0x1031]||
       g->r245_kill_grid!=RD32(c,0xff1024u)||!c->rom||c->rom_len<0xac88u)return;
    unsigned level=g->ram[0x1029],n=RD16(c,0xff24e8u),found=0,dormant=0;
    uint32_t actors[64];unsigned types[64];uint64_t seen=0;
    uint32_t a=RD32(c,0xff24eau);
    if(n>64u)return;
    for(unsigned i=0;i<n;i++){
        if(a<0xff11e8u||a>=0xff24e8u||(a-0xff11e8u)%76u)return;
        unsigned slot=(a-0xff11e8u)/76u;
        if(seen&(UINT64_C(1)<<slot))return;
        seen|=UINT64_C(1)<<slot;
        unsigned flags=RD16(c,a+4u);
        if(RD8(c,a+50u)==level&&(flags&0x14u)==0x14u){
            unsigned t;
            for(t=0;t<10u;t++){
                unsigned desc=0xab0cu+t*38u;
                if(RD8(c,a+70u)==c->rom[desc+24u]&&RD8(c,a+71u)==c->rom[desc+25u])break;
            }
            actors[found]=a;types[found++]=t; /* flag test is the original counter's authority */
        }
        a=RD32(c,a);
    }
    if(a)return;
    /* Preflight every dormant marker before changing anything. Use the
     * exact original per-world tile lookup, never an invented tile ID. */
    unsigned grid=g->r245_kill_grid&65535u;
    uint8_t replaced[1024];memcpy(replaced,g->ram+grid,sizeof replaced);
    for(unsigned i=0;i<1024u;i++){
        unsigned prop=g->ram[0x7bc6u+replaced[i]];
        for(unsigned t=0;t<10u;t++){
            unsigned desc=0xab0cu+t*38u;
            if(prop!=c->rom[desc+24u])continue;
            unsigned corpse=c->rom[0xaa0cu+prop];
            if(corpse!=c->rom[desc+25u])return;
            unsigned raw=g->ram[0x62c6u+corpse];
            if(g->ram[0x7bc6u+raw]!=corpse)return;
            replaced[i]=(uint8_t)raw;dormant++;break;
        }
    }
    /* Place a corpse in an empty cell if possible. Do not overwrite a
     * door, pickup, wall or other original map object. Unlike ordinary
     * combat this one-shot cheat does not run intermediate death effects:
     * distant enemies can otherwise despawn back into live markers. */
    static const int8_t offsets[][2]={{0,0},{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{-1,1},{1,-1},{1,1}};
    for(unsigned i=0;i<found;i++){
        a=actors[i];if(types[i]>=10u)continue;unsigned corpse=c->rom[0xab0cu+types[i]*38u+25u];
        unsigned raw=g->ram[0x62c6u+corpse];
        if(g->ram[0x7bc6u+raw]!=corpse)return;
        int x=(int16_t)RD16(c,a+32u),y=(int16_t)RD16(c,a+34u);
        if(x<0||y<0||x>=8192||y>=8192)continue;
        x>>=8;y>>=8;
        for(unsigned j=0;j<sizeof offsets/sizeof offsets[0];j++){
            int xx=x+offsets[j][0],yy=y+offsets[j][1];
            if(xx<0||xx>31||yy<0||yy>31)continue;
            unsigned cell=(unsigned)(yy*32+xx);
            if(replaced[cell]==0u){replaced[cell]=(uint8_t)raw;break;}
        }
    }
    memcpy(g->ram+grid,replaced,sizeof replaced);
    /* $13526 unlinks the object, clears flags and next, decrements count.
     * Apply the same changes as a single transaction at the loop head.
     * Keep every non-target actor and its ordering intact. */
    uint32_t link=0xff24eau;
    a=RD32(c,link);
    while(a){
        uint32_t next=RD32(c,a);unsigned remove=0;
        for(unsigned i=0;i<found;i++)if(actors[i]==a){remove=1;break;}
        if(remove){WR32(c,link,next);WR16(c,a+4u,0u);WR32(c,a,0u);}
        else link=a;
        a=next;
    }
    WR16(c,0xff24e8u,n-found);
    g->r245_kill_active=found;g->r245_kill_dormant=dormant;g->r245_kill_status=1;
}
