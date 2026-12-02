#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../new/multiplayer/zt_mp_pickups.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],ram[65536];
static void w(unsigned a,unsigned v){ram[a]=v>>8;ram[a+1]=v;}
static void l(unsigned a,uint32_t v){w(a,v>>16);w(a+2,v);}
extern void zt_r305_test_pickup(ZTCpu *);
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void init(unsigned k,unsigned mode,unsigned qty,unsigned shift){
    memset(ram,0,sizeof ram);ram[0x28fc]=0x10;w(0xde4,0x3200);w(0x1030,2);w(0xeb2,0xffff);
    for(unsigned i=0;i<5;i++){ram[0x104a+i]=(i+shift)%5;w(0x105eu+2*i,0xffff);}
    if(mode==1||mode==2){w(0x1036+4*shift,k);w(0x1038+4*shift,mode==1?1:(unsigned)rom[0x11240+2*k]*256+rom[0x11241+2*k]);ram[0x104f]=1;}
    if(mode==3){for(unsigned i=0;i<5;i++){unsigned other=1+(k+i)%14;w(0x1036+4*i,other);w(0x1038+4*i,0x100);}ram[0x104f]=5;}
    w(0x1034,qty);
}
static void compare_current(unsigned k,unsigned mode,unsigned qty,unsigned shift){
    w(0x1034,qty);ZtMpInventoryActor a,b;assert(zt_mp_inventory_capture(ram,&a));
    ZtMpPickupWorld world={.level=a.level};assert(zt_mp_pick_publish(&world,0,1,k,qty));
    int rc=zt_mp_pick_collect(&world,&a,0,0,1,rom,sizeof rom);
    ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.d[0]=k;
    zt_r305_test_pickup(&c);
    if(c.fault)fprintf(stderr,"native receipt k=%u mode=%u fault=%x pc=%x sp=%x\n",k,mode,c.fault_info,c.fault_pc,c.a[7]);
    assert(!c.fault&&c.a[7]==0xfff004);
    if(rc!=((uint16_t)c.d[7]==0?ZT_MP_PICK_COLLECTED:ZT_MP_PICK_REFUSED))fprintf(stderr,"receipt result k=%u mode=%u phase=%u busy=%u result=%d d7=%x\n",k,mode,a.phase,a.inventory.busy,rc,(unsigned)c.d[7]);
    assert(rc==((uint16_t)c.d[7]==0?ZT_MP_PICK_COLLECTED:ZT_MP_PICK_REFUSED));
    assert(zt_mp_inventory_capture(ram,&b));
    ZTItemInventoryR24 *x=&a.inventory,*y=&b.inventory;
    if(memcmp(x->slots,y->slots,sizeof x->slots)||memcmp(x->special_slots,y->special_slots,sizeof x->special_slots)||x->screen_timer!=y->screen_timer)fprintf(stderr,"mismatch k=%u mode=%u qty=%u shift=%u timer=%x/%x\n",k,mode,qty,shift,x->screen_timer,y->screen_timer);
    assert(!memcmp(x->slots,y->slots,sizeof x->slots)&&!memcmp(x->special_slots,y->special_slots,sizeof x->special_slots)&&!memcmp(x->slot_status,y->slot_status,5)&&!memcmp(x->selected_slots,y->selected_slots,5)&&x->item_count==y->item_count&&x->active_attribute==y->active_attribute&&x->screen_timer==y->screen_timer);
    assert(a.health==b.health&&a.phase==b.phase&&a.character==b.character);
}
static void compare(unsigned k,unsigned mode,unsigned qty,unsigned shift){init(k,mode,qty,shift);compare_current(k,mode,qty,shift);}
static void shared(void){
    ZtMpPickupWorld world={.level=0x10},other={.level=0x11};ZtMpInventoryActor a[36],before[36];
    for(unsigned i=0;i<36;i++){init(8,i==0?3:0,0,i%5);assert(zt_mp_inventory_capture(ram,&a[i]));}memcpy(before,a,sizeof a);
    assert(zt_mp_pick_publish(&world,63,1,8,0));assert(zt_mp_pick_publish(&other,63,1,8,0));
    for(unsigned i=0;i<36;i++)assert(zt_mp_pick_collect(&world,&a[i],i,63,1,rom,sizeof rom)==(i==1?1:0));
    assert(world.entry[63].collected_by==2&&other.entry[63].collected_by==0);
    for(unsigned i=0;i<36;i++)if(i!=1)assert(!memcmp(&a[i],&before[i],sizeof a[i]));
    assert(zt_mp_pick_collect(&other,&a[2],2,63,1,rom,sizeof rom)==-1);
    a[2].level=0x11;assert(zt_mp_pick_collect(&other,&a[2],2,63,1,rom,sizeof rom)==1);
    assert(!zt_mp_pick_publish(&world,63,1,8,0));assert(zt_mp_pick_publish(&world,63,2,8,0));assert(zt_mp_pick_collect(&world,&a[3],3,63,1,rom,sizeof rom)==-1);
    a[3].inventory.busy=1;assert(zt_mp_pick_collect(&world,&a[3],3,63,2,rom,sizeof rom)==2&&!world.entry[63].collected_by);a[3].inventory.busy=0;
    a[3].phase=1;assert(zt_mp_pick_collect(&world,&a[3],3,63,2,rom,sizeof rom)==0&&!world.entry[63].collected_by);a[3].phase=0;
    assert(zt_mp_pick_collect(&world,&a[3],3,63,2,rom,sizeof rom)==1);
    puts("PASS 36 actor contention, refusal, cross-level isolation, stale generation, busy and phase guards");
    for(unsigned winner=0;winner<36;winner++){
        ZtMpPickupWorld wld={.level=0x10};assert(zt_mp_pick_publish(&wld,winner,1,8,0));
        for(unsigned i=0;i<36;i++){init(8,0,0,i%5);assert(zt_mp_inventory_capture(ram,&a[i]));a[i].health=(uint16_t)(0x100+i);}memcpy(before,a,sizeof a);
        for(unsigned j=0;j<36;j++){unsigned i=(j+winner)%36;assert(zt_mp_pick_collect(&wld,&a[i],i,winner,1,rom,sizeof rom)==(j==0?1:0));assert(a[i].health==before[i].health);if(j)assert(!memcmp(&a[i],&before[i],sizeof a[i]));}
        assert(wld.entry[winner].collected_by==winner+1);
    }puts("PASS 36 rotating contention orders, 1296 collection attempts, independent health and inventory");
    ZtMpActorSnapshot snap,prior;memset(ram,0,sizeof ram);ram[0x28fc]=0x10;w(0x24e8,2);l(0x24ea,0xff11e8);l(0x11e8,0xff11e8+63*76);assert(zt_mp_actor_snapshot(ram,&snap)&&snap.count==2&&snap.occupied==(UINT64_C(1)|(UINT64_C(1)<<63)));prior=snap;
    l(0x11e8+63*76,0xff11e8);assert(!zt_mp_actor_snapshot(ram,&snap)&&!memcmp(&snap,&prior,sizeof snap));l(0x11e8+63*76,0);l(0x24ea,0xff11e9);assert(!zt_mp_actor_snapshot(ram,&snap));puts("PASS raw record capture rejects cycles and misaligned links");
}
static void step(ZTR158Game*g,unsigned pad){assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);}
static ZTR158Game*boot(unsigned slot){ZTR158Game*g=calloc(1,sizeof *g);assert(g);assert(!zt_r164_game_init_boot(g,rom,sizeof rom));g->skip_intro_parts=1;assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)step(g,0);assert(zt_r165_game_intro_stage(g)==5);unsigned selected=0;for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++){unsigned sp=g->cpu.a[7]&65535u;for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g->cpu,0xff0000u+j)==0xe10){g->ram[0x28fc]=(uint8_t)slot;selected=1;break;}step(g,i%68<8?128:0);}assert(selected&&zt_r164_in_gameplay(g)&&g->ram[0x28fc]==slot&&!g->cheats.no_clip);return g;}
static void native_maps(void){
 unsigned slots[]={0,1,2,3,0x10,0x11,0x15,0x16,0x20,0x21,0x22,0x23};unsigned records=0;
 for(unsigned i=0;i<12;i++){ZTR158Game*g=boot(slots[i]);for(unsigned t=0;t<120;t++)step(g,0);ZtMpInventoryActor a;ZtMpActorSnapshot s;assert(zt_mp_inventory_capture(g->head_ram,&a)&&zt_mp_actor_snapshot(g->head_ram,&s));assert(a.level==slots[i]&&s.level==slots[i]);records+=s.count;for(unsigned k=1;k<=14;k++){memcpy(ram,g->head_ram,sizeof ram);w(0xde2,0);w(0x0002,0);compare_current(k,4,0,i);}printf("native slot=%02x inventory=%u actor records=%u\n",slots[i],a.inventory.item_count,s.count);zt_r158_game_stop(g);free(g);}printf("PASS 12 native snapshots, 168 scratch receipt comparisons, %u raw actor records\n",records);
}
static void populated(void){
 unsigned slots[]={8,0x10,0x22};unsigned total=0;
 for(unsigned n=0;n<3;n++){
    ZTR158Game*g=boot(slots[n]);for(unsigned t=0;t<90;t++)step(g,0);
    unsigned grid=RD32(&g->cpu,0xff1024)&65535u;int found=0;
    for(unsigned y=2;y<30&&!found;y++)for(unsigned x=2;x<30&&!found;x++){
      unsigned prop=g->ram[0x7bc6+g->ram[grid+y*32+x]];
      if(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b))||g->ram[0x7bc6+g->ram[grid+(y+1)*32+x]])continue;
      WR16(&g->cpu,0xff0dec,x*256+128);WR16(&g->cpu,0xff0dee,(y+1)*256+128);
      for(unsigned t=0;t<60;t++)step(g,0);
      ZtMpActorSnapshot ss;assert(zt_mp_actor_snapshot(g->head_ram,&ss));
      for(unsigned j=0;j<ss.count;j++){unsigned sl=ss.order[j],off=0x11e8+76*sl;const uint8_t *rec=ss.record[sl];assert(!memcmp(rec,g->head_ram+off,76));if((((unsigned)rec[4]*256+rec[5])&0x54)==0x54)found=1;}
      if(found){total+=ss.count;printf("controlled spawn slot=%02x records=%u\n",slots[n],ss.count);}
    }assert(found);zt_r158_game_stop(g);free(g);
 }printf("PASS 3 populated native actor lists, %u records\n",total);
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));for(unsigned k=1;k<=14;k++){for(unsigned mode=0;mode<4;mode++)for(unsigned shift=0;shift<5;shift++)for(unsigned q=0;q<3;q++)compare(k,mode,q==0?0:q==1?0x100:0x300,shift);printf("kind=%u cases=60\n",k);}puts("PASS 840 receipt comparisons");shared();native_maps();populated();return 0;}
