#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_actor_pool.h"
extern void f_016B02(ZTCpu *);
extern void f_01C902(ZTCpu *);
extern void f_01C8F4(ZTCpu *);
extern void f_01C8A2(ZTCpu *);
static uint8_t ref[65536],before[65536],footprint[65536];
static uint32_t rng=0x37712345;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static const unsigned callbacks[]={0x13298,0x1570c,0x18832,0x18b7c,0x1901c,0x194fc,0x19a04,0x1a1cc,0x1a8c8,0x1b030,0x1b890,0x1b9bc,0x187c8,0x18b12,0x1afc6};
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static unsigned getlong(const uint8_t *p){return (unsigned)p[0]<<24|(unsigned)p[1]<<16|(unsigned)p[2]<<8|p[3];}
static int supported(unsigned cb){for(unsigned j=0;j<sizeof callbacks/sizeof callbacks[0];j++)if(callbacks[j]==cb)return 1;return 0;}
static unsigned deferred=0;
static void stop_external(ZTCpu *c){if(c->last_pc==0x18814||c->last_pc==0x18b5e||c->last_pc==0x1b018)zt_cpu_fault(c,c->last_pc,0x377c);}
static void compare_hit(ZtMpActorLife *life,ZtMpHitPacket *p,ZtMpHitTarget *t){
    memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);memset(footprint,0,sizeof footprint);
    assert(zt_mp_hit_encode(p,ref+0x7000,8));
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff7001;c.irq_at=INT64_MAX;c.step_limit=500000;c.footprint=footprint;c.raster_hook=stop_external;c.raster_at=0;
    if(p->mode==ZT_MP_HIT_FIRE)f_01C8A2(&c);else if(p->mode==ZT_MP_HIT_MARKED)f_01C8F4(&c);else f_01C902(&c);
    ZtMpActorLife prior=*life;int rc=zt_mp_hit_npc_local(ram,life,p,t);
    if(c.fault_info==0x377c){assert(rc==0&&!memcmp(ram,before,sizeof ram)&&!memcmp(life,&prior,sizeof prior));deferred++;return;}
    assert(!c.fault&&c.a[7]==0xfff004&&rc==1);
    /* Scratch message and native CPU stack are not actor/world state. Verify
     * actual write footprint is confined to target, transient link flag, stack. */
    unsigned a=at(t->slot);
    for(unsigned i=0;i<65536;i++){
        if(footprint[i]&2)assert((i>=a&&i<a+76)||i==0x26f0||(i>=0xefc0&&i<0xf004));
        if((i>=0x7000&&i<0x7008)||(i>=0xefc0&&i<0xf004))assert(ram[i]==before[i]);
        else if(ram[i]!=ref[i]){fprintf(stderr,"cb=%x fire=%u dx=%04x dy=%04x mag=%04x offset=%04x actual=%02x ref=%02x\n",t->callback,p->mode,p->dx,p->dy,p->magnitude,i,ram[i],ref[i]);assert(0);}
    }
    assert(!memcmp(life->snapshot.record[t->slot],ram+a,76)&&zt_mp_life_matches(life,t->level,t->slot,t->generation));
    ZtMpHitTarget next;assert(zt_mp_hit_resolve(life,t->level,p,&next)==1&&next.slot==t->slot&&next.generation==t->generation&&next.callback==getlong(ram+a+10));
    assert(zt_mp_hit_target_current(life,p,t)==(next.callback==t->callback));
}
static void synthetic(void){
    static const unsigned edge[]={0,1,2,15,16,255,256,511,512,1023,1024,1025,0x7fff,0x8000,0x8001,0xffff};
    unsigned total=0;
    for(unsigned j=0;j<sizeof callbacks/sizeof callbacks[0];j++){
        unsigned cases=0;
        for(unsigned fire=0;fire<3;fire++)for(unsigned k=0;k<512;k++){
            memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
            unsigned slot;uint64_t gen;for(unsigned i=0;i<3;i++)assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
            for(unsigned i=6;i<76;i++){ram[at(1)+i]=(uint8_t)rnd();}
            l(at(1)+10,callbacks[j]);ram[at(1)+62]=12;ram[at(0)+62]=12;w(at(0)+4,33);ram[at(2)+62]=12;
            assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={fire,12,(uint16_t)(k<256?edge[k/16]:rnd()),(uint16_t)(k<256?edge[k%16]:rnd()),(uint16_t)(k<256?edge[(k/16+k%16)%16]:rnd())};
            ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1&&t.slot==1&&t.callback==callbacks[j]);compare_hit(&life,&p,&t);cases++;
        }
        printf("callback=%06x cases=%u\n",callbacks[j],cases);total+=cases;
    }
    printf("PASS %u full receiver/record-local callback differential comparisons, %u deferred external-effect branches\n",total-deferred,deferred);
    memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);l(at(0)+10,0x15e4e);assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={0,1,256,256,0};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1);memcpy(before,ram,sizeof ram);ZtMpActorLife prior=life;assert(zt_mp_hit_npc_local(ram,&life,&p,&t)==0&&!memcmp(before,ram,sizeof ram)&&!memcmp(&life,&prior,sizeof life));
    l(at(0)+10,0x1570c);assert(zt_mp_pool_refresh(ram,&life));assert(zt_mp_hit_npc_local(ram,&life,&p,&t)==-1);assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1);ZtMpHitTarget wrong=t;wrong.level++;assert(zt_mp_hit_npc_local(ram,&life,&p,&wrong)==-1);ram[0x26f0]=1;assert(zt_mp_hit_npc_local(ram,&life,&p,&t)==-1);ram[0x26f0]=0;
    assert(zt_mp_pool_remove(ram,&life,0x10,slot,gen)==1&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);l(at(0)+10,0x1570c);assert(zt_mp_pool_refresh(ram,&life));memcpy(before,ram,sizeof ram);prior=life;assert(zt_mp_hit_npc_local(ram,&life,&p,&t)==-1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&life,&prior,sizeof life));
    puts("PASS unsupported callback, changed callback, wrong level, busy link flag, recycled target rejection");
}
static void retail(void){
    unsigned levels[]={8,0x10,0x22};unsigned records=0,cases=0,start_deferred=deferred;
    for(unsigned n=0;n<3;n++){
        ZTR158Game *g=boot(levels[n]);for(unsigned i=0;i<90;i++)step(g,0);
        unsigned grid=RD32(&g->cpu,0xff1024)&65535u;int found=0;
        for(unsigned y=2;y<30&&!found;y++)for(unsigned x=2;x<30&&!found;x++){
            unsigned prop=g->ram[0x7bc6+g->ram[grid+y*32+x]];
            if(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b))||g->ram[0x7bc6+g->ram[grid+(y+1)*32+x]])continue;
            WR16(&g->cpu,0xff0dec,x*256+128);WR16(&g->cpu,0xff0dee,(y+1)*256+128);for(unsigned i=0;i<60;i++)step(g,0);
            ZtMpActorSnapshot ss;assert(zt_mp_actor_snapshot(g->head_ram,&ss));
            for(unsigned j=0;j<ss.count;j++){
                unsigned k=ss.order[j];const uint8_t *rec=ss.record[k];unsigned cb=getlong(rec+10);
                if((((unsigned)rec[4]*256+rec[5])&0x54)==0x54)found=1;
                printf("spawn record slot=%02x native_slot=%u callback=%06x id=%u status=%02x%02x\n",levels[n],k,cb,rec[62],rec[4],rec[5]);
                if(!supported(cb)||!rec[62]||(rec[5]&32))continue;
                records++;for(unsigned fire=0;fire<3;fire++)for(unsigned m=0;m<=1024;m+=128){
                    memcpy(ram,g->head_ram,sizeof ram);ram[0x26f0]=0;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={fire,rec[62],256,128,(uint16_t)m};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,levels[n],&p,&t)==1);if(t.slot!=k)continue;compare_hit(&life,&p,&t);cases++;
                }
            }
        }
        assert(found);printf("retail slot=%02x cumulative_records=%u cumulative_cases=%u\n",levels[n],records,cases);zt_r158_game_stop(g);free(g);
    }
    assert(records==3&&cases==81);printf("PASS 3 controlled-spawn retail maps, %u eligible record observations, %u native receiver comparisons, %u deferred\n",records,cases-(deferred-start_deferred),deferred-start_deferred);
}
static void stop_sender(ZTCpu *c){if(c->last_pc==0x1c03a)zt_cpu_fault(c,c->last_pc,0x377b);}
static void sender(void){
    /* Verify actual ROM dispatch mapping before interpreting modes. */
    assert(getlong(rom+0x1c54c+6*4)==0x1c902&&getlong(rom+0x1c54c+7*4)==0x1c8f4&&getlong(rom+0x1c54c+26*4)==0x1c8a2);
    unsigned values[]={0,1,0x80,0xff},cases=0;
    for(unsigned f=0;f<4;f++)for(unsigned m=0;m<4;m++)for(unsigned id=0;id<256;id++){
        memset(ram,0,sizeof ram);ram[0x26f1]=values[f];ram[0x26f0]=values[m];ram[at(0)+62]=(uint8_t)id;
        ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000u+at(0);c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=stop_sender;c.raster_at=0;
        c.d[0]=rnd();c.d[3]=rnd();c.d[4]=rnd();ZtMpHitPacket p,q;uint8_t out[8];assert(zt_mp_hit_from_sender(id,values[f],values[m],(uint16_t)c.d[3],(uint16_t)c.d[4],(uint16_t)c.d[0],&p));assert(zt_mp_hit_encode(&p,out,8));f_016B02(&c);
        assert(c.fault_info==0x377b&&c.a[0]==0xff0ffa&&!memcmp(out,ram+0xffa,8));assert(zt_mp_hit_decode(out,8,&q)&&p.mode==q.mode&&p.id==q.id&&p.dx==q.dx&&p.dy==q.dy&&p.magnitude==q.magnitude);cases++;
    }
    printf("PASS %u native sender payload comparisons, opcodes 6/7/26, flag priority and all byte IDs\n",cases);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));sender();synthetic();retail();return 0;}
