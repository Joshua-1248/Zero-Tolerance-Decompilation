#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../src/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
extern void f_01A92A(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static uint32_t rng=0x379c1234;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static unsigned word(const uint8_t *p){return (unsigned)p[0]*256+p[1];}
static void native_pass(void){ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;f_0131E8(&c);assert(!c.fault&&c.a[7]==0xfff004);}
static void compare_behavior(ZtMpActorLife *life,ZtMpActorClock *clock,unsigned tick,ZtMpActorPeer *peers,unsigned *debris,unsigned *reactions,unsigned *removed){
    memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);native_pass();ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=*life;
    int rc=zt_mp_actor_behavior_pass(ram,life,clock,tick,rom,sizeof rom,peers,&e);assert(rc==1);
    for(unsigned i=0;i<65536;i++){
        if((i>=0x119c&&i<0x11e8)||(i>=0xef00&&i<0xf004)||i==0xdec||i==0xded||i==0xdee||i==0xdef)assert(ram[i]==before[i]);
        else if(ram[i]!=ref[i]){fprintf(stderr,"tick=%u offset=%04x actual=%02x expected=%02x\n",tick,i,ram[i],ref[i]);assert(0);}
    }
    assert(e.gate.removed==(old.snapshot.occupied&~life->snapshot.occupied));
    for(unsigned j=0;j<64;j++){uint64_t b=UINT64_C(1)<<j;if(e.debris&b)(*debris)++;if(e.reactions&b){(*reactions)++;assert(e.peer[j]==0);}if(e.gate.removed&b)(*removed)++;assert(old.generation[j]==life->generation[j]);}
    assert(clock->last_tick==tick);
    ZtMpActorClock saved=*clock;old=*life;memcpy(before,ram,sizeof ram);assert(zt_mp_actor_behavior_pass(ram,life,clock,tick,rom,sizeof rom,peers,&e)==-1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&saved,clock,sizeof saved)&&!memcmp(&old,life,sizeof old));
}
static void sweep(void){
    unsigned passes=0,debris=0,reactions=0,removed=0;
    for(unsigned k=0;k<256;k++){
        memset(ram,0,sizeof ram);unsigned level=k%48,floor=k%16;ram[0x28fc]=(uint8_t)level;ram[0x1029]=(uint8_t)floor;w(0x1028,floor);w(0xff6,k%17);w(0xeb6,rnd());
        unsigned px=1024+rnd()%6000,py=1024+rnd()%6000;w(0xdec,px);w(0xdee,py);
        ZtMpActorPeer peers[ZT_MP_ACTORS]={0};peers[0]=(ZtMpActorPeer){1,1,level,floor,(uint16_t)px,(uint16_t)py};
        ram[0x7bc6+1]=1;for(unsigned j=0;j<1024;j++)ram[0x7cd6+floor*1024+j]=(uint8_t)(rnd()%3==0);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;
        for(unsigned j=0;j<12;j++){
            assert(zt_mp_pool_refresh(ram,&life));assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
            w(a+32,j%3==0?px+((int)(rnd()%31)-15):1024+rnd()%6000);w(a+34,j%3==0?py+((int)(rnd()%31)-15):1024+rnd()%6000);ram[a+31]=(uint8_t)(j%3);ram[a+50]=(uint8_t)floor;
            if(j%3==0){l(a+18,0x1a92a);ram[a+52]=10;ram[a+53]=20;w(a+42,(uint16_t)((int)(rnd()%129)-64));w(a+44,(uint16_t)((int)(rnd()%129)-64));}
            else if(j%3==1){l(a+18,0x158cc);ram[a+52]=(uint8_t)(k%2?0:2);ram[a+53]=(uint8_t)rnd();w(a+36,(uint16_t)((int)(rnd()%64)-32));w(a+46,(uint16_t)((int)(rnd()%17)-8));w(a+42,0);w(a+44,0);}
        }
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};for(unsigned tick=1;tick<=8;tick++){compare_behavior(&life,&clock,tick,peers,&debris,&reactions,&removed);passes++;}
    }
    printf("PASS %u native scheduling comparisons, %u debris callbacks, %u enemy hit-reaction callbacks, %u removals\n",passes,debris,reactions,removed);
}
static void multi(void){
    unsigned cases=0;
    for(unsigned k=0;k<36;k++){
        memset(ram,0,sizeof ram);ram[0x28fc]=5;ram[0x1029]=2;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life));assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);w(a+32,4096);w(a+34,4096);w(a+42,7);w(a+44,9);l(a+18,0x1a92a);ram[a+52]=10;ram[a+53]=10;assert(zt_mp_pool_refresh(ram,&life));
        ZtMpActorPeer peers[36];for(unsigned i=0;i<36;i++)peers[i]=(ZtMpActorPeer){1,1,5,2,(uint16_t)(4500+i),4000};peers[k].x=4100;peers[k].y=4100;
        if(k!=0){peers[0].x=4096;peers[0].y=4096;peers[0].level=4;}if(k!=1){peers[1].x=4096;peers[1].y=4096;peers[1].floor=3;}if(k!=2){peers[2].x=4096;peers[2].y=4096;peers[2].alive=0;}if(k!=3){peers[3].x=4096;peers[3].y=4096;peers[3].active=0;}
        unsigned chosen=99;assert(zt_mp_actor_nearest(peers,5,2,4096,4096,&chosen)==1&&chosen==k);
        memcpy(ref,ram,sizeof ram);ref[0xdec]=peers[k].x>>8;ref[0xded]=peers[k].x;ref[0xdee]=peers[k].y>>8;ref[0xdef]=peers[k].y;native_pass();ZtMpActorBehaviorEffects e={0};ZtMpActorClock clock={0};assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==1&&e.peer[slot]==k);assert(!memcmp(ref+a,ram+a,76)&&!word(ram+0xdec)&&!word(ram+0xdee));cases++;
        /* A due terminal reaction must roll back earlier record modifications. */
        ram[a+53]=1;assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);assert(zt_mp_actor_behavior_pass(ram,&life,&clock,2,rom,sizeof rom,peers,&e)==0&&clock.last_tick==1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&old,&life,sizeof old));
    }
    ZtMpActorPeer p[36]={0};unsigned out=77;assert(zt_mp_actor_nearest(p,0,0,1,1,&out)==0&&out==77);p[5]=p[8]=(ZtMpActorPeer){1,1,0,0,1,1};assert(zt_mp_actor_nearest(p,0,0,1,1,&out)==1&&out==5);p[8].x=8192;assert(zt_mp_actor_nearest(p,0,0,1,1,&out)==-1&&out==5);
    printf("PASS %u independent participant proxy comparisons, cross-map/floor/dead/inactive exclusion, tie order, terminal rollback\n",cases);
}
static void retail(void){
    unsigned levels[]={8,0x10,0x22},cases=0;
    for(unsigned n=0;n<3;n++){
        ZTR158Game *g=boot(levels[n]);for(unsigned i=0;i<90;i++)step(g,0);
        unsigned grid=RD32(&g->cpu,0xff1024)&65535u;int found=0;
        for(unsigned y=2;y<30&&!found;y++)for(unsigned x=2;x<30&&!found;x++){
            unsigned prop=g->ram[0x7bc6+g->ram[grid+y*32+x]];
            if(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b))||g->ram[0x7bc6+g->ram[grid+(y+1)*32+x]])continue;
            WR16(&g->cpu,0xff0dec,x*256+128);WR16(&g->cpu,0xff0dee,(y+1)*256+128);for(unsigned i=0;i<60;i++)step(g,0);
            ZtMpActorSnapshot ss;assert(zt_mp_actor_snapshot(g->head_ram,&ss));
            for(unsigned j=0;j<ss.count&&!found;j++){
                unsigned k=ss.order[j];const uint8_t *rec=ss.record[k];unsigned cb=(unsigned)rec[18]<<24|(unsigned)rec[19]<<16|(unsigned)rec[20]<<8|rec[21];
                if(cb!=0x1a92a)continue;
                unsigned ax=word(rec+32),ay=word(rec+34);if(ax<512||ax>=7680||ay<512||ay>=7680||rec[50]>15)continue;
                found=1;
                for(unsigned t=0;t<64;t++){
                    memcpy(ram,g->head_ram,sizeof ram);w(0x2912,0);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
                    /* Scratch controlled reaction; other actors remain in list
                     * but have a countdown which does not reach a callback. */
                    for(unsigned h=0;h<ss.count;h++)ram[at(ss.order[h])+31]=10;
                    unsigned a=at(k);ram[a+31]=0;ram[a+52]=10;ram[a+53]=10;w(a+42,(uint16_t)((int)(t%8)*8-28));w(a+44,(uint16_t)((int)(t/8)*8-28));
                    unsigned px=ax+(t%3==0?8:200),py=ay+(t%2==0?8:200);w(0xdec,px);w(0xdee,py);ZtMpActorPeer peers[36]={0};peers[0]=(ZtMpActorPeer){1,1,levels[n],rec[50],(uint16_t)px,(uint16_t)py};
                    assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};unsigned debris=0,reactions=0,removed=0;compare_behavior(&life,&clock,1,peers,&debris,&reactions,&removed);assert(reactions==1);cases++;
                }
                printf("retail slot=%02x observed callback=%06x controlled cases=64\n",levels[n],cb);
            }
        }
        if(!found)printf("retail slot=%02x callback not observed in spawn sweep\n",levels[n]);
        zt_r158_game_stop(g);free(g);
    }
    printf("PASS %u retail observed enemy callback scratch comparisons\n",cases);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));sweep();multi();retail();return 0;}
