#define _POSIX_C_SOURCE 200809L
#include "zt_mp_mode.h"
#include "zt_mp_lifecycle.h"
#include "zt_mp_hud.h"
#include "zt_mp_live_audio.h"
#include "zt_mp_boot.h"
#include "zt_mp_spawn.h"
#include "zt_mp_gameplay.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>
#include "port.h"
/* Native simulation helpers retained as reference-compatible primitives;
 * ownership, scheduling and presentation now belong to the main game host. */
#define RAM 65536u
#define GRID 0x7cd6u
#define MAXW 640u
#define MAXH 448u
typedef struct {
    ZtMpArmedDriver driver; /* armed coordinator casts the user pointer */
    int expanded; ZTR160Enhancements enhancements;
    ZTR158Game *source,*templates[5]; unsigned level,floor; uint8_t used[1024];
    ZtMpRenderView view[4]; ZTR158Pose previous[36]; uint8_t previous_floor[36],previous_level[36],previous_alive[36]; int smooth;double alpha;
    uint32_t pixels[4][320*224]; unsigned kick_phase[36]; int zoom[4]; const ZtMpSession *session;
} MatchWorld;
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}

static int level_new(void*u,unsigned l,void**out){MatchWorld*h=u;if(l!=h->level)return 0;ZtMpCombatWorld*w=calloc(1,sizeof *w);if(!w)return 0;w->ram=malloc(RAM);if(!w->ram){free(w);return 0;}w->deathmatch=h->driver.deathmatch;memcpy(w->ram,h->source->head_ram,RAM);if(!zt_mp_pool_refresh(w->ram,&w->life)){free(w->ram);free(w);return 0;}*out=w;return 1;}
static void level_free(void*u,void*p){(void)u;ZtMpCombatWorld*w=p;free(w->ram);free(w);}
static int member_new(void*u,unsigned i,unsigned c,void**out){MatchWorld*h=u;(void)i;if(c>=5||!h->templates[c])return 0;ZtMpCombatMember*m=calloc(1,sizeof *m);if(!m)return 0;m->ram=malloc(RAM);if(!m->ram){free(m);return 0;}memcpy(m->ram,h->templates[c]->head_ram,RAM);m->alive=1;
    if(h->expanded){m->bank=calloc(1,sizeof *m->bank);if(!m->bank||zt_native_import(m->bank,m->ram,RAM,h->driver.base.rom,h->driver.base.len)){free(m->bank);free(m->ram);free(m);return 0;}m->bank->bank.cursor.first=(uint8_t)((m->bank->bank.cursor.selected+13u)%15u);if(zt_native_publish(m->bank,m->ram,RAM,h->driver.base.rom,h->driver.base.len)){free(m->bank);free(m->ram);free(m);return 0;}m->ram[0x1051]=255;}
    *out=m;return 1;}
static void member_free(void*u,void*p){(void)u;ZtMpCombatMember*m=p;free(m->bank);free(m->ram);free(m);}
static int attach(void*u,void*wld,unsigned i,void*p){
    MatchWorld*h=u;ZtMpCombatWorld*w=wld;ZtMpCombatMember*m=p;unsigned grid=GRID+1024*h->floor;uint8_t*r=m->ram;unsigned orig=(word(r,0xdee)>>8)*32+(word(r,0xdec)>>8),best;
    uint8_t used[1024];memcpy(used,h->used,sizeof used);
    for(unsigned k=0;k<w->life.snapshot.count;k++){const uint8_t*a=w->life.snapshot.record[w->life.snapshot.order[k]];unsigned x=word(a,32),y=word(a,34);if(a[50]==h->floor&&x<8192&&y<8192)used[(y>>8)*32+(x>>8)]=2;}
    if(!zt_mp_spawn_native(w->ram,h->driver.base.rom,h->driver.base.len,h->floor,used,orig,h->driver.deathmatch,1,&best)){fprintf(stderr,"MP spawn rejected: member=%u seed=%u floor=%u property=%u\n",i,orig,h->floor,orig<1024?w->ram[0x7bc6+w->ram[grid+orig]]:255);return 0;}
    h->used[best]=1;put(r,0xdec,256*(best%32)+128);put(r,0xdee,256*(best/32)+128);lng(r,0x1024,0xff0000+grid);lng(r,0xe12,0xff0000+grid+best);lng(r,0xe16,0xff0000+grid+best);
    unsigned heading=(word(r,0xe04)+128*i)&511;put(r,0xe04,heading);put(r,0xe00,word(h->driver.base.rom,0x8124+4*heading));put(r,0xe02,word(h->driver.base.rom,0x8126+4*heading));r[0x2e]=r[0x32]=0;
    static const unsigned reset[]={0xdf0,0xdf2,0xe1a,0xe1c,0xe20,0xe24,0xe26,0xe28,0xe2a,0xe2c,0xe2e,0xe30,0xe32,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e,0x1170};for(unsigned j=0;j<sizeof reset/sizeof *reset;j++)put(r,reset[j],0);return 1;
}
static void detach(void*u,void*wld,unsigned i,void*p){(void)u;(void)wld;(void)i;(void)p;}
static int render(void*u,void*w,unsigned id,void*p,unsigned viewer,ZtMpFrame*out){
    MatchWorld*h=u;unsigned c=word(((ZtMpCombatMember*)p)->ram,0x1030);const ZtMpCombatMember *roster[36]={0};
    if(!h->session||id>=36||viewer>=4||c>=5||!h->templates[c])return 0;
    unsigned level=h->session->level[id];uint64_t members=h->session->worlds[level].members;
    for(unsigned i=0;i<36;i++)if(members&(UINT64_C(1)<<i))roster[i]=h->session->actors[i];
    ZtMpCombatMember *subject=p;ZTR158Pose pose;
    const ZTR158Pose *previous=h->smooth&&(!subject->alive||h->previous_alive[id])&&h->previous_floor[id]==subject->ram[0x1029]&&h->previous_level[id]==level?&h->previous[id]:NULL;
    zt_mp_camera_visual_pose(subject->ram,previous,h->alpha,&pose);
    ZtMpRenderView *meta=&h->view[viewer];meta->subject=id;meta->level=level;meta->floor=subject->ram[0x1029];meta->tick=h->session->ticks;meta->kick_phase=h->kick_phase[id];
    int ok=zt_mp_hud_frame_roster_view(&h->enhancements,h->templates[c],w,p,word(((ZtMpCombatWorld*)w)->ram,0xeb6),h->zoom[viewer],&((ZtMpCombatWorld*)w)->result.weapons[id],roster,members,h->pixels[viewer],out,meta,&pose);
    return ok;
}

typedef struct {unsigned ready,selected,released,previous,accepted,frozen;uint32_t frame[320*224];} DmChoice;
typedef struct {
    ZTR158Game *game;
    ZtMpSuccession *sequence;
    unsigned available, roster_fields, released;
    struct zt_native_bank bank;
} PrivateSuccessor;

struct ZtMpMode {
    MatchWorld world;
    ZtMpSession session;
    ZtMpLifecycle *life;
    ZtMpLiveAudio audio;
    ZtMpSpyLatch spy[4];
    uint32_t *frame;
    unsigned width,height,humans;
    unsigned cheats[ZT_MP_ACTORS];
    int audio_on;
    unsigned audio_options, audio_options_valid;
    ZTR158Game *ending; /* private native completion sequence, host-clocked */
    unsigned ending_released, defeat;
    PrivateSuccessor successors[36];
    DmChoice dm_choice[4];
    ZtMpRegionSequence *region_sequence;
    unsigned region_member;
    struct zt_native_bank region_bank;
    unsigned retired_characters[36];
    uint64_t succession_blocked,successor_release;
    ZTR158Game *retained_audio; /* parked audio owner after region handoff */
    unsigned subframe;
    uint32_t character_rng;
    ZtMpCommand pending[36];
    uint64_t moved,fired;
};
void zt_mp_mode_stop(ZtMpMode *m){
    if(!m)return;
    fprintf(stderr,"MP MODE END ticks=%llu moved=%llx fired=%llx\n",(unsigned long long)m->session.ticks,(unsigned long long)m->moved,(unsigned long long)m->fired);
    for(unsigned i=0;i<36;i++){PrivateSuccessor *p=&m->successors[i];if(p->sequence)zt_mp_boot_successor_free(p->sequence);if(p->game){zt_r158_game_stop(p->game);free(p->game);}}
    if(m->region_sequence)zt_mp_boot_region_free(m->region_sequence);
    if(m->ending){zt_r158_game_stop(m->ending);free(m->ending);}
    zt_mp_lifecycle_free(m->life);zt_mp_stop(&m->session);
    for(unsigned c=0;c<5;c++)if(m->world.templates[c]){zt_r158_game_stop(m->world.templates[c]);free(m->world.templates[c]);}
    if(m->retained_audio){zt_r158_game_stop(m->retained_audio);free(m->retained_audio);}
    free(m->frame);free(m);
}
/* This is the current native retail backend, NOT a size-based campaign selector.
 * The June prototype is also 2 MiB. Reject it before touching retail offsets.
 * Future campaign profiles must supply supported native callbacks to the same
 * multiplayer coordinator, rather than bypass this boundary. */
int zt_mp_mode_supports_rom(const uint8_t *rom,size_t n){
    unsigned char digest[SHA256_DIGEST_LENGTH];char hex[2*SHA256_DIGEST_LENGTH+1];
    if(!rom||n!=2097152u||!SHA256(rom,n,digest))return 0;
    for(size_t i=0;i<sizeof digest;i++)snprintf(hex+2*i,3,"%02x",digest[i]);
    return !strcmp(hex,ZT_RETAIL_SHA256);
}
ZtMpMode *zt_mp_mode_start(const uint8_t *rom,size_t n,const ZtMpSetup *requested,int expanded,int device,int volume,int muted){
    if(!requested||!zt_mp_mode_supports_rom(rom,n))return NULL;
    ZtMpSetup setup=*requested;zt_mp_validate(&setup);
    if(!setup.enabled||setup.humans+setup.bots<2)return NULL;
    ZtMpMode *m=calloc(1,sizeof *m);if(!m)return NULL;
    MatchWorld *h=&m->world;h->expanded=expanded;m->humans=setup.humans;
    /* Do not open a second PCM capture while initializing native templates. */
    char *wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL;
    char *trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if((getenv("ZT_AUDIO_WAV")&&!wav)||(getenv("ZT_Z80_TRACE")&&!trace)){free(wav);free(trace);free(m);return NULL;}
    unsetenv("ZT_AUDIO_WAV");unsetenv("ZT_Z80_TRACE");
    int ok=0;const char *stage="native boot";
    m->character_rng=zt_mp_character_seed();
    unsigned all_templates=setup.deathmatch&&setup.deathmatch_character_select;
    for(unsigned i=0;i<setup.bots;i++)if(setup.character[4+i]==ZT_MP_RANDOM_CHARACTER)all_templates=1;
    for(unsigned i=0;i<setup.humans+setup.bots+(all_templates?5u:0u);i++){
        unsigned c=i>=setup.humans+setup.bots?i-setup.humans-setup.bots:setup.character[i<setup.humans?i:4+i-setup.humans];
        if(c==ZT_MP_RANDOM_CHARACTER||h->templates[c])continue;
        ZTR158Game *t=calloc(1,sizeof *t);if(!t)goto done;
        h->templates[c]=t;
        if(!zt_mp_boot_match(t,rom,n,setup.level,c))goto done;
        if(!h->source)h->source=t;
    }
    stage="template validation";
    ZTR158Game *g=h->source;
    if(!g||!g->head_valid||g->head_ram[0x28fc]!=setup.level||g->head_ram[0x1029]>=16)goto done;
    h->driver=(ZtMpArmedDriver){{rom,n,zt_mp_combat_native_hit,NULL},setup.humans,setup.deathmatch,NULL};h->level=setup.level;h->floor=g->head_ram[0x1029];
    for(unsigned c=0;c<5;c++)if(h->templates[c]&&h->templates[c]->head_ram[0x1029]!=h->floor)goto done;
    ZtMpBackend ops={level_new,level_free,member_new,member_free,attach,detach,zt_mp_armed_coordinator_tick,render};
    stage="world and participant attachment";
    if(!zt_mp_start(&m->session,&setup,&ops,h))goto done;
    h->session=&m->session;
    m->session.tick_hz=15;
    stage="lifecycle";
    m->life=zt_mp_lifecycle_create(&m->session,45);
    if(!m->life||!zt_mp_lifecycle_spawn_stage(m->life,zt_mp_native_effects_available()?zt_mp_spawn_enemies:zt_mp_spawn_soldiers))goto done;
    stage="first native viewport";
    m->width=setup.humans==1?320:640;m->height=setup.humans<=2?224:448;
    m->frame=malloc((size_t)m->width*m->height*sizeof *m->frame);
    if(!m->frame||!zt_mp_render(&m->session,m->frame,m->width,m->height,m->width))goto done;
    m->audio_on=zt_mp_live_audio_init(&m->audio,g,getenv("ZT_MP_AUDIO_WAV"),device);
    g->audio.volume=volume;g->audio.muted=muted;
    ok=1;
done:
    if(wav){setenv("ZT_AUDIO_WAV",wav,1);free(wav);}if(trace){setenv("ZT_Z80_TRACE",trace,1);free(trace);}
    if(!ok){fprintf(stderr,"MP startup rejected: map=%u stage=%s\n",setup.level,stage);zt_mp_mode_stop(m);return NULL;}
    fprintf(stderr,"MP MODE READY map=%u floor=%u humans=%u bots=%u\n",h->level,h->floor,setup.humans,setup.bots);return m;
}
/* R495: build the complete native region handoff on disposable workers.
 * Do not run a new multiplayer match: existing session, actors, score,
 * lifecycle, Spycam and clocks remain owned by the same host. Original
 * $1A40/$102C runs in an isolated worker for each private inventory.
 * Only the primary candidate supplies the new authoritative shared map.
 * R501 may supply the already acknowledged visible native worker. */
static int campaign_advance_prepared(ZtMpMode *m,ZTR158Game **prepared,unsigned prepared_id,unsigned prepared_fields){
    MatchWorld *h=&m->world;ZtMpSession *s=&m->session;unsigned old=h->level,next=(old/16+1)*16,n=s->setup.humans+s->setup.bots;
    if(s->setup.deathmatch||old>=32||next>=48||s->worlds[next].context||!s->worlds[old].context||s->worlds[old].members!=((UINT64_C(1)<<n)-1))return 0;
    ZtMpCombatWorld *oldw=s->worlds[old].context;
    if(oldw->pending_transition.branch!=ZT_MP_TRANSITION_CAMPAIGN||!oldw->pending_transition.request)return 0;
    unsigned living=0;for(unsigned i=0;i<n;i++)living+=((ZtMpCombatMember*)s->actors[i])->alive!=0;
    if(!living)return 0;
    MatchWorld *stage=calloc(1,sizeof *stage);ZtMpCombatWorld *w=calloc(1,sizeof *w);ZtMpCombatMember candidate[36]={0};ZTR158Game *worker=NULL;uint8_t *seed=malloc(RAM);uint32_t *frame=malloc((size_t)m->width*m->height*sizeof *frame);
    int ok=0;const char *why="allocation";unsigned fields=0;
    if(!stage||!w||!seed||!frame||!(w->ram=malloc(RAM)))goto done;
    stage->driver=h->driver;stage->expanded=h->expanded;stage->enhancements=h->enhancements;stage->level=next;memcpy(stage->zoom,h->zoom,sizeof stage->zoom);
    /* Suppress optional native trace/capture outputs on temporary workers. */
    char *wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL,*trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if((getenv("ZT_AUDIO_WAV")&&!wav)||(getenv("ZT_Z80_TRACE")&&!trace)){free(wav);free(trace);goto done;}
    unsetenv("ZT_AUDIO_WAV");unsetenv("ZT_Z80_TRACE");
    for(unsigned i=0;i<n;i++){
        ZtMpCombatMember *a=s->actors[i];unsigned c=word(a->ram,0x1030),vblanks=0;
        why="native loader";if(c>=5||s->level[i]!=old||a->ram[0x28fc]!=old)goto restore_env;
        if(a->bank){candidate[i].bank=malloc(sizeof *candidate[i].bank);if(!candidate[i].bank)goto restore_env;}
        if(prepared&&*prepared&&i==prepared_id){
            worker=*prepared;*prepared=NULL;vblanks=prepared_fields;
            if(a->bank)*candidate[i].bank=m->region_bank;
        }else{
            worker=calloc(1,sizeof *worker);if(!worker||!zt_mp_boot_match(worker,h->driver.base.rom,h->driver.base.len,old,c))goto restore_env;
            memcpy(seed,a->ram,RAM);put(seed,0xde2,0);if(!a->alive)put(seed,0xde4,100);
            if(!zt_mp_boot_advance(worker,seed,a->bank,candidate[i].bank,&vblanks))goto restore_env;
        }
        fields+=vblanks;
        why="shared actor initialization";
        if(!stage->source){stage->source=worker;stage->floor=worker->head_ram[0x1029];memcpy(w->ram,worker->head_ram,RAM);if(!zt_mp_pool_refresh(w->ram,&w->life))goto restore_env;}
        if(stage->floor!=worker->head_ram[0x1029])goto restore_env;
        why="private inventory restore";
        candidate[i].ram=malloc(RAM);if(!candidate[i].ram)goto restore_env;memcpy(candidate[i].ram,worker->head_ram,RAM);candidate[i].alive=1;
        if(a->bank&&zt_native_sync(candidate[i].bank,candidate[i].ram,RAM))goto restore_env;
        why="region spawn";if(!attach(stage,w,i,&candidate[i]))goto restore_env;
        if(!a->alive){candidate[i].alive=0;memcpy(candidate[i].ram+0xde2,a->ram+0xde2,6);put(candidate[i].ram,0x1072,0);}
        if(!stage->templates[c]){stage->templates[c]=worker;worker=NULL;}else{zt_r158_game_stop(worker);free(worker);worker=NULL;}
    }
    why="staged render";
    {ZtMpSession shadow=*s;shadow.user=stage;shadow.setup.level=next;shadow.worlds[next]=(ZtMpWorld){w,s->worlds[old].members,s->worlds[old].ticks};shadow.worlds[old]=(ZtMpWorld){0};
     for(unsigned i=0;i<n;i++){shadow.level[i]=next;shadow.actors[i]=&candidate[i];}stage->session=&shadow;
     if(!zt_mp_render(&shadow,frame,m->width,m->height,m->width))goto restore_env;
     stage->session=NULL;}
    /* No allocations or fallible operations from here through commit. */
    for(unsigned i=0;i<n;i++){ZtMpCombatMember *a=s->actors[i];memcpy(a->ram,candidate[i].ram,RAM);if(a->bank)*a->bank=*candidate[i].bank;a->alive=candidate[i].alive;s->level[i]=next;}
    s->worlds[next]=(ZtMpWorld){w,s->worlds[old].members,s->worlds[old].ticks};w=NULL;s->worlds[old]=(ZtMpWorld){0};s->setup.level=next;level_free(h,oldw);
    for(unsigned c=0;c<5;c++){
        ZTR158Game *previous=h->templates[c];h->templates[c]=stage->templates[c];stage->templates[c]=NULL;
        if(previous){if(previous==m->audio.game)m->retained_audio=previous;else{zt_r158_game_stop(previous);free(previous);}}
    }
    h->source=stage->source;h->level=next;h->floor=stage->floor;memcpy(h->used,stage->used,sizeof h->used);memset(h->previous_alive,0,sizeof h->previous_alive);memset(h->kick_phase,0,sizeof h->kick_phase);
    memcpy(h->view,stage->view,sizeof h->view);memcpy(m->frame,frame,(size_t)m->width*m->height*sizeof *frame);
    ok=1;fprintf(stderr,"MP REGION COMMIT %u -> %u tick=%llu participants=%u native_fields=%u\n",old,next,(unsigned long long)s->ticks,n,fields);
restore_env:
    if(wav){setenv("ZT_AUDIO_WAV",wav,1);free(wav);}if(trace){setenv("ZT_Z80_TRACE",trace,1);free(trace);}
done:
    if(!ok)fprintf(stderr,"MP region staging rejected: %u -> %u stage=%s (old session retained)\n",old,next,why);
    if(worker){zt_r158_game_stop(worker);free(worker);}
    if(stage){for(unsigned c=0;c<5;c++)if(stage->templates[c]){zt_r158_game_stop(stage->templates[c]);free(stage->templates[c]);}free(stage);}
    if(w){free(w->ram);free(w);}for(unsigned i=0;i<n;i++){free(candidate[i].ram);free(candidate[i].bank);}free(seed);free(frame);return ok;
}
static int __attribute__((unused)) campaign_advance(ZtMpMode*m){return campaign_advance_prepared(m,NULL,0,0);}
/* R504: every participant has their own original five-character roster.
 * Duplicate selections across participants are legal, retirement is private. */
static unsigned campaign_reserves(ZtMpMode *m,unsigned id){
    ZtMpCombatMember *a=m->session.actors[id];if(!a)return 0;
    unsigned c=word(a->ram,0x1030);if(c>=5)return 0;
    if(!a->alive)m->retired_characters[id]|=1u<<c;
    for(unsigned j=0;j<5;j++)a->ram[0x28ec+j]=(uint8_t)(!(m->retired_characters[id]&(1u<<j)));
    return 31u&~(m->retired_characters[id]|(1u<<c));
}
static int campaign_succession_active(const ZtMpMode*m){
    for(unsigned i=0;i<36;i++)if(m->successors[i].sequence&&m->successors[i].available)return 1;
    return 0;
}
static void succession_audio_move(ZTR158Game *from,ZTR158Game *to){
    to->audio.volume=from->audio.volume;to->audio.muted=from->audio.muted;
    if(from->audio.wav){to->audio.wav=from->audio.wav;to->audio.wav_frames=from->audio.wav_frames;from->audio.wav=NULL;from->audio.wav_frames=0;}
    if(from->audio.device_ok){zt_audio_close_device(&from->audio);if(!zt_audio_open_device(&to->audio))fprintf(stderr,"MP succession audio device unavailable; synthesis remains active\n");}
}
/* One shared checkpoint for the first surviving participant. The old
 * world remains parked until every private candidate has validated. */
static int campaign_region_begin(ZtMpMode*m){
    unsigned id=0;while(id<36){ZtMpCombatMember*a=m->session.actors[id];if(a&&a->alive)break;id++;}
    if(id==36||m->ending)return 0;
    ZtMpCombatMember*a=m->session.actors[id];ZTR158Game*g=calloc(1,sizeof *g);if(!g)return 0;
    char *wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL,*trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if((getenv("ZT_AUDIO_WAV")&&!wav)||(getenv("ZT_Z80_TRACE")&&!trace)){free(wav);free(trace);free(g);return 0;}
    unsetenv("ZT_AUDIO_WAV");unsetenv("ZT_Z80_TRACE");
    int ok=zt_mp_boot_match(g,m->world.driver.base.rom,m->world.driver.base.len,m->world.level,word(a->ram,0x1030));
    if(wav){setenv("ZT_AUDIO_WAV",wav,1);free(wav);}if(trace){setenv("ZT_Z80_TRACE",trace,1);free(trace);}
    ZtMpRegionSequence *seq=ok?zt_mp_boot_region_begin(g,a->ram,a->bank):NULL;
    if(!seq){zt_r158_game_stop(g);free(g);return 0;}
    succession_audio_move(m->audio.game?m->audio.game:m->world.source,g);
    m->region_sequence=seq;m->region_member=id;m->ending=g;m->ending_released=0;
    memset(m->pending,0,sizeof m->pending);memset(m->world.view,0,sizeof m->world.view);
    fprintf(stderr,"MP CHECKPOINT START member=%u region=%u tick=%llu\n",id,m->world.level,(unsigned long long)m->session.ticks);return 1;
}
static int campaign_region_vblank(ZtMpMode*m,const ZtMpCommand cmd[36]){
    unsigned down=0;for(unsigned i=0;i<m->humans;i++)down|=cmd[i].pad&16u;
    if(!down)m->ending_released=1;
    ZtMpCombatMember*a=m->session.actors[m->region_member];
    int rc=zt_mp_boot_region_field(m->region_sequence,m->ending_released&&down?128u:0,a->bank?&m->region_bank:NULL);
    if(rc==1)return 1;
    unsigned fields=zt_mp_boot_region_fields(m->region_sequence);ZTR158Game*g=m->ending;
    succession_audio_move(g,m->audio.game?m->audio.game:m->world.source);
    zt_mp_boot_region_free(m->region_sequence);m->region_sequence=NULL;m->ending=NULL;m->ending_released=0;m->subframe=0;
    memset(m->pending,0,sizeof m->pending);memset(m->world.view,0,sizeof m->world.view);
    int ok=rc==2&&campaign_advance_prepared(m,&g,m->region_member,fields);
    if(g){zt_r158_game_stop(g);free(g);}
    if(!ok){fprintf(stderr,"MP CHECKPOINT rejected; old world retained\n");return -1;}
    return 1;
}
static int campaign_succession_begin(ZtMpMode *m,unsigned id,unsigned available){
    ZtMpCombatMember *a=m->session.actors[id];ZtMpCombatWorld *w=m->session.worlds[m->world.level].context;
    ZTR158Game *g=calloc(1,sizeof *g);uint8_t *seed=malloc(RAM);
    char *wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL,*trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if(!g||!seed||(getenv("ZT_AUDIO_WAV")&&!wav)||(getenv("ZT_Z80_TRACE")&&!trace)){free(g);free(seed);free(wav);free(trace);return 0;}
    memcpy(seed,a->ram,RAM);memcpy(seed+0x7bc6,w->ram+0x7bc6,0x110+16*1024);memcpy(seed+0x272a,w->ram+0x272a,8);
    unsetenv("ZT_AUDIO_WAV");unsetenv("ZT_Z80_TRACE");
    int ok=zt_mp_boot_match(g,m->world.driver.base.rom,m->world.driver.base.len,m->world.level,word(a->ram,0x1030));
    if(wav){setenv("ZT_AUDIO_WAV",wav,1);free(wav);}if(trace){setenv("ZT_Z80_TRACE",trace,1);free(trace);}
    ZtMpSuccession *s=ok?zt_mp_boot_successor_begin(g,seed,a->bank,available):NULL;free(seed);
    if(!s){zt_r158_game_stop(g);free(g);return 0;}
    /* Private native VDP/audio runtime. Do not steal the shared audio device
     * or reset other participants' input queues. */
    m->successors[id]=(PrivateSuccessor){.game=g,.sequence=s,.available=available};
    m->pending[id]=(ZtMpCommand){0};
    if(id<m->humans){memset(&m->world.view[id],0,sizeof m->world.view[id]);m->session.spy[id]=id;}
    fprintf(stderr,"MP SUCCESSION START member=%u character=%u eligible=%02x tick=%llu\n",id,word(a->ram,0x1030),available,(unsigned long long)m->session.ticks);return 1;
}
static void campaign_succession_close(ZtMpMode *m,unsigned id){
    PrivateSuccessor *p=&m->successors[id];
    zt_mp_boot_successor_free(p->sequence);
    if(p->game){unsigned c=word(p->game->head_ram,0x1030);
        if(c>=5||m->world.templates[c]!=p->game){zt_r158_game_stop(p->game);free(p->game);}}
    memset(p,0,sizeof *p);m->pending[id]=(ZtMpCommand){0};
    if(id<m->humans)memset(&m->world.view[id],0,sizeof m->world.view[id]);
}
static int campaign_succession_commit(ZtMpMode *m,unsigned id){
    PrivateSuccessor *p=&m->successors[id];
    MatchWorld *h=&m->world;ZtMpSession *s=&m->session;ZTR158Game *g=p->game;
    unsigned c=word(g->head_ram,0x1030),floor=g->head_ram[0x1029];
    ZtMpCombatMember *a=s->actors[id];ZtMpCombatWorld *w=s->worlds[h->level].context;
    if(!a||a->alive||c>=5||floor>=16||!(p->available&(1u<<c)))return 0;
    unsigned x=word(g->head_ram,0xdec),y=word(g->head_ram,0xdee),best,grid=GRID+1024*floor;
    if(x>=8192||y>=8192)return 0;
    uint8_t used[1024]={0};
    for(unsigned i=0;i<36;i++){ZtMpCombatMember *p=s->actors[i];if(p&&p->alive&&p->ram[0x1029]==floor)used[(word(p->ram,0xdee)>>8)*32+(word(p->ram,0xdec)>>8)]=1;}
    for(unsigned j=0;j<w->life.snapshot.count;j++){const uint8_t *r=w->life.snapshot.record[w->life.snapshot.order[j]];if(r[50]==floor&&word(r,32)<8192&&word(r,34)<8192)used[(word(r,34)>>8)*32+(word(r,32)>>8)]=2;}
    if(!zt_mp_spawn_native(w->ram,h->driver.base.rom,h->driver.base.len,floor,used,(y>>8)*32+(x>>8),0,1,&best))return 0;
    uint8_t *r=malloc(RAM);MatchWorld *stage=malloc(sizeof *stage);ZtMpCombatWorld *preview=malloc(sizeof *preview);
    if(!r||!stage||!preview){free(r);free(stage);free(preview);return 0;}
    memcpy(r,g->head_ram,RAM);memcpy(r+0x7bc6,w->ram+0x7bc6,0x110+16*1024);memcpy(r+0x272a,w->ram+0x272a,8);memcpy(r+0x2732,a->ram+0x2732,0x27cc-0x2732);put(r,0xdec,(best%32)*256+128);put(r,0xdee,(best/32)*256+128);lng(r,0x1024,0xff0000u+grid);lng(r,0xe12,0xff0000u+grid+best);lng(r,0xe16,0xff0000u+grid+best);r[0x2e]=r[0x32]=0;put(r,0x1072,0);
    for(unsigned j=0;j<5;j++)r[0x28ec+j]=(uint8_t)(!(m->retired_characters[id]&(1u<<j)));
    ZtMpCombatMember candidate={r,a->bank?&p->bank:NULL,1};
    /* Validate the candidate HUD/scene using scratch metadata. Do not
     * overwrite a live weapon journal or active character template. */
    int ok=!candidate.bank||!zt_native_sync(candidate.bank,r,RAM);
    if(ok){*stage=*h;*preview=*w;ZtMpSession shadow=*s;stage->session=&shadow;shadow.user=stage;shadow.actors[id]=&candidate;shadow.worlds[h->level].context=preview;if(!stage->templates[c])stage->templates[c]=g;stage->previous_alive[id]=0;stage->kick_phase[id]=0;
        memset(&preview->result.weapons[id],0,sizeof preview->result.weapons[id]);memset(&preview->result.kicks[id],0,sizeof preview->result.kicks[id]);preview->radio_valid[id]=0;preview->radio_voice[id]=(ZtMpRadioVoice){0};
        /* Render the replaced player even if nobody is currently spying it. */
        ZtMpFrame f;ok=render(stage,preview,id,&candidate,0,&f);}
    if(ok){memcpy(a->ram,r,RAM);if(a->bank)*a->bank=p->bank;a->alive=1;if(!h->templates[c])h->templates[c]=g;s->setup.character[id<m->humans?id:4+id-m->humans]=c;
        h->previous_alive[id]=0;h->kick_phase[id]=0;memset(&w->bot_nav[id],0,sizeof w->bot_nav[id]);memset(&w->result.weapons[id],0,sizeof w->result.weapons[id]);memset(&w->result.kicks[id],0,sizeof w->result.kicks[id]);w->radio_valid[id]=0;w->radio_voice[id]=(ZtMpRadioVoice){0};
        fprintf(stderr,"MP SUCCESSION COMMIT member=%u character=%u floor=%u cell=%u tick=%llu native_fields=%u\n",id,c,floor,best,(unsigned long long)s->ticks,zt_mp_boot_successor_fields(p->sequence));}
    free(r);free(stage);free(preview);return ok;
}
static void campaign_succession_vblank(ZtMpMode *m,unsigned id,const ZtMpCommand cmd[36]){
    PrivateSuccessor *p=&m->successors[id];unsigned pad=0;
    if(!p->available){unsigned d=cmd[id].pad&16u;if(!d)p->released=1;if(p->released&&d)pad=128;}
    else if(zt_mp_boot_successor_roster(p->sequence)){
        unsigned f=p->roster_fields++;
        if(id<m->humans){unsigned d=cmd[id].pad&16u?128u:0;d|=(cmd[id].forward>0||(cmd[id].pad&0xc3u)==1u)?1u:0;d|=(cmd[id].forward<0||(cmd[id].pad&0xc3u)==2u)?2u:0;
            if(!d)p->released=1;
            if(p->released)pad=d;
        }else if(f%60>=30&&f%60<38){unsigned ch=word(p->game->ram,0x1030);pad=ch<5&&(p->available&(1u<<ch))?128:1;}
    }
    ZtMpCombatMember *a=m->session.actors[id];int rc=zt_mp_boot_successor_field(p->sequence,pad,a->bank?&p->bank:NULL);
    if(rc==1)return;
    int ok=rc==2&&campaign_succession_commit(m,id);
    if(ok)m->successor_release|=UINT64_C(1)<<id;
    if(rc==3&&!p->available){m->succession_blocked|=UINT64_C(1)<<id;campaign_succession_close(m,id);return;}
    if(!ok){m->succession_blocked|=UINT64_C(1)<<id;fprintf(stderr,"MP succession rejected member=%u stage=%d; existing shared world retained\n",id,rc);}
    campaign_succession_close(m,id);
}
int zt_mp_mode_private_successor(const ZtMpMode*m,unsigned viewer){return m&&viewer<m->humans&&m->successors[viewer].sequence!=NULL;}
int zt_mp_mode_successor_viewer(const ZtMpMode*m){if(m)for(unsigned i=0;i<m->humans;i++)if(zt_mp_mode_private_successor(m,i))return (int)i;return -1;}
/* Native terminal screens are shared. Use the first surviving participant
 * for completion, or the last newly defeated participant for defeat.
 * Never advance the old world while the terminal screen runs. */
static int campaign_terminal(ZtMpMode *m,int defeat){
    if(m->ending||(!defeat&&m->world.level<32)||m->session.setup.deathmatch)return 0;
    ZtMpCombatMember *a=NULL;
    if(defeat)for(unsigned i=0;i<36;i++){ZtMpCombatMember *p=m->session.actors[i];if(p&&!p->alive&&m->world.previous_alive[i]){a=p;break;}}
    if(!a)for(unsigned i=0;i<36;i++){ZtMpCombatMember *p=m->session.actors[i];if(p&&(defeat||p->alive)){a=p;break;}}
    if(!a)return 0;
    ZTR158Game *g=calloc(1,sizeof *g);if(!g)return 0;
    char *wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL,*trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if((getenv("ZT_AUDIO_WAV")&&!wav)||(getenv("ZT_Z80_TRACE")&&!trace)){free(wav);free(trace);free(g);return 0;}
    unsetenv("ZT_AUDIO_WAV");unsetenv("ZT_Z80_TRACE");
    int ok=zt_mp_boot_match(g,m->world.driver.base.rom,m->world.driver.base.len,m->world.level,word(a->ram,0x1030))&&(defeat?zt_mp_boot_defeat_start(g):zt_mp_boot_finish_start(g,a->ram,a->bank));
    if(wav){setenv("ZT_AUDIO_WAV",wav,1);free(wav);}if(trace){setenv("ZT_Z80_TRACE",trace,1);free(trace);}
    if(!ok){zt_r158_game_stop(g);free(g);return 0;}
    ZTR158Game *old=m->audio.game?m->audio.game:m->world.source;
    g->audio.volume=old->audio.volume;g->audio.muted=old->audio.muted;
    /* Continue the same optional MP PCM capture; both owners are parked. */
    if(old->audio.wav){g->audio.wav=old->audio.wav;g->audio.wav_frames=old->audio.wav_frames;old->audio.wav=NULL;old->audio.wav_frames=0;}
    if(old->audio.device_ok){zt_audio_close_device(&old->audio);if(!zt_audio_open_device(&g->audio))fprintf(stderr,"MP ending audio device unavailable; synthesis remains active\n");}
    m->ending=g;m->defeat=!!defeat;memset(m->pending,0,sizeof m->pending);memset(m->world.view,0,sizeof m->world.view);
    fprintf(stderr,"MP CAMPAIGN %s START tick=%llu\n",defeat?"DEFEAT":"COMPLETION",(unsigned long long)m->session.ticks);return 1;
}
int zt_mp_mode_cutscene(const ZtMpMode *m){return m&&m->ending!=NULL;}
static int campaign_finish_vblank(ZtMpMode *m,const ZtMpCommand cmd[36]){
    unsigned down=0;for(unsigned i=0;i<m->humans;i++)down|=cmd[i].pad&16u;
    if(!down)m->ending_released=1;
    ZTR158Game *g=m->ending;
    if(zt_r158_game_vblank(g,m->ending_released&&down?128:0,0)!=ZT_R158_AT_VBLANK||g->cpu.fault)return -1;
    /* Native final branch $1AC0 enters $976, clears campaign RAM and
     * reaches the original title wait ($1D14A). head_valid is historical
     * in this worker, so identify the actual parked return address. */
    unsigned sp=g->cpu.a[7]&65535u;
    if(g->ram[0x28fc]==0&&sp<=65532u&&word(g->ram,sp)==1&&word(g->ram,sp+2)==0xd14a&&g->vblanks-g->head_seen_vblank>=90){
        m->session.finished=1;fprintf(stderr,"MP CAMPAIGN %s END tick=%llu\n",m->defeat?"DEFEAT":"COMPLETION",(unsigned long long)m->session.ticks);return 0;
    }
    return 1;
}
int zt_mp_mode_tick(ZtMpMode *m,const ZtMpCommand cmd[36]){
    if(!m||!cmd)return -1;
    if(m->session.finished)return 0;
    if(m->ending)return 1;
    uint64_t respawn;
    for(unsigned i=0;i<36;i++){ZtMpCombatMember *a=m->session.actors[i];m->world.previous_alive[i]=0;if(a){zt_mp_camera_visual_pose(a->ram,NULL,1.0,&m->world.previous[i]);m->world.previous_floor[i]=a->ram[0x1029];m->world.previous_level[i]=m->session.level[i];m->world.previous_alive[i]=a->alive;}}
    ZtMpCommand input[36];memcpy(input,cmd,sizeof input);
    unsigned kick[36]={0};
    for(unsigned i=0;i<36;i++){
        input[i].flags|=m->cheats[i];
        if(m->world.enhancements.responsive_movement)input[i].flags|=ZT_MP_CMD_RESPONSIVE;
        if(m->world.enhancements.disable_player_knockback)input[i].flags|=ZT_MP_CMD_NO_KNOCKBACK;
        unsigned edge=input[i].flags&ZT_MP_CMD_KICK;input[i].flags&=~(ZT_MP_CMD_KICK|ZT_MP_CMD_KICK_CONTACT);
        ZtMpCombatMember *a=m->session.actors[i];if(!m->world.enhancements.quick_kick||!a||!a->alive||word(a->ram,0xde2))continue;
        unsigned phase=m->world.kick_phase[i];if(phase){if(++phase>4)phase=0;if(phase==2)input[i].flags|=ZT_MP_CMD_KICK_CONTACT;}else if(edge){phase=1;input[i].flags|=ZT_MP_CMD_KICK;}
        kick[i]=phase;
    }
    for(unsigned i=m->humans;i<m->humans+m->session.setup.bots;i++)if(zt_mp_lifecycle_bot_needs_choice(m->life,i)){
        ZtMpCombatMember *old=m->session.actors[i];void *seed=NULL;uint32_t rng=m->character_rng;
        unsigned next=zt_mp_random_character(&rng,word(old->ram,0x1030));
        if(!member_new(&m->world,i,next,&seed))return -1;
        int ok=zt_mp_lifecycle_choose(m->life,i,seed);member_free(&m->world,seed);if(!ok)return -1;m->character_rng=rng;
    }
    if(!zt_mp_lifecycle_tick(m->life,&m->session,input,&respawn)){fprintf(stderr,"MP native transaction rejected: map=%u next_tick=%llu\n",m->world.level,(unsigned long long)m->session.ticks+1);return -1;}
    /* The original death sequence $1756 starts a white flash which
     * fades toward red. Multiplayer has its own death/respawn lifecycle. */
    for(unsigned i=0;i<36;i++){
        ZtMpCombatMember *a=m->session.actors[i];
        if(a&&!a->alive)zt_mp_death_camera_tick(a->ram,m->world.driver.base.rom,m->world.previous_alive[i]);
        if(a&&!a->alive&&m->world.previous_alive[i]){put(a->ram,0x1072,0x0fffu);if(m->session.setup.deathmatch&&m->session.setup.deathmatch_character_select&&i<m->humans)m->session.spy[i]=i;}
        /* A kick may have advanced earlier in the same transaction in
         * which its owner died. Never publish that overlay on a corpse,
         * or carry it into a freshly respawned participant. */
        if(!a||!a->alive||word(a->ram,0xde2)||(respawn&(UINT64_C(1)<<i)))kick[i]=0;
    }
    memcpy(m->world.kick_phase,kick,sizeof kick);
    ZtMpCombatWorld *w=m->session.worlds[m->world.level].context;
    m->moved|=w->result.moved;
    for(unsigned i=0;i<36;i++)if(w->result.weapons[i].sound_count)m->fired|=UINT64_C(1)<<i;
    if(m->session.setup.deathmatch){
        for(unsigned i=0;i<36;i++){ZtMpCombatMember*a=m->session.actors[i];if(!a)continue;memset(a->ram+0x28ec,1,5);
            if(i>=m->humans||!m->session.setup.deathmatch_character_select)continue;
            DmChoice*d=&m->dm_choice[i];
            if(respawn&(UINT64_C(1)<<i)){memset(d,0,sizeof *d);m->successor_release|=UINT64_C(1)<<i;m->session.setup.character[i]=word(a->ram,0x1030);}
            else if(!a->alive&&zt_mp_lifecycle_due(m->life,i)&&zt_mp_lifecycle_due(m->life,i)<=m->session.ticks&&!d->ready){d->ready=1;d->selected=word(a->ram,0x1030);m->session.spy[i]=i;}
        }
    }else{
        unsigned living=0;for(unsigned i=0;i<36;i++){ZtMpCombatMember *a=m->session.actors[i];if(a&&a->alive)living++;}
        /* Each dead member can run an independent native selection worker. */
        for(unsigned i=0;i<36;i++){ZtMpCombatMember *a=m->session.actors[i];if(!a)continue;
            unsigned reserves=campaign_reserves(m,i);
            if(!a->alive&&(reserves||(living&&i<m->humans))&&!m->successors[i].sequence&&!(m->succession_blocked&(UINT64_C(1)<<i))){
                if(!campaign_succession_begin(m,i,reserves))m->succession_blocked|=UINT64_C(1)<<i;
            }
        }
        /* A reserve selection can outlive the last active character. Do not
         * end the campaign or change region while its native worker is open. */
        if(!campaign_succession_active(m)){
            if(!living||(w->pending_transition.request&&w->pending_transition.branch==ZT_MP_TRANSITION_CAMPAIGN))
                for(unsigned i=0;i<36;i++)if(m->successors[i].sequence&&!m->successors[i].available){m->succession_blocked|=UINT64_C(1)<<i;campaign_succession_close(m,i);}
            if(!living){if(!campaign_terminal(m,1))return -1;}
            else if(w->pending_transition.request&&w->pending_transition.branch==ZT_MP_TRANSITION_CAMPAIGN){if(m->world.level<32?!campaign_region_begin(m):!campaign_terminal(m,0))return -1;}
        }
    }
    return 1;
}
void zt_mp_mode_pause(ZtMpMode *m){if(m)memset(m->pending,0,sizeof m->pending);}
int zt_mp_mode_next_is_tick(const ZtMpMode *m){return m&&!m->ending&&m->subframe==3;}
double zt_mp_mode_alpha(const ZtMpMode *m,double vb){return m?((double)m->subframe+vb)/4.0:1.0;}
int zt_mp_mode_dm_choice(const ZtMpMode*m,unsigned i){return m&&i<m->humans&&m->dm_choice[i].ready;}
static void dm_choice_input(ZtMpMode*m,unsigned i,const ZtMpCommand*c){
    DmChoice*d=&m->dm_choice[i];if(!d->ready||d->accepted)return;
    unsigned modern=c->pad&0x80u,down=(c->pad&16u)?4u:0u;
    if(modern){if(c->turn<0||c->lateral<0||c->forward<0)down|=1u;else if(c->turn>0||c->lateral>0||c->forward>0)down|=2u;}
    else {if(c->pad&(4u|2u))down|=1u;else if(c->pad&(8u|1u))down|=2u;}
    if(!down)d->released=1;
    unsigned edge=d->released?(down&~d->previous):0;d->previous=down;
    if(edge&1u)d->selected=(d->selected+4)%5;else if(edge&2u)d->selected=(d->selected+1)%5;
    if(edge&4u){ZtMpCombatMember*old=m->session.actors[i];void *seed=NULL;
        if(d->selected!=word(old->ram,0x1030)&&!member_new(&m->world,i,d->selected,&seed))return;
        if(zt_mp_lifecycle_choose(m->life,i,seed))d->accepted=1;
        if(seed)member_free(&m->world,seed);
    }
}
int zt_mp_mode_vblank(ZtMpMode *m,const ZtMpCommand cmd[36]){
    if(!m||!cmd)return -1;
    if(m->ending)return m->session.finished?0:m->region_sequence?campaign_region_vblank(m,cmd):campaign_finish_vblank(m,cmd);
    uint64_t private_before=0;
    for(unsigned i=0;i<36;i++){
        if(i<m->humans&&m->dm_choice[i].ready){dm_choice_input(m,i,&cmd[i]);m->pending[i]=(ZtMpCommand){0};continue;}
        if(m->successors[i].sequence){private_before|=UINT64_C(1)<<i;m->pending[i]=(ZtMpCommand){0};continue;}
        if(m->successor_release&(UINT64_C(1)<<i)){
            if((cmd[i].pad&0x7fu)||cmd[i].forward||cmd[i].lateral||cmd[i].turn||(cmd[i].flags&~ZT_MP_CMD_DIRECT_YAW)){m->pending[i]=(ZtMpCommand){0};continue;}
            m->successor_release&=~(UINT64_C(1)<<i);
        }
        /* Preserve short edge commands between gameplay heads. */
        unsigned edges=m->pending[i].flags&(ZT_MP_CMD_QUICK_TURN|ZT_MP_CMD_PREVIOUS|ZT_MP_CMD_KICK|ZT_MP_CMD_EQUIPMENT);
        unsigned buttons=m->pending[i].pad&0x30u;
        /* Modern selection accepts one direction per tick. A later explicit
         * direction supersedes the earlier one; neutral retains it. The
         * host gives Next priority when both bindings are held. */
        if(cmd[i].pad&0x80u){
            if(cmd[i].pad&0x20u)edges&=~ZT_MP_CMD_PREVIOUS;
            else if(cmd[i].flags&ZT_MP_CMD_PREVIOUS)buttons&=~0x20u;
        }
        /* Preserve a short Modern jump through neutral Modern samples.
         * Explicit crouch or Original mode cancels the pending jump.
         * Do not retain movement axes or direct-yaw ownership here. */
        unsigned jump=((m->pending[i].pad&0xc3u)==0xc1u &&
                       (cmd[i].pad&0xc3u)==0x80u)?0x41u:0;
        m->pending[i]=cmd[i];m->pending[i].flags|=edges;m->pending[i].pad|=buttons|jump;
    }
    /* Original VBlank $B12..$B68: ordinary injury subtracts 3, death
     * subtracts $110 while above 15 then 1. Advance once per host VBlank,
     * independent of render frequency, not once per 15 Hz gameplay head.
     * Advance old feedback before processing a new hit on this sample. */
    for(unsigned i=0;i<36;i++){
        ZtMpCombatMember *a=m->session.actors[i];if(!a)continue;
        /* Original $AAE subtracts one from the signed radio voice delay
         * each VBlank, even at zero; $ABA decrements the nonzero hold. */
        put(a->ram,0x8cc,word(a->ram,0x8cc)-1u);
        unsigned hold=word(a->ram,0x2718);if(hold)put(a->ram,0x2718,hold-1u);
        unsigned flash=word(a->ram,0x1072);if(!flash)continue;
        unsigned decay=(a->alive&&!word(a->ram,0xde2))?3u:flash>15u?0x110u:1u;
        put(a->ram,0x1072,flash>=decay?flash-decay:0);
    }
    if(++m->subframe==4){m->subframe=0;int rc=zt_mp_mode_tick(m,m->pending);memset(m->pending,0,sizeof m->pending);if(rc!=1)return rc;if(m->ending)return 1;}
    for(unsigned i=0;i<36;i++)if(private_before&(UINT64_C(1)<<i))campaign_succession_vblank(m,i,cmd);
    ZtMpCombatWorld *w=m->session.worlds[m->world.level].context;
    if(m->audio_on){
        unsigned subject=m->session.spy[0];const ZtMpCombatMember *a=m->session.actors[subject];
        if(!a||!zt_mp_live_audio_ambient(&m->audio,word(a->ram,0x2708))||!zt_mp_live_audio_tick(&m->audio,w,subject))m->audio_on=0;
    }
    return 1;
}
int zt_mp_mode_spy(ZtMpMode *m,unsigned viewer,unsigned keys,unsigned pads,int allow){return m&&!m->ending&&viewer<m->humans&&!m->successors[viewer].sequence&&!m->dm_choice[viewer].ready?zt_mp_spy_input(&m->session,viewer,&m->spy[viewer],keys,pads,0,allow):0;}
void zt_mp_mode_zoom(ZtMpMode *m,unsigned viewer){if(m&&viewer<m->humans)m->world.zoom[viewer]=m->world.zoom[viewer]==-5?0:m->world.zoom[viewer]-1;}
/* Compact host-only bitmap prompt, drawn in native viewport coordinates. */
#include "zt_mp_dm_prompt.inc"
int zt_mp_mode_frame(ZtMpMode *m,const uint32_t **pixels,unsigned *w,unsigned *h){
    if(!m||!pixels||!w||!h)return 0;
    if(m->ending){if(zt_native_menu_vdp_frame(&m->ending->vdp,m->frame,320,320,224))return 0;*pixels=m->frame;*w=320;*h=224;return 1;}
    ZtMpSession *s=&m->session;ZtMpFrame frames[4]={{0}};
    for(unsigned i=0;i<m->humans;i++){
        PrivateSuccessor *p=&m->successors[i];
        if(p->sequence){
            if(zt_native_menu_vdp_frame(&p->game->vdp,m->world.pixels[i],320,320,224))return 0;
            memset(&m->world.view[i],0,sizeof m->world.view[i]);frames[i]=(ZtMpFrame){m->world.pixels[i],320,224,320};
        }else if(m->dm_choice[i].ready){DmChoice*d=&m->dm_choice[i];
            if(!d->frozen){ZtMpFrame f; if(!s->ops.render(s->user,s->worlds[s->level[i]].context,i,s->actors[i],i,&f))return 0;
                for(unsigned y=0;y<224;y++){memcpy(d->frame+y*320,f.pixels+y*f.pitch,320*sizeof(uint32_t));}
                d->frozen=1;}
            memcpy(m->world.pixels[i],d->frame,sizeof d->frame);dm_prompt(m->world.pixels[i],d->selected,d->accepted);
            memset(&m->world.view[i],0,sizeof m->world.view[i]);frames[i]=(ZtMpFrame){m->world.pixels[i],320,224,320};
        }else{unsigned a=s->spy[i];if(!s->ops.render(s->user,s->worlds[s->level[a]].context,a,s->actors[a],i,&frames[i]))return 0;}
    }
    if(!zt_mp_compose(m->humans,frames,m->frame,m->width,m->height,m->width))return 0;
    *pixels=m->frame;*w=m->width;*h=m->height;return 1;
}

int zt_mp_mode_last_frame(const ZtMpMode*m,const uint32_t **pixels,unsigned *w,unsigned *h){
    if(!m||!pixels||!w||!h||!m->frame)return 0;
    *pixels=m->frame;*w=m->ending?320:m->width;*h=m->ending?224:m->height;return 1;
}

void zt_mp_mode_options(ZtMpMode*m,const ZTR160Enhancements*e,int volume,int muted){if(m&&e){m->world.enhancements=*e;ZTR158Game *audio=m->ending?m->ending:m->audio.game?m->audio.game:m->world.source;audio->audio.volume=volume;audio->audio.muted=muted;if(m->audio_options_valid)(void)zt_mp_mode_audio_options_set(m,m->audio_options);}}
void zt_mp_mode_zoom_change(ZtMpMode*m,unsigned viewer,int dir){if(!m||viewer>=m->humans)return;int z=m->world.zoom[viewer]+dir;if(z>=-5&&z<=0)m->world.zoom[viewer]=z;}

void zt_mp_mode_interpolate(ZtMpMode*m,int smooth,double alpha){if(m){m->world.smooth=smooth;m->world.alpha=alpha;}}
const ZtMpRenderView *zt_mp_mode_view(const ZtMpMode*m,unsigned i){return m&&!m->ending&&i<m->humans&&!m->successors[i].sequence&&!m->dm_choice[i].ready&&m->world.view[i].valid?&m->world.view[i]:NULL;}

void zt_mp_mode_pain_preferences(ZtMpMode*m,uint64_t mask){if(m)m->audio.mute_pain=mask;}

unsigned zt_mp_mode_cheats(const ZtMpMode*m,unsigned i){return m&&i<36&&m->session.actors[i]?m->cheats[i]:0;}
int zt_mp_mode_cheat_toggle(ZtMpMode*m,unsigned i,unsigned flag){if(!m||i>=36||!m->session.actors[i]||!flag||(flag&(flag-1))||(flag&~ZT_MP_CHEAT_MASK))return 0;m->cheats[i]^=flag;return 1;}
int zt_mp_mode_cheat_grant(ZtMpMode*m,unsigned i,unsigned kind){if(!m||m->ending||i>=36||!m->session.actors[i]||m->successors[i].sequence)return 0;return zt_mp_cheat_grant(m->session.actors[i],i,kind,m->world.driver.base.rom,m->world.driver.base.len);}
/* Clear only the chosen participant's current floor in the shared world. */
int zt_mp_mode_cheat_kill(ZtMpMode*m,unsigned i){
    if(!m||m->ending||i>=36||!m->session.actors[i])return 0;
    ZtMpCombatMember*a=m->session.actors[i];if(!a->alive||a->ram[0x1029]>=16)return 0;
    ZtMpCombatWorld*w=m->session.worlds[m->session.level[i]].context;if(!w)return 0;
    uint8_t*s=malloc(RAM);if(!s)return 0;memcpy(s,w->ram,RAM);ZtMpActorLife life=w->life;
    unsigned floor=a->ram[0x1029],grid=GRID+1024*floor;const uint8_t*rom=m->world.driver.base.rom;
    for(unsigned c=0;c<1024;c++){unsigned prop=s[0x7bc6+s[grid+c]];for(unsigned t=0;t<10;t++){unsigned desc=0xab0c+t*38;if(prop!=rom[desc+24])continue;unsigned corpse=rom[0xaa0c+prop],raw=s[0x62c6+corpse];if(corpse!=rom[desc+25]||s[0x7bc6+raw]!=corpse){free(s);return 0;}s[grid+c]=raw;break;}}
    for(unsigned j=0;j<64;j++)if((life.snapshot.occupied&(UINT64_C(1)<<j))&&life.snapshot.record[j][50]==floor&&(word(life.snapshot.record[j],4)&0x14)==0x14){if(zt_mp_pool_remove(s,&life,m->session.level[i],j,life.generation[j])!=1){free(s);return 0;}}
    memcpy(w->ram,s,RAM);w->life=life;free(s);return 1;
}

unsigned zt_mp_mode_audio_options_get(const ZtMpMode *m){
    if(!m)return 3u;
    if(m->audio_options_valid)return m->audio_options;
    return zt_mp_audio_options_get(m->audio.game?m->audio.game:m->world.source);
}
int zt_mp_mode_audio_options_set(ZtMpMode *m,unsigned flags){
    if(!m||flags>3)return 0;
    ZTR158Game *g=m->ending?m->ending:m->audio.game?m->audio.game:m->world.source;
    if(!zt_mp_audio_options_set(g,flags))return 0;
    m->audio_options=flags;m->audio_options_valid=1;
    for(unsigned i=0;i<36;i++){ZtMpCombatMember *a=m->session.actors[i];if(a)a->ram[0x15]=(uint8_t)((a->ram[0x15]&~3u)|flags);}
    for(unsigned i=0;i<48;i++){ZtMpCombatWorld *w=m->session.worlds[i].context;if(w)w->ram[0x15]=(uint8_t)((w->ram[0x15]&~3u)|flags);}
    return 1;
}
