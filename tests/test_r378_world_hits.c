#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../src/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
extern void f_01C902(ZTCpu *);
extern void f_01C8F4(ZTCpu *);
extern void f_01C8A2(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static uint32_t rng=0x37812345;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static unsigned sound_calls;
static void observe_sound(ZTCpu *c){if(c->last_pc==0xd796){assert((c->d[0]&255)==113);sound_calls++;}}
static void compare_world(ZtMpActorLife *life,ZtMpHitPacket *p,ZtMpHitTarget *t,unsigned *spawns,unsigned *alerts,unsigned *sounds){
    memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);assert(zt_mp_hit_encode(p,ref+0x7000,8));
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff7001;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=observe_sound;c.raster_at=0;sound_calls=0;
    /* The original audio enable word is cleared in these fixtures: execute
     * native sound request and return, without touching physical devices. */
    if(p->mode==ZT_MP_HIT_FIRE)f_01C8A2(&c);else if(p->mode==ZT_MP_HIT_MARKED)f_01C8F4(&c);else f_01C902(&c);
    ZtMpHitEffects e={0};ZtMpActorLife prior=*life;int rc=zt_mp_hit_npc_world(ram,life,p,t,&e);
    if(c.fault||rc!=1)fprintf(stderr,"fault=%x pc=%x rc=%d cb=%x\n",c.fault_info,c.fault_pc,rc,t->callback);
    assert(!c.fault&&c.a[7]==0xfff004&&rc==1);
    for(unsigned i=0;i<65536;i++){
        if((i>=0x7000&&i<0x7008)||(i>=0xef00&&i<0xf004))assert(ram[i]==before[i]);
        else if(ram[i]!=ref[i]){fprintf(stderr,"cb=%x mode=%u mag=%u offset=%04x actual=%02x ref=%02x\n",t->callback,p->mode,p->magnitude,i,ram[i],ref[i]);assert(0);}
    }
    assert(e.spawned==(life->snapshot.occupied&~prior.snapshot.occupied));
    assert(e.sound==(sound_calls?113u:0u));assert(sound_calls<=1);
    for(unsigned i=0;i<64;i++){
        if(e.spawned&(UINT64_C(1)<<i)){assert(life->generation[i]==prior.generation[i]+1);(*spawns)++;}
        if(e.alerted&(UINT64_C(1)<<i)){assert(ram[at(i)+52]==8&&before[at(i)+52]<8);(*alerts)++;}
        if(t->callback==0x1afc6&&i!=t->slot&&(prior.snapshot.occupied&(UINT64_C(1)<<i)))assert(!!(e.alerted&(UINT64_C(1)<<i))==(before[at(i)+52]<8&&ref[at(i)+52]==8));
    }
    *sounds+=sound_calls;
}
static void scenes(void){
    unsigned spawns=0,alerts=0,sounds=0,cases=0;
    for(unsigned kind=0;kind<3;kind++)for(unsigned mode=0;mode<3;mode++)for(unsigned k=0;k<128;k++){
        memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ram[0x1029]=3;l(6,0x12345678u+k*0x1234567u);w(0xff6,k%17);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;
        unsigned n=kind==2?8:k%11==0?64:3;
        for(unsigned j=0;j<n;j++)assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        unsigned a=at(0);l(a+10,kind==0?0x187c8:kind==1?0x18b12:0x1afc6);w(a+54,kind==2?2048:1);w(a+32,0x1000);w(a+34,0x1100);ram[a+50]=(uint8_t)(k%2?3:4);
        if(kind==2)for(unsigned j=1;j<n;j++){
            unsigned b=at(j);l(b+18,j==6?0x13298:108842);l(b+6,0xff0000u+at(0));w(b+32,0x1000+j*80+(j==7?2000:0));w(b+34,0x1100+j*16);ram[b+52]=(uint8_t)(j==5?8:3);
        }
        assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={mode,1,(uint16_t)rnd(),(uint16_t)rnd(),(uint16_t)(k%201)};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1);compare_world(&life,&p,&t,&spawns,&alerts,&sounds);cases++;
    }
    printf("PASS %u complete native receiver comparisons, %u spawned effects, %u alerted neighbors, %u sound requests\n",cases,spawns,alerts,sounds);
    /* invalid parent pointer must roll back even after an earlier valid neighbor. */
    memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;for(unsigned j=0;j<3;j++)assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
    l(at(0)+10,0x1afc6);w(at(0)+54,2048);for(unsigned j=1;j<3;j++){l(at(j)+18,108842);l(at(j)+6,j==1?0xff0000u+at(0):0xff0001u);}assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={0,1,1,1,0};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1);ZtMpActorLife prior=life;memcpy(before,ram,sizeof ram);ZtMpHitEffects e={.spawned=123,.alerted=456,.sound=789};assert(zt_mp_hit_npc_world(ram,&life,&p,&t,&e)==0&&!memcmp(before,ram,sizeof ram)&&!memcmp(&prior,&life,sizeof life)&&e.spawned==123&&e.alerted==456&&e.sound==789);
    w(0x2912,1);assert(zt_mp_hit_npc_world(ram,&life,&p,&t,&e)==-1);puts("PASS invalid owner and live-link guard rollback");
}
static void retail_effects(void){
    unsigned levels[]={8,0x10,0x22},spawns=0,alerts=0,sounds=0,cases=0;
    for(unsigned n=0;n<3;n++){
        ZTR158Game *g=boot(levels[n]);for(unsigned i=0;i<90;i++)step(g,0);
        unsigned grid=RD32(&g->cpu,0xff1024)&65535u;int found=0;
        for(unsigned y=2;y<30&&!found;y++)for(unsigned x=2;x<30&&!found;x++){
            unsigned prop=g->ram[0x7bc6+g->ram[grid+y*32+x]];
            if(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b))||g->ram[0x7bc6+g->ram[grid+(y+1)*32+x]])continue;
            WR16(&g->cpu,0xff0dec,x*256+128);WR16(&g->cpu,0xff0dee,(y+1)*256+128);for(unsigned i=0;i<60;i++)step(g,0);
            ZtMpActorSnapshot ss;assert(zt_mp_actor_snapshot(g->head_ram,&ss));
            for(unsigned j=0;j<ss.count&&!found;j++){
                unsigned k=ss.order[j];const uint8_t *rec=ss.record[k];unsigned cb=(unsigned)rec[10]<<24|(unsigned)rec[11]<<16|(unsigned)rec[12]<<8|rec[13];
                if((cb!=0x187c8&&cb!=0x18b12&&cb!=0x1afc6)||!rec[62]||(rec[5]&32))continue;
                found=1;
                for(unsigned mode=0;mode<3;mode++)for(unsigned m=0;m<=1024;m+=128){
                    memcpy(ram,g->head_ram,sizeof ram);w(0x14,0);ram[0x26f0]=0;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
                    ZtMpHitPacket p={mode,rec[62],256,128,(uint16_t)m};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,levels[n],&p,&t)==1&&t.slot==k);
                    compare_world(&life,&p,&t,&spawns,&alerts,&sounds);cases++;
                }
                printf("retail slot=%02x callback=%06x cases=27\n",levels[n],cb);
            }
        }
        assert(found);zt_r158_game_stop(g);free(g);
    }
    printf("PASS %u retail scratch receiver comparisons, %u spawned effects, %u alerted neighbors, %u sound requests\n",cases,spawns,alerts,sounds);
}
static unsigned gate_calls;
static void observe_gate(ZTCpu *c){if(c->last_pc==0x13286)gate_calls++;}
static void gate_sweep(void){
    unsigned passes=0,removed=0,due=0;
    for(unsigned k=0;k<128;k++){
        memset(ram,0,sizeof ram);ram[0x28fc]=(uint8_t)(k%48);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
        unsigned slot;uint64_t gen;for(unsigned i=0;i<k%65;i++)assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        for(unsigned i=0;i<k%65;i++){
            unsigned a=at(i);w(a+32,i%4?rnd()%8192:rnd());w(a+34,i%5?rnd()%8192:rnd());ram[a+50]=(uint8_t)(i%3?rnd()%16:rnd());ram[a+31]=(uint8_t)rnd();w(a+4,i%2?33:1);
        }
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};
        for(unsigned tick=1;tick<=8;tick++){
            memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);ZtMpActorLife prior=life;
            ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=observe_gate;gate_calls=0;f_0131E8(&c);
            ZtMpActorGateEffects e={0};assert(!c.fault&&c.a[7]==0xfff004&&zt_mp_actor_gate_pass(ram,&life,&clock,tick,&e)==1);
            assert(!memcmp(ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));assert(e.removed==(prior.snapshot.occupied&~life.snapshot.occupied));
            unsigned count=0;for(unsigned i=0;i<64;i++){if(e.due&(UINT64_C(1)<<i))count++;if(e.removed&(UINT64_C(1)<<i))removed++;assert(life.generation[i]==prior.generation[i]);}assert(count==gate_calls);due+=count;passes++;
            for(unsigned i=0;i<65536;i++)if(i<0x11e8||i>=0x24ee)assert(ram[i]==before[i]);
            ZtMpActorClock saved=clock;prior=life;memcpy(before,ram,sizeof ram);assert(zt_mp_actor_gate_pass(ram,&life,&clock,tick,&e)==-1&&!memcmp(&clock,&saved,sizeof clock)&&!memcmp(before,ram,sizeof ram)&&!memcmp(&prior,&life,sizeof life));
        }
    }
    printf("PASS %u native list-stage comparisons, %u removals, %u due no-op callbacks, duplicate tick rejected\n",passes,removed,due);
    memset(ram,0,sizeof ram);ram[0x28fc]=5;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;for(unsigned i=0;i<2;i++)assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);l(at(1)+18,0x1a92a);assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife prior=life;ZtMpActorClock clock={0};ZtMpActorGateEffects e={0};memcpy(before,ram,sizeof ram);assert(zt_mp_actor_gate_pass(ram,&life,&clock,1,&e)==0&&!clock.initialized&&!memcmp(before,ram,sizeof ram)&&!memcmp(&prior,&life,sizeof life));puts("PASS nontrivial due callback defers entire list pass");
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));scenes();gate_sweep();retail_effects();return 0;}
