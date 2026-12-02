#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_actor_pool.h"
static ZTCpu scratch_cpu(uint8_t *r,const uint8_t *cart,size_t len){ZTCpu c={0};c.ram=r;c.rom=cart;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;return c;}
static int receipt(void *user,uint8_t *r,const uint8_t *cart,size_t len,unsigned kind){(void)user;ZTCpu c=scratch_cpu(r,cart,len);c.d[0]=kind;zt_r305_test_pickup(&c);if(c.fault||c.a[7]!=0xfff004)return -1;return (uint16_t)c.d[7]==0;}
static void center_bank(struct zt_native_bank *b){assert(!zt_native_import(b,ram,sizeof ram,rom,sizeof rom));assert(!zt_scroll_init(&b->bank.cursor,(b->bank.cursor.selected+13u)%15u,b->bank.cursor.selected));assert(!zt_native_publish(b,ram,sizeof ram,rom,sizeof rom));}
static unsigned findkind(const struct zt_native_bank *b,unsigned kind){for(unsigned i=0;i<15;i++)if(b->bank.items[i].kind==kind)return i;return 15;}
extern void f_013466(ZTCpu *);
extern void f_013526(ZTCpu *);
extern void f_01C902(ZTCpu *);
extern void f_01C8F4(ZTCpu *);
extern void f_01C8A2(ZTCpu *);
static uint8_t ref[65536],old_ram[65536];
static uint32_t random_state=0x37612345;
static unsigned rnd(void){random_state=random_state*1664525u+1013904223u;return random_state>>16;}
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static void alloc_compare(ZtMpActorLife *life,unsigned *slot,uint64_t *gen){
    memcpy(ref,ram,sizeof ram);ZTCpu c=scratch_cpu(ref,rom,sizeof rom);f_013466(&c);assert(!c.fault&&c.a[7]==0xfff004);
    int rc=zt_mp_pool_allocate(ram,life,slot,gen);assert(rc==(c.a[0]?1:0));
    if(rc){assert(c.a[0]==0xff0000u+at(*slot)&&zt_mp_life_matches(life,ram[0x28fc],*slot,*gen));}
    assert(!memcmp(ram,ref,sizeof ram));
}
static void free_compare(ZtMpActorLife *life,unsigned slot){
    memcpy(ref,ram,sizeof ram);ZTCpu c=scratch_cpu(ref,rom,sizeof rom);c.a[0]=0xff0000u+at(slot);f_013526(&c);assert(!c.fault&&c.a[7]==0xfff004);
    uint64_t gen=life->generation[slot];unsigned level=ram[0x28fc];assert(zt_mp_pool_remove(ram,life,level,slot,gen)==1&&!zt_mp_life_matches(life,level,slot,gen));assert(!memcmp(ram,ref,sizeof ram));
    ZtMpActorLife prior=*life;assert(zt_mp_pool_remove(ram,life,level,slot,gen)==-1&&!memcmp(&prior,life,sizeof prior)&&!memcmp(ram,ref,sizeof ram));
}
static void pool_test(void){
    memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ram[0x1029]=0xa9;
    for(unsigned i=0;i<64;i++){for(unsigned j=6;j<76;j++)ram[at(i)+j]=(uint8_t)rnd();}
    ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot=99;uint64_t gen=999;unsigned cases=0;
    for(unsigned i=0;i<64;i++){alloc_compare(&life,&slot,&gen);assert(slot==i&&gen==1);cases++;}
    slot=99;gen=999;alloc_compare(&life,&slot,&gen);assert(slot==99&&gen==999);cases++;
    for(unsigned i=0;i<64;i+=2){free_compare(&life,i);cases++;}
    for(unsigned i=0;i<64;i+=2){alloc_compare(&life,&slot,&gen);assert(slot==i&&gen==2);cases++;}
    for(unsigned i=0;i<4096;i++){
        if(!life.snapshot.count||(life.snapshot.count<64&&rnd()%2)){alloc_compare(&life,&slot,&gen);}else{unsigned k=life.snapshot.order[rnd()%life.snapshot.count];free_compare(&life,k);}
        cases++;
    }
    while(life.snapshot.count){free_compare(&life,life.snapshot.order[life.snapshot.count/2]);cases++;}
    /* inconsistent linked-list/status, stale snapshot and generation overflow */
    ZtMpActorLife prior=life;w(at(0)+4,1);memcpy(old_ram,ram,sizeof ram);assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==-1&&!zt_mp_pool_refresh(ram,&life));assert(!memcmp(&life,&prior,sizeof life)&&!memcmp(old_ram,ram,sizeof ram));w(at(0)+4,0);
    life.generation[0]=UINT64_MAX;prior=life;memcpy(old_ram,ram,sizeof ram);assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==-1&&!memcmp(&life,&prior,sizeof life)&&!memcmp(old_ram,ram,sizeof ram));life.generation[0]=2;
    alloc_compare(&life,&slot,&gen);ram[at(slot)+50]^=1;prior=life;memcpy(old_ram,ram,sizeof ram);assert(zt_mp_pool_remove(ram,&life,0x10,slot,gen)==-1&&!memcmp(&life,&prior,sizeof life)&&!memcmp(ram,old_ram,sizeof ram));assert(zt_mp_pool_refresh(ram,&life));free_compare(&life,slot);cases+=2;
    printf("PASS %u full-RAM native allocator/unlink comparisons, full capacity, same-slot generations, inconsistent-state rejection\n",cases);
}
static void stop_link(ZTCpu *c){if(c->last_pc==0x1c938||c->last_pc==0x1c8de)zt_cpu_fault(c,c->last_pc,0x376a);}
static void route_test(void){
    unsigned cases=0,found=0;memset(ram,0,sizeof ram);ram[0x28fc]=0x10;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
    unsigned slot;uint64_t gen;for(unsigned i=0;i<64;i++)alloc_compare(&life,&slot,&gen);
    for(unsigned pattern=0;pattern<8;pattern++){
        for(unsigned i=0;i<64;i++){w(at(i)+4,1|((pattern==0||((i+pattern)%3==0))?32:0));ram[at(i)+62]=(uint8_t)(pattern==1?1:i%17+1);l(at(i)+10,0x13298+2*i);}
        assert(zt_mp_pool_refresh(ram,&life));
        for(unsigned mode=0;mode<3;mode++)for(unsigned id=1;id<=255;id++){
            ZtMpHitPacket p={mode,id,(uint16_t)rnd(),(uint16_t)rnd(),(uint16_t)rnd()},decoded;uint8_t b[8];assert(zt_mp_hit_encode(&p,b,sizeof b)&&zt_mp_hit_decode(b,sizeof b,&decoded));assert(p.mode==decoded.mode&&p.id==decoded.id&&p.dx==decoded.dx&&p.dy==decoded.dy&&p.magnitude==decoded.magnitude);
            memcpy(ref,ram,sizeof ram);memcpy(ref+0x7000,b,8);ZTCpu c=scratch_cpu(ref,rom,sizeof rom);c.a[0]=0xff7001;c.raster_hook=stop_link;c.raster_at=0;if(mode==ZT_MP_HIT_FIRE)f_01C8A2(&c);else if(mode==ZT_MP_HIT_MARKED)f_01C8F4(&c);else f_01C902(&c);
            ZtMpHitTarget t={0};int rc=zt_mp_hit_resolve(&life,0x10,&p,&t);assert(rc==0||rc==1);assert(rc==(c.fault_info==0x376a));
            if(rc){assert(c.a[0]==0xff0000u+at(t.slot)&&c.a[1]==t.callback&&(uint16_t)c.d[0]==p.magnitude&&(uint16_t)c.d[3]==p.dx&&(uint16_t)c.d[4]==p.dy&&zt_mp_hit_target_current(&life,&p,&t));found++;}else assert(!c.fault&&c.a[7]==0xfff004);
            cases++;
        }
    }
    /* Verify that old target references cannot hit a replacement in same slot. */
    w(at(0)+4,1);ram[at(0)+62]=250;assert(zt_mp_pool_refresh(ram,&life));ZtMpHitPacket p={0,250,0,0,0};ZtMpHitTarget t;assert(zt_mp_hit_resolve(&life,0x10,&p,&t)==1&&t.slot==0);free_compare(&life,0);alloc_compare(&life,&slot,&gen);ram[at(0)+62]=250;assert(zt_mp_pool_refresh(ram,&life));assert(!zt_mp_hit_target_current(&life,&p,&t)&&zt_mp_hit_resolve(&life,0x11,&p,&t)==-1);
    uint8_t bytes[8]={8};assert(!zt_mp_hit_decode(bytes,8,&p)&&!zt_mp_hit_decode(bytes,7,&p));p.mode=3;assert(!zt_mp_hit_encode(&p,bytes,8));
    printf("PASS %u native hit receiver target-lookup comparisons (%u dispatched), packet roundtrip, stale identity and wrong-level rejection\n",cases,found);
}
static int link_hit(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned mode,uint16_t mag,uint16_t dx,uint16_t dy){
    (void)u;ZtMpHitPacket p={mode,0,dx,dy,mag};assert(zt_mp_hit_encode(&p,r+0x7000,8));ZTCpu c=scratch_cpu(r,cart,len);c.a[0]=0xff7001;if(mode==ZT_MP_HIT_FIRE)f_01C8A2(&c);else if(mode==ZT_MP_HIT_MARKED)f_01C8F4(&c);else f_01C902(&c);return !c.fault&&c.a[7]==0xfff004?1:-1;
}
static void player_test(void){
    unsigned cases=0;static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0x1072,0x1074},{0x2728,0x272a}};
    for(unsigned mode=0;mode<3;mode++)for(unsigned k=0;k<5;k++)for(unsigned armor=0;armor<3;armor++)for(unsigned mag=0;mag<=1024;mag+=64){
        unsigned fire=mode==ZT_MP_HIT_FIRE;
        init(fire?5:3,0,0,0);w(0xde4,100);w(0xde6,100);w(0x1030,k);if(armor){w(0x1036,fire?5:3);w(0x1038,armor*256);ram[0x104f]=1;w(fire?0x1066:0x1064,0);}
        memcpy(ref,ram,sizeof ram);memcpy(old_ram,ram,sizeof ram);ZtMpHitPacket p={mode,0,(uint16_t)rnd(),(uint16_t)rnd(),(uint16_t)mag};assert(link_hit(NULL,ref,rom,sizeof rom,mode,p.magnitude,p.dx,p.dy)==1);
        assert(zt_mp_hit_player(ram,NULL,0x11,&p,rom,sizeof rom,link_hit,NULL)==-1&&!memcmp(old_ram,ram,sizeof ram));assert(zt_mp_hit_player(ram,NULL,0x10,&p,rom,sizeof rom,link_hit,NULL)==1);
        for(unsigned i=0;i<sizeof spans/sizeof spans[0];i++)assert(!memcmp(ram+spans[i][0],ref+spans[i][0],spans[i][1]-spans[i][0]));
        assert(!memcmp(ram+0x11e8,old_ram+0x11e8,0x24ee - 0x11e8));cases++;
    }
    printf("PASS %u full original link hit receiver injury transactions, five characters and both armor types\n",cases);
    /* Expanded inventory with hidden protection through actual link receiver. */
    for(unsigned mode=0;mode<3;mode++){
        unsigned fire=mode==ZT_MP_HIT_FIRE;unsigned kind=fire?5:3;init(kind,0,0,0);w(0xde4,100);struct zt_native_bank bank;center_bank(&bank);ZtMpPickupWorld world={.level=0x10};
        for(unsigned k=1;k<=14;k++){assert(zt_mp_pick_publish(&world,k-1,1,k,k==kind?0x200:0));assert(zt_mp_expanded_collect(&world,&bank,ram,0,k-1,1,rom,sizeof rom,receipt,NULL)==1);}
        unsigned id=findkind(&bank,kind);assert(id<15);for(unsigned i=0;ram[(fire?0x1066:0x1064)+1]!=5;i++){assert(i<15&&!zt_native_cycle(&bank,1,ram,sizeof ram,rom,sizeof rom));}
        ZtMpHitPacket p={mode,0,256,128,0};for(unsigned n=0;n<2;n++){assert(zt_mp_hit_player(ram,&bank,0x10,&p,rom,sizeof rom,link_hit,NULL)==1);assert(bank.bank.items[id].amount==(1-n)*256&&ram[0xde5]==100);}assert(zt_mp_hit_player(ram,&bank,0x10,&p,rom,sizeof rom,link_hit,NULL)==1&&ram[0xde5]<100);
    }
    puts("PASS hidden vest/suit link-hit consumption and subsequent injury in expanded inventory");
}
static void retail_pool(void){
    unsigned cases=0,records=0;
    for(unsigned level=0;level<48;level++){
        ZTR158Game *g=boot(level);for(unsigned i=0;i<90;i++)step(g,i%30<10?1:0);
        memcpy(ram,g->head_ram,sizeof ram);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));records+=life.snapshot.count;unsigned slot=99;uint64_t gen=0;alloc_compare(&life,&slot,&gen);cases++;if(slot<64){free_compare(&life,slot);cases++;}
        assert(!memcmp(ram+0x28fc,g->head_ram+0x28fc,1));zt_r158_game_stop(g);free(g);
    }
    printf("PASS 48 retail map scratch pools, %u allocator/unlink comparisons, %u existing actor observations\n",cases,records);
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));pool_test();route_test();player_test();retail_pool();return 0;}
