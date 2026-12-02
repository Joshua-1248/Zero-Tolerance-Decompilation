#define ZT_R331_EMBED 1
#include "test_r331_lifecycle.c"
#undef main
#include "native_items_r367.h"
static unsigned quantity[15],onmask,ready,save_pending,low_fuel;
static char save_path[256];
static void snap(ZTR158Game*p){
 memset(quantity,0,sizeof quantity);const struct zt_r305_hooks*h=zt_r311_current(&p->cpu);
 if(low_fuel){unsigned slot=RD8(&p->cpu,0xff104a);assert(slot<5&&RD16(&p->cpu,0xff1036+4*slot)==13);unsigned o=0x1038+4*slot;p->ram[o]=0;p->ram[o+1]=(uint8_t)low_fuel;if(h)assert(!zt_native_sync(&((struct zt_r305_hooks*)h)->bank,p->ram,65536));low_fuel=0;}
 if(h&&!h->retired&&!h->suspended){for(unsigned i=0;i<15;i++)if(h->bank.bank.items[i].kind)quantity[h->bank.bank.items[i].kind]=h->bank.bank.items[i].amount;}
 else for(unsigned i=0;i<5;i++)if(RD16(&p->cpu,0xff1036u+4*i))quantity[RD16(&p->cpu,0xff1036u+4*i)]=RD16(&p->cpu,0xff1038u+4*i);
 onmask=p->r367_active;ready++;
 if(save_pending&&!zt_r324_save(p,save_path))save_pending=0;
}
static void run(unsigned op,unsigned k,int expect){
 assert(!zt_r367_request(&g,op,k));for(unsigned i=0;i<1500&&g.r367_request;i++)step(0);
 assert(!g.r367_request);assert(g.r367_result==(unsigned)expect);
 unsigned r=ready;for(unsigned i=0;i<120&&ready==r;i++)step(0);assert(ready!=r);
}
static unsigned selected(void){unsigned slot=RD8(&g.cpu,0xff104a);return slot<5?RD16(&g.cpu,0xff1036+4*slot):0;}
static void select_kind(unsigned k){
 for(unsigned i=0;i<30&&selected()!=k;i++){
  for(unsigned j=0;j<8;j++)step(0x20);
  for(unsigned j=0;j<16;j++)step(0);
 }
 assert(selected()==k);
}
static unsigned attempts,blocked,pc;
static int filter(ZTCpu*c,uint32_t o,uint16_t v){unsigned k=RD16(c,0xff0000u+o-2),old=RD16(c,0xff0000u+o);int b=zt_r165_ammo_write_filter(c,o,v);if(k==13&&v<old){attempts++;blocked+=!!b;pc=c->last_pc;}return b;}
static void fire(void){for(unsigned i=0;i<90;i++)step(16);for(unsigned i=0;i<30;i++)step(0);}
static void options(unsigned a,unsigned i){assert(!zt_r165_game_set_options(&g,0,a,1,0,1));g.cheats.infinite_items=i;for(unsigned j=0;j<30;j++)step(0);}
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2||argc==3);int baseline=argc==3;FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(expanded=0;expanded<=1;expanded++){
 if(expanded)boot_exp(0);else boot(0);g.tick_hook=snap;g.cpu.ram_write16_filter=filter;options(0,0);run(ZT_R367_GRANT,13,ZT_R367_OK);select_kind(13);
 unsigned old=quantity[13];attempts=blocked=0;fire();printf("mode %u normal flame %04x -> %04x, debits %u blocked %u pc %06x\n",expanded,old,quantity[13],attempts,blocked,pc);assert(quantity[13]<old&&attempts&&!blocked);
 run(ZT_R367_GRANT,13,ZT_R367_OK);options(1,0);old=quantity[13];attempts=blocked=0;fire();printf("mode %u infinite ammo flame %04x -> %04x, debits %u blocked %u pc %06x\n",expanded,old,quantity[13],attempts,blocked,pc);assert(attempts);
 if(baseline){assert(quantity[13]<old&&!blocked);zt_r158_game_stop(&g);continue;}assert(quantity[13]==old&&attempts==blocked);
 low_fuel=0x40;for(unsigned i=0;i<120&&low_fuel;i++)step(0);assert(!low_fuel&&quantity[13]==0x40);attempts=blocked=0;fire();printf("mode %u quarter fuel %04x, debits %u blocked %u\n",expanded,quantity[13],attempts,blocked);assert(quantity[13]==0x40&&attempts&&attempts==blocked);
 low_fuel=1;for(unsigned i=0;i<120&&low_fuel;i++)step(0);assert(!low_fuel&&quantity[13]==1);fire();printf("mode %u subquarter fuel %04x\n",expanded,quantity[13]);assert(quantity[13]==1&&selected()==13);
 run(ZT_R367_GRANT,13,ZT_R367_OK);options(0,1);old=quantity[13];fire();assert(quantity[13]<old);printf("mode %u infinite items alone flame %04x -> %04x\n",expanded,old,quantity[13]);
 run(ZT_R367_GRANT,4,ZT_R367_OK);select_kind(4);options(1,0);old=quantity[4];fire();assert(quantity[4]<old);printf("mode %u ammo alone extinguisher %04x -> %04x\n",expanded,old,quantity[4]);
 run(ZT_R367_GRANT,4,ZT_R367_OK);options(0,1);old=quantity[4];fire();assert(quantity[4]==old);printf("mode %u infinite items extinguisher %04x\n",expanded,old);
 g.tick_hook=NULL;zt_r158_game_stop(&g);
 }return 0;}
