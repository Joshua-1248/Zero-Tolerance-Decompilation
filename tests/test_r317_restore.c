#define _POSIX_C_SOURCE 200809L
#define main old_carousel_main
#include "test_r312_carousel.c"
#undef main
#include "zt_inventory_restore_r317.h"
#include <stdlib.h>
#include <unistd.h>
extern void f_058720(ZTCpu*),f_058A74(ZTCpu*);
extern void zt_r317_restore(ZTCpu*,void(*)(ZTCpu*),void(*)(ZTCpu*));
static unsigned done,mode,character;
static char path[256];static uint8_t detached[65536];
static void restore_fixture(ZTR158Game *game){
 if(done)return;
 ZTCpu*c=&game->cpu;struct zt_r305_hooks *p=(struct zt_r305_hooks *)zt_r311_current(c);
 if(!p||p->retired||p->suspended)return;
 struct zt_native_bank target={0},native;
 assert(!zt_native_import(&native,c->ram,65536,c->rom,c->rom_len));
 target.bank.reserved=14;target.bank.cursor=(struct zt_scroll){11,13};target.active_mask=31;
 for(unsigned i=0;i<14;i++)target.bank.items[i]=(struct zt_scroll_item){(uint16_t)(i+1),(uint16_t)(512+3*i+character),3};
 assert(!zt_r317_compatible(&target,&native));
 struct zt_native_bank bad=target;bad.active_mask=0;assert(zt_r317_compatible(&bad,&native));bad=target;bad.bank.cursor.first=12;assert(zt_r317_compatible(&bad,&native));
 /* Exercise both actual decoder call boundaries on detached RAM, using the
  * same live CPU identity, then invoke restoration in a real game thread.
  * This is not a full password-screen traversal. */
 ZTCpu original=*c;memset(detached,0,sizeof detached);c->ram=detached;c->a[6]=0xff8000;c->a[7]=0xfff000;c->a[0]=0xff5000;c->step_limit=c->steps+1000000;
 for(unsigned i=0;i<5;i++)detached[0x28ec+i]=1;
 detached[0x28fb]=100;detached[0x28fc]=1;
 PUSH32(c,0xdead);f_058720(c);assert(!c->fault&&c->a[7]==0xfff000);
 uint8_t key[9];memcpy(key,detached+0x5000,9);assert(!zt_r309_save(path,&target,key,rom,sizeof rom));
 assert(!setenv("ZT_INVENTORY_CONTINUATION_LOAD",path,1));
 memcpy(detached+0x06e8,key,9);c->a[0]=0xff06e8;PUSH32(c,0x5845c);f_058A74(c);assert(!c->fault&&(uint16_t)c->d[7]==0);
 memcpy(detached+0xa,key,9);c->a[0]=0xff000a;PUSH32(c,0x1024);f_058A74(c);assert(!c->fault&&(uint16_t)c->d[7]==0);
 if(mode){detached[0xa]^=1;}zt_r317_campaign_entry(c);
 *c=original;
 struct zt_native_bank old=p->bank;
 p->retired=1;p->restart_armed=1;unsigned prev=p->restores;
 zt_r317_restore(c,zt_r305_test_pickup,zt_r305_test_redraw);
 assert(!c->fault);
 if(mode){assert(p->retired&&p->restart_armed&&p->restores==prev);p->retired=0;p->restart_armed=0;assert(!memcmp(&old,&p->bank,sizeof old));}
 else{
  assert(!p->retired&&!p->restart_armed&&p->restores==prev+1&&p->bank.active_mask==31);
  assert(p->bank.bank.cursor.first==11&&p->bank.bank.cursor.selected==13);
  for(unsigned i=0;i<15;i++){assert(p->bank.bank.items[i].kind==target.bank.items[i].kind&&p->bank.bank.items[i].amount==target.bank.items[i].amount);assert(!p->bank.bank.items[i].status);}
  assert(!zt_native_sync(&p->bank,c->ram,65536));
  struct zt_native_bank unused;assert(zt_r317_take(c,&unused));
 }
 assert(!unsetenv("ZT_INVENTORY_CONTINUATION_LOAD"));assert(!unlink(path));done=1;
}
int main(int argc,char**argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 char directory[]="/tmp/zt317-XXXXXX";assert(mkdtemp(directory));assert(snprintf(path,sizeof path,"%s/record.zti",directory)>0);
 for(unsigned i=0;i<6;i++){character=i%5;mode=i==5;boot(character);done=0;g.tick_hook=restore_fixture;for(unsigned j=0;j<600&&!done;j++)step(0);assert(done);g.tick_hook=NULL;for(unsigned j=0;j<120;j++)step(0);zt_r158_game_stop(&g);printf("PASS character %u %s, normal gameplay resumed\n",character,mode?"mismatched handoff rejected":"15-slot controlled restoration");}
 assert(!rmdir(directory));return 0;
}
