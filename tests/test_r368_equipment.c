#define ZT_R331_EMBED 1
#include "test_r331_lifecycle.c"
#undef main
#include "native_items_r367.h"
static unsigned quantity[15],onmask,ready,save_pending;
static char save_path[256];
static void snap(ZTR158Game*p){
 memset(quantity,0,sizeof quantity);const struct zt_r305_hooks*h=zt_r311_current(&p->cpu);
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
static void check_selected(unsigned k){
 select_kind(k);unsigned old=quantity[k],active=onmask;
 assert(old&&zt_r368_toggleable(k));
 run(ZT_R368_TOGGLE_SELECTED,0,ZT_R367_OK);
 assert(quantity[k]==old&&onmask==(active^(1u<<k))&&selected()==k);
 run(ZT_R368_TOGGLE_SELECTED,0,ZT_R367_OK);
 assert(quantity[k]==old&&onmask==active&&selected()==k);
 printf("PASS inventory mode %u selected kind %u, both transitions, charge %u\n",expanded,k,old);
}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(expanded=0;expanded<=1;expanded++){
  if(expanded)boot_exp(0);else boot(0);
  g.tick_hook=snap;g.cheats.infinite_items=1;for(unsigned i=0;i<60;i++)step(0);
  unsigned ks[]={6,9,1};
  for(unsigned j=0;j<3;j++){
   unsigned k=ks[j];run(ZT_R367_GRANT,k,ZT_R367_OK);check_selected(k);
   unsigned before=onmask,amount=quantity[k];
   run(ZT_R367_TOGGLE,k,ZT_R367_OK);assert(onmask==(before^(1u<<k))&&quantity[k]==amount);
   run(ZT_R367_TOGGLE,k,ZT_R367_OK);assert(onmask==before&&quantity[k]==amount);
  }
  unsigned weapon=0;for(unsigned k=1;k<=14;k++)if(zt_r367_weapon(k)&&quantity[k]){weapon=k;break;}assert(weapon);select_kind(weapon);
  unsigned old[15],active=onmask;memcpy(old,quantity,sizeof old);
  run(ZT_R368_TOGGLE_SELECTED,0,ZT_R367_REFUSED);assert(!memcmp(old,quantity,sizeof old)&&active==onmask&&selected()==weapon);
  printf("PASS inventory mode %u selected weapon %u ignored without consumption\n",expanded,weapon);
  assert(zt_r367_request(&g,ZT_R368_TOGGLE_SELECTED,6));assert(zt_r367_request(&g,ZT_R367_TOGGLE,4));
  g.tick_hook=NULL;zt_r158_game_stop(&g);
 }
 return 0;
}
