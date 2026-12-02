#define main preview_main
#include "../src/multiplayer/zt_mp_preview_r393.c"
#undef main
#include <assert.h>
int main(int argc,char **argv){
    assert(argc==4);uint8_t *rom=malloc(2097152);assert(rom&&read_rom(rom,argv[1]));unsigned map=(unsigned)atoi(argv[2]),limit=(unsigned)atoi(argv[3]);
    ZTR158Game*g=calloc(1,sizeof *g);Preview*h=calloc(1,sizeof *h);assert(g&&h);
    if(!zt_mp_boot_match(g,rom,2097152,map,0)){free(g);free(h);free(rom);return 2;}
    h->source=h->templates[0]=g;h->level=map;h->floor=g->head_ram[0x1029];h->driver=(ZtMpArmedDriver){{rom,2097152,zt_mp_combat_native_hit,NULL},2,1,NULL};
    ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=1;setup.score_limit=0;setup.time_limit=0;setup.level=map;memset(setup.character,0,sizeof setup.character);
    ZtMpBackend ops={level_new,level_free,member_new,member_free,attach,detach,zt_mp_armed_coordinator_tick,render};ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,h));ZtMpLifecycle*life=zt_mp_lifecycle_create(&s,180);assert(life&&zt_mp_lifecycle_spawn_stage(life,zt_mp_spawn_enemies));
    ZtMpCombatWorld*w=s.worlds[map].context;printf("map=%u floor=%u actors=%u\n",map,h->floor,w->life.snapshot.count);
    for(unsigned i=0;i<w->life.snapshot.count;i++){unsigned j=w->life.snapshot.order[i];const uint8_t*a=w->life.snapshot.record[j];printf(" slot=%u cb=%06x state=%u timer=%u count=%u floor=%u flags=%x\n",j,word(a,18)*65536+word(a,20),a[52],a[53],a[31],a[50],word(a,4));}fflush(stdout);
    ZtMpCommand c[36]={0};unsigned n=0,spawns=0,attacks=0,hits=0,injuries=0;for(;n<limit;n++){uint64_t respawn;c[0].pad=(n%100<65?1:8)|16;c[1].pad=(n%137<85?1:4)|16;if(!zt_mp_lifecycle_tick(life,&s,c,&respawn))break;spawns+=w->result.spawn_count;attacks+=w->result.behavior.attack_count;for(unsigned j=0;j<w->result.behavior.attack_count;j++)hits+=w->result.behavior.attack[j].hit;injuries+=!!w->result.injured;}
    if(n<limit){
        for(unsigned i=0;i<w->life.snapshot.count;i++){unsigned j=w->life.snapshot.order[i];const uint8_t*a=w->life.snapshot.record[j];fprintf(stderr,"failed slot=%u cb=%06x state=%u timer=%u owner=%08x fallback=%08x x=%u y=%u waypoint=%u,%u health=%u\n",j,word(a,18)*65536+word(a,20),a[52],a[53],word(a,6)*65536+word(a,8),word(a,22)*65536+word(a,24),word(a,32),word(a,34),word(a,56),word(a,58),word(a,54));}
        for(unsigned i=0;i<2;i++){ZtMpCombatMember*m=s.actors[i];fprintf(stderr,"participant %u alive=%u x=%u y=%u health=%u\n",i,m->alive,word(m->ram,0xdec),word(m->ram,0xdee),word(m->ram,0xde4));}
    }printf("map=%u committed=%u/%u spawns=%u events=%u enemy_hits=%u injured_ticks=%u\n",map,n,limit,spawns,attacks,hits,injuries);zt_mp_lifecycle_free(life);zt_mp_stop(&s);zt_r158_game_stop(g);free(g);free(h);free(rom);return n==limit?0:3;
}
