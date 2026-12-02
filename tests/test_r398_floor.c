#define main preview_main
#include "../src/multiplayer/zt_mp_preview_r393.c"
#undef main
#include <assert.h>
#include "../src/multiplayer/zt_mp_gameplay.h"
extern void f_00B4E4(ZTCpu *);
extern void f_00E3F8(ZTCpu *);
static uint8_t world[RAM],p[RAM],ref[RAM];
static int delta;
static unsigned sound;
static void hook(ZTCpu*c){if(c->last_pc==0xb7ec||c->last_pc==0xb862){delta=c->last_pc==0xb7ec?-1:1;FAULT(c,c->last_pc,0x398);}else if(c->last_pc==0xd760){sound=c->d[0]&65535;FAULT(c,c->last_pc,0x398);}}
static void compare(const uint8_t *rom){
    unsigned n=0,sw=0;static const unsigned classes[]={18,19,20,21,22,23,49,50,51,52,60,61,62,63,68,69,70,71,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91};
    for(unsigned k=0;k<sizeof classes/sizeof *classes;k++)for(unsigned z=0;z<256;z++){
        unsigned cls=classes[k],floor=1+z%14,cell=33,grid=GRID+1024*floor,addr=0xff0000+grid+cell;
        int h=(int)(z%33)*4-64,state=cls>=80||(cls>=49&&cls<=52)?(int)(z%5)-2:0;
        memset(world,0,RAM);memset(p,0,RAM);world[grid+cell]=1;world[0x7bc7]=cls;put(p,0x1028,floor);lng(p,0x1024,0xff0000+grid);lng(p,0xe12,addr);lng(p,0xe16,addr);put(p,0xdec,256+z);put(p,0xdee,256+((z*73)&255));put(p,0x116e,h);put(p,0x1170,state);memcpy(ref,p,RAM);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.d[3]=cls;c.irq_at=INT64_MAX;c.step_limit=10000;c.raster_hook=hook;delta=0;sound=0;f_00B4E4(&c);assert((!c.fault&&c.a[7]==0xfff000)||(delta&&c.fault_info==0x398));
        unsigned snd=999;int ok=zt_mp_floor_step(world,p,&snd);if(!ok||word(p,0x1028)!=(unsigned)((int)floor+delta)||word(p,0x116e)!=word(ref,0x116e)||word(p,0x1170)!=word(ref,0x1170)||snd){fprintf(stderr,"mismatch cls=%u z=%u h=%d state=%d delta=%d result=%d floor=%u h=%d state=%d native h=%d state=%d snd=%u\n",cls,z,h,state,delta,ok,word(p,0x1028),(int16_t)word(p,0x116e),(int16_t)word(p,0x1170),(int16_t)word(ref,0x116e),(int16_t)word(ref,0x1170),snd);abort();}n++;sw+=delta!=0;
    }
    printf("PASS %u native vertical branch comparisons (%u floor switch dispatches, intercepted before native presentation)\n",n,sw);
    n=0;for(unsigned k=0;k<sizeof classes/sizeof *classes;k++){unsigned cls=classes[k];if(!((cls>=49&&cls<=52)||(cls>=80&&cls<=91)))continue;for(int st=-2;st<=2;st++)for(int ht=-64;ht<=64;ht+=4){
        unsigned grid=GRID+1024,cell=33,addr=0xff0000+grid+cell;memset(world,0,RAM);memset(p,0,RAM);world[grid+cell]=1;world[0x7bc7]=cls;put(p,0x1028,1);put(p,0xdec,384);put(p,0xdee,384);put(p,0x116e,ht);put(p,0x1170,0);lng(p,0xe16,addr);memcpy(ref,p,RAM);ref[grid+cell]=1;ref[0x7bc7]=cls;put(ref,0x1170,st);put(ref,0x2708,136);put(ref,0x272c,1);if(cls==49||cls==80||cls==84||cls==88)put(ref,0x2708,0);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.a[0]=addr;c.irq_at=INT64_MAX;c.step_limit=10000;c.raster_hook=hook;delta=0;sound=0;f_00E3F8(&c);assert((!c.fault&&c.a[7]==0xfff000)||(sound&&c.fault_info==0x398));
        /* Compare entry behavior on settled state; active traversal is covered above. */
        if(st==1||st==-1)continue;
        put(p,0x1170,st);lng(p,0xe16,0);unsigned snd=999;assert(zt_mp_floor_step(world,p,&snd));if(word(p,0x116e)!=word(ref,0x116e)||word(p,0x1170)!=word(ref,0x1170)||snd!=sound){fprintf(stderr,"entry mismatch cls=%u st=%d ht=%d native h=%d st=%d sound=%u vs h=%d st=%d sound=%u\n",cls,st,ht,(int16_t)word(ref,0x116e),(int16_t)word(ref,0x1170),sound,(int16_t)word(p,0x116e),(int16_t)word(p,0x1170),snd);abort();}n++;
    }}printf("PASS %u native settled elevator entry comparisons (sound interception)\n",n);
}
static unsigned reject;
static int stage(ZtMpCombatWorld*w,uint64_t m,const ZtMpCombatMember r[36],const uint8_t*rom,size_t len){(void)w;(void)m;(void)r;(void)rom;(void)len;return !reject;}
static void live(const uint8_t*rom){
    ZTR158Game*g=calloc(1,sizeof*g);Preview*h=calloc(1,sizeof*h);assert(g&&h&&zt_mp_boot_match(g,rom,2097152,0,0));h->source=h->templates[0]=g;h->level=0;h->floor=g->head_ram[0x1029];assert(h->floor==0);h->driver=(ZtMpArmedDriver){{rom,2097152,zt_mp_combat_native_hit,NULL},2,1,NULL};
    ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=1;setup.score_limit=0;setup.time_limit=0;setup.level=0;memset(setup.character,0,sizeof setup.character);ZtMpBackend ops={level_new,level_free,member_new,member_free,attach,detach,zt_mp_armed_coordinator_tick,render};ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,h));h->session=&s;
    ZtMpCombatWorld*w=s.worlds[0].context;ZtMpCombatMember*a=s.actors[0],*b=s.actors[1];unsigned cell=1024;for(unsigned i=0;i<1024;i++)if(w->ram[0x7bc6+w->ram[GRID+i]]==86&&w->ram[0x7bc6+w->ram[GRID+1024+i]]==85){cell=i;break;}assert(cell<1024);printf("retail elevator cell=%u,%u\n",cell%32,cell/32);
    ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,180);assert(t&&zt_mp_lifecycle_spawn_stage(t,stage));ZtMpCommand cmd[36]={0};uint64_t out=0;uint8_t inv[28];memcpy(inv,a->ram+0x1030,sizeof inv);
    for(unsigned trip=0;trip<2;trip++){
        put(a->ram,0xdec,256*(cell%32)+128);put(a->ram,0xdee,256*(cell/32)+128);put(a->ram,0x116e,0);put(a->ram,0x1170,0);lng(a->ram,0xe16,0);unsigned changes=0,sounds=0;for(unsigned tick=0;tick<40;tick++){
            if(tick==17){uint8_t *old=malloc(3*RAM);assert(old);memcpy(old,a->ram,RAM);memcpy(old+RAM,b->ram,RAM);memcpy(old+2*RAM,w->ram,RAM);uint64_t before=s.ticks;reject=1;assert(!zt_mp_lifecycle_tick(t,&s,cmd,&out)&&s.ticks==before&&!memcmp(old,a->ram,RAM)&&!memcmp(old+RAM,b->ram,RAM)&&!memcmp(old+2*RAM,w->ram,RAM));reject=0;free(old);}
            if(!zt_mp_lifecycle_tick(t,&s,cmd,&out)){fprintf(stderr,"live defer trip=%u tick=%u floor=%u h=%d state=%d\n",trip,tick,word(a->ram,0x1028),(int16_t)word(a->ram,0x116e),(int16_t)word(a->ram,0x1170));abort();}changes+=(w->result.floor_changed&1)!=0;sounds+=w->result.floor_sound[0]==111;assert(word(b->ram,0x1028)==0&&!(w->result.floor_changed&2));
            if(tick==0||tick==17||tick==39){ZtMpFrame f;assert(render(h,w,0,a,0,&f)&&render(h,w,1,b,1,&f));}
        }assert(changes==1&&sounds==1&&word(a->ram,0x1028)==1-trip&&!word(a->ram,0x116e));assert(!memcmp(inv,a->ram+0x1030,sizeof inv));printf("PASS retail trip %u -> %u, independent peer, native frames, one sound and one floor change, rollback\n",trip,1-trip);
    }
    zt_mp_lifecycle_free(t);zt_mp_stop(&s);zt_r158_game_stop(g);free(g);free(h);
}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);uint8_t *rom=malloc(2097152);assert(rom&&read_rom(rom,argv[1]));compare(rom);live(rom);free(rom);return 0;}
