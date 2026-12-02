#define main preview_main
#include "../new/multiplayer/zt_mp_preview_r393.c"
#undef main
#include <assert.h>
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
static unsigned snd_count;
static int batch(void*u,const ZtMpCombatSound *s,size_t n){(void)u;for(size_t i=0;i<n;i++)if(s[i].sound==38)snd_count++;return 1;}
/* Independent full native ray pass on a private retail RAM image. The hook
 * observes the actual dispatcher return, not the adapter's replay. */
#include "../src/native_game_r158_gen.h"
static unsigned target_addr,observing,reference_count;
static uint8_t reference_record[76];
static uint32_t reference_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void reference_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void reference_hook(ZTCpu*c){
    if(c->last_pc==0x9226)observing=(c->d[3]&255)==0x66&&c->a[0]==target_addr&&c->ram[target_addr-0xff0000]!=0;
    if(c->last_pc==0x9236&&observing){observing=0;if(c->ram[target_addr-0xff0000])return;ZtMpActorSnapshot snap;assert(zt_mp_actor_snapshot(c->ram,&snap));unsigned cell=(target_addr-0xff0000- GRID)%1024;for(unsigned i=0;i<snap.count;i++){const uint8_t*a=snap.record[snap.order[i]];if(word(a,18)*65536+word(a,20)==0x1a92a&&word(a,32)==(cell%32)*256+128&&word(a,34)==(cell/32)*256+128){memcpy(reference_record,a,76);reference_count++;return;}}assert(0);}
}
static void compare_reference(const uint8_t*world,const uint8_t*pose,const uint8_t*rom,const ZtMpCombatWorld*w,unsigned cell){
    uint8_t*r=malloc(RAM);ZTR158Game*g=calloc(1,sizeof*g);assert(r&&g);memcpy(r,world,RAM);unsigned floor=pose[0x1029],grid=GRID+1024*floor,x=word(pose,0xdec),y=word(pose,0xdee),angle=word(pose,0xe04);
    put(r,2,0);put(r,0x1028,floor);lng(r,0x1024,0xff0000+grid);lng(r,0xe12,0xff0000+grid+(y>>8)*32+(x>>8));put(r,0xdec,x);put(r,0xdee,y);put(r,0xe04,angle);put(r,0xe00,word(rom,0x8124+4*angle));put(r,0xe02,word(rom,0x8126+4*angle));put(r,0xe1a,word(pose,0xe1a));
    ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=2097152;c.user=g;c.a[6]=0xff8000;c.a[7]=0xffef00;c.step_limit=20000000;c.irq_at=INT64_MAX;c.io_read=reference_read;c.io_write=reference_write;c.raster_hook=reference_hook;
    target_addr=0xff0000+grid+cell;observing=reference_count=0;PUSH32(&c,0x16d4);zt_r158_game_00B9A6(&c);assert(!c.fault&&c.a[7]==0xffef00&&reference_count==1&&!r[grid+cell]);
    const ZtMpSpawnEvent*e=NULL;for(unsigned i=0;i<w->result.spawn_count;i++)if((w->result.spawn[i].y>>8)*32u+(w->result.spawn[i].x>>8)==cell)e=&w->result.spawn[i];assert(e);const uint8_t*a=w->life.snapshot.record[e->slot];assert(!memcmp(a+4,reference_record+4,72));puts("PASS full native ray dispatcher actor record and map tile comparison (excluding list link)");free(r);free(g);
}
static unsigned reject_after_spawn,seen_spawn;
static unsigned spawn_timer[64];
static int stage(ZtMpCombatWorld*w,uint64_t mask,const ZtMpCombatMember r[36],const uint8_t*rom,size_t len){
    if(!zt_mp_spawn_soldiers(w,mask,r,rom,len))return 0;
    seen_spawn=w->result.spawn_count;
    for(unsigned i=0;i<seen_spawn;i++){unsigned slot=w->result.spawn[i].slot;spawn_timer[slot]=w->life.snapshot.record[slot][31];}
    return !reject_after_spawn;
}
static void lifecycle(ZTR158Game*g,const uint8_t*rom){
    Preview*h=calloc(1,sizeof*h);assert(h);h->source=h->templates[0]=g;h->level=16;h->floor=g->head_ram[0x1029];h->driver=(ZtMpArmedDriver){{rom,2097152,zt_mp_combat_native_hit,NULL},2,1,NULL};
    ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=1;setup.score_limit=0;setup.time_limit=0;setup.level=16;memset(setup.character,0,sizeof setup.character);
    ZtMpBackend ops={level_new,level_free,member_new,member_free,attach,detach,zt_mp_armed_coordinator_tick,render};ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,h));
    ZtMpCombatWorld*w=s.worlds[16].context;ZtMpCombatMember*a=s.actors[0],*b=s.actors[1];unsigned grid=GRID+1024*h->floor,cell=36;
    assert(w->ram[0x7bc6+w->ram[grid+cell]]==0x66);
    put(a->ram,0xdec,896);put(a->ram,0xdee,384);put(a->ram,0xe04,0);put(a->ram,0xe00,word(rom,0x8124));put(a->ram,0xe02,word(rom,0x8126));lng(a->ram,0xe12,0xff0000+grid+35);
    ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,180);assert(t&&zt_mp_lifecycle_spawn_stage(t,stage));ZtMpCommand cmd[36]={0};uint64_t out=999;
    ZtMpSession before=s;ZtMpCombatWorld *old=malloc(sizeof*old);uint8_t*save=malloc(3*RAM);assert(old&&save);*old=*w;memcpy(save,w->ram,RAM);memcpy(save+RAM,a->ram,RAM);memcpy(save+2*RAM,b->ram,RAM);
    reject_after_spawn=1;assert(!zt_mp_lifecycle_tick(t,&s,cmd,&out));assert(seen_spawn&&out==999&&!memcmp(&s,&before,sizeof s)&&!memcmp(w,old,sizeof *old));assert(!memcmp(save,w->ram,RAM)&&!memcmp(save+RAM,a->ram,RAM)&&!memcmp(save+2*RAM,b->ram,RAM));
    reject_after_spawn=0;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&s.ticks==1&&!out&&w->result.spawn_count&&w->ram[grid+cell]==0);unsigned slot=w->result.spawn[0].slot;uint64_t generation=w->result.spawn[0].generation;assert(zt_mp_life_matches(&w->life,16,slot,generation));
    assert(!(w->result.behavior.gate.due&bit(slot))&&w->life.snapshot.record[slot][31]==spawn_timer[slot]);
    assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&s.ticks==2&&!w->result.spawn_count&&zt_mp_life_matches(&w->life,16,slot,generation));
    puts("PASS authoritative spawn in live lifecycle, late rejection rollback, retry, native next-tick actor scheduling and no duplicate spawn");
    free(old);free(save);zt_mp_lifecycle_free(t);zt_mp_stop(&s);free(h);
}
int main(int argc,char **argv){
    assert(argc==2);uint8_t*rom=malloc(2097152);assert(rom&&read_rom(rom,argv[1]));ZTR158Game*g=calloc(1,sizeof*g);assert(g&&zt_mp_boot_match(g,rom,2097152,16,0));
    uint8_t *r=malloc(RAM),*p=malloc(RAM),*p2=malloc(RAM);assert(r&&p&&p2);unsigned floor=g->head_ram[0x1029],grid=GRID+1024*floor;
    ZtMpCombatWorld w={.ram=r}; ZtMpCombatMember roster[36]={0};roster[0]=(ZtMpCombatMember){p,NULL,1};roster[35]=(ZtMpCombatMember){p2,NULL,1};
    unsigned found=0,attempt=0;
    for(unsigned cell=0;cell<1024&&!found;cell++)if(g->head_ram[0x7bc6+g->head_ram[grid+cell]]==0x66){
        printf("candidate map=16 cell=%u,%u\n",cell%32,cell/32);fflush(stdout);
        for(unsigned j=0;j<4&&!found;j++){int xx=(int)(cell%32)+(j==0?1:j==1?-1:0),yy=(int)(cell/32)+(j==2?1:j==3?-1:0);if(xx<1||xx>30||yy<1||yy>30||g->head_ram[0x7bc6+g->head_ram[grid+yy*32+xx]])continue;
            for(unsigned a=0;a<512&&!found;a+=64){memcpy(r,g->head_ram,RAM);memcpy(p,g->head_ram,RAM);put(p,0xdec,xx*256+128);put(p,0xdee,yy*256+128);put(p,0xe04,a);memcpy(p2,p,RAM);w.life=(ZtMpActorLife){0};w.result=(ZtMpCombatResult){0};assert(zt_mp_pool_refresh(r,&w.life));unsigned old=w.life.snapshot.count;attempt++;
                int rc=zt_mp_spawn_soldiers(&w,bit(0)|bit(35),roster,rom,2097152);if(!rc){fprintf(stderr,"spawn failed at cell=%u pose=%d,%d heading=%u\n",cell,xx,yy,a);return 3;}
                if(w.result.spawn_count){compare_reference(g->head_ram,p,rom,&w,cell);found=w.result.spawn_count;printf("spawned=%u count=%u -> %u heading=%u position=%d,%d\n",found,old,w.life.snapshot.count,a,xx,yy);assert(w.life.snapshot.count==old+found);for(unsigned k=0;k<found;k++){const ZtMpSpawnEvent*e=&w.result.spawn[k];assert(e->listeners==(bit(0)|bit(35))&&e->sound==38&&e->floor==floor&&zt_mp_life_matches(&w.life,16,e->slot,e->generation));unsigned c=(e->y>>8)*32+(e->x>>8);assert(!r[grid+c]);}w.clock=(ZtMpActorClock){.last_tick=1,.level=16,.initialized=1};ZtMpCombatAudioCursor cur={0};assert(zt_mp_combat_audio(&w,35,&cur,batch,NULL)==1&&snd_count==found&&zt_mp_combat_audio(&w,35,&cur,batch,NULL)==0);}
            }
        }
    }
    printf("retail soldier discovery attempts=%u committed=%u\n",attempt,found);assert(found);lifecycle(g,rom);zt_r158_game_stop(g);free(g);free(r);free(p);free(p2);free(rom);return 0;
}
