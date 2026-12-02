/* Regression for safe rejection of malformed native mapping and precise
 * inventory-cycle failure codes. Fake callback mutations are intentional,
 * not a reproduction of the user's crash. */
#include "zt_inventory_live_r304.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],rom[0x12000];
static ZTCpu c;static struct zt_native_bank b;static ZTInventoryFaultR322 t;
static unsigned calls,mode;
static void draw(ZTCpu *p){(void)p;}
static void cycle(ZTCpu *p){
    calls++;uint8_t first=p->ram[0x104a];memmove(p->ram+0x104a,p->ram+0x104b,4);p->ram[0x104e]=first;
    p->last_pc=0x11284;p->a[7]+=4;
    if(mode==1)p->a[7]-=2;
    if(mode==2)p->ram[0x104f]++;
    if(mode==3)p->fault=1;
    if(mode==4)p->rom_len=1;
    if(mode==5)p->a[6]=0;
    if(mode==6)p->ram[0x1037]=14;
}
static void init(void){
    memset(&c,0,sizeof c);memset(&b,0,sizeof b);memset(ram,0,sizeof ram);memset(&t,0,sizeof t);
    c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffeff4;c.last_pc=0xdaea;
    b.bank.reserved=14;b.bank.cursor.first=13;b.bank.cursor.selected=0;
    b.bank.items[0]=(struct zt_scroll_item){1,0x200,0};b.bank.items[1]=(struct zt_scroll_item){2,0x300,0};
    assert(!zt_native_publish(&b,ram,sizeof ram,rom,sizeof rom));mode=calls=0;
}
static int invoke(int dir){return zt_r322_live_cycle(&b,&c,dir,cycle,draw,&t);}
int main(void){
    init();assert(!invoke(1)&&calls==1&&t.stage==ZT_INV_CYCLE_COMPLETE&&t.sp_before==0xffeff4&&t.sp_after==0xffeff8&&b.bank.cursor.selected==1);assert(t.original_return[0x104a-0x1036]==3&&t.after[0x104a-0x1036]==2);
    init();assert(invoke(0)==-1&&t.stage==ZT_INV_CYCLE_ENTRY&&!calls);
    init();b.view.view.logical[0]=255;assert(invoke(1)==-2&&t.stage==ZT_INV_CYCLE_PRE_SYNC&&t.sync_result==ZT_SYNC_BAD_MAPPING&&!calls);
    init();ram[0x104b]=ram[0x104a];assert(invoke(1)==-2&&t.sync_result==ZT_SYNC_BAD_PERMUTATION&&!calls);
    init();ram[0x104a]=0;assert(invoke(1)==-2&&t.sync_result==ZT_SYNC_BAD_SELECTION&&!calls);
    init();mode=1;assert(invoke(1)==-4&&t.stage==ZT_INV_CYCLE_STACK&&t.sp_after==t.sp_before+2&&calls==1);
    init();mode=2;assert(invoke(1)==-5&&t.stage==ZT_INV_CYCLE_POST_SYNC&&t.sync_result==ZT_SYNC_BAD_COUNT&&t.before[0x104f-0x1036]+1==t.after[0x104f-0x1036]);
    init();mode=3;assert(invoke(1)==-3&&t.stage==ZT_INV_CYCLE_ORIGINAL&&c.fault);
    init();mode=4;assert(invoke(1)==-7&&t.stage==ZT_INV_CYCLE_PUBLISH);
    init();mode=5;assert(invoke(1)==-8&&t.stage==ZT_INV_CYCLE_HUD);
    init();mode=6;assert(invoke(1)==-5&&t.sync_result==ZT_SYNC_KIND_CHANGED);
    /* Exhaust all invalid 8-bit map indices and all 5 locations without a
     * native read/write outside the bank. The failed sync is transactional. */
    unsigned n=0;for(unsigned p=0;p<5;p++)for(unsigned idx=15;idx<256;idx++){
        init();b.view.view.logical[p]=(uint8_t)idx;struct zt_native_bank before=b;
        assert(zt_native_sync(&b,ram,sizeof ram)==ZT_SYNC_BAD_MAPPING);assert(!memcmp(&b,&before,sizeof b));n++;
    }
    printf("PASS 11 cycle-path cases; %u out-of-range cached mapping rejections\n",n);return 0;
}
