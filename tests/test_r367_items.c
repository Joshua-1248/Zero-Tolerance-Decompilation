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
static void test_toggle(unsigned k){unsigned old=quantity[k];assert(old&&onmask&(1u<<k));run(ZT_R367_TOGGLE,k,ZT_R367_OK);assert(!(onmask&(1u<<k)));assert(quantity[k]==old);for(unsigned i=0;i<600;i++)step(0);assert(quantity[k]==old);run(ZT_R367_TOGGLE,k,ZT_R367_OK);assert(onmask&(1u<<k));assert(quantity[k]>0);printf("PASS toggle kind %u preserved charge %u, resumed active state\n",k,old);}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2||argc==3);snprintf(save_path,sizeof save_path,"/tmp/zt-r367-%ld.dat",(long)getpid());FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(expanded=0;expanded<=1;expanded++){
 if(expanded)boot_exp(0);else boot(0);g.tick_hook=snap;g.cheats.infinite_items=1;for(unsigned i=0;i<60;i++)step(0);assert(ready);
 if(expanded){run(ZT_R367_ALL,1,ZT_R367_OK);for(unsigned k=1;k<=14;k++)if(zt_r367_weapon(k))assert(quantity[k]==RD16(&g.cpu,0x11240u+2*k));printf("PASS expanded grant all eight weapons\n");}
 else {assert(zt_r367_request(&g,ZT_R367_ALL,1));run(ZT_R367_GRANT,12,ZT_R367_OK);assert(quantity[12]==RD16(&g.cpu,0x11240u+24));printf("PASS original give shotgun; all-weapons rejected\n");run(ZT_R367_GRANT,6,ZT_R367_OK);assert(quantity[6]);printf("PASS original give flashlight\n");}
 for(unsigned k=1;k<=14;k++)if(zt_r367_item(k)&&expanded)run(ZT_R367_GRANT,k,ZT_R367_OK);
 if(!expanded){for(unsigned j=0;j<5;j++){unsigned k=RD16(&g.cpu,0xff1036u+4*j);if(k==1||k==6||k==9){if(onmask&(1u<<k))test_toggle(k);}}
 }else{test_toggle(1);test_toggle(6);test_toggle(9);}
 unsigned old[15];memcpy(old,quantity,sizeof old);for(unsigned i=0;i<1000;i++)step(0);for(unsigned k=1;k<=14;k++)if(zt_r367_item(k)&&old[k])assert(quantity[k]==old[k]);printf("PASS mode %u infinite passive charges, 1000 idle VBlanks\n",expanded);
 if(expanded){
  run(ZT_R367_TOGGLE,9,ZT_R367_OK); /* flashlight can drain with NV off */
  run(ZT_R367_TOGGLE,1,ZT_R367_OK);
  run(ZT_R367_TOGGLE,6,ZT_R367_OK);
  unsigned scan=quantity[1],light=quantity[6],night=quantity[9];
  g.cheats.infinite_items=0;
  for(unsigned i=0;i<600;i++)step(0);
  assert(quantity[1]==scan&&quantity[6]==light&&quantity[9]==night);
  run(ZT_R367_TOGGLE,1,ZT_R367_OK);run(ZT_R367_TOGGLE,6,ZT_R367_OK);
  for(unsigned i=0;i<600;i++)step(0);
  printf("Normal consumption: scanner %u -> %u, flashlight %u -> %u, off night vision %u -> %u\n",scan,quantity[1],light,quantity[6],night,quantity[9]);
  assert(quantity[1]<scan&&quantity[6]<light&&quantity[9]==night);
  run(ZT_R367_TOGGLE,9,ZT_R367_OK);
  for(unsigned i=0;i<600;i++)step(0);
  printf("Normal night vision consumption: %u -> %u\n",night,quantity[9]);assert(quantity[9]<night);
 }
 if(!expanded){
  for(unsigned k=1;k<=14;k++)if(!quantity[k]){unsigned n=0;for(unsigned j=1;j<=14;j++)n+=quantity[j]!=0;if(n>=5)break;run(ZT_R367_GRANT,k,ZT_R367_OK);}
  unsigned old[15];memcpy(old,quantity,sizeof old);unsigned missing=1;while(missing<15&&old[missing])missing++;assert(missing<15);run(ZT_R367_GRANT,missing,ZT_R367_REFUSED);assert(!memcmp(old,quantity,sizeof old));printf("PASS original full inventory refuses new grant without replacing existing items\n");
 }
 if(expanded){
  run(ZT_R367_TOGGLE,9,ZT_R367_OK);assert(!(onmask&(1u<<9)));
  save_pending=1;for(unsigned i=0;i<1200&&save_pending;i++)step(0);assert(!save_pending);
  ZTR158Game *fresh=calloc(1,sizeof *fresh);assert(fresh&&!zt_r325_prepare(&g,fresh,save_path));assert(zt_r158_game_start(fresh)==ZT_R158_AT_VBLANK);zt_r158_game_stop(&g);
  fresh->tick_hook=snap;for(unsigned i=0;i<120;i++)assert(zt_r158_game_vblank(fresh,0,0)==ZT_R158_AT_VBLANK);assert(quantity[9]&&!(onmask&(1u<<9)));printf("PASS equipment off and ownership persist in disk quicksave\n");
  if(argc==3){ZTR158Game *prior=calloc(1,sizeof *prior);fresh->cheats.infinite_items=1;assert(prior&&!zt_r325_prepare(fresh,prior,argv[2]));assert(prior->cheats.infinite_items);assert(zt_r158_game_start(prior)==ZT_R158_AT_VBLANK);zt_r158_game_stop(fresh);free(fresh);fresh=prior;for(unsigned i=0;i<120;i++)assert(zt_r158_game_vblank(fresh,0,0)==ZT_R158_AT_VBLANK);printf("PASS pre-R367 quicksave loaded with current Infinite Item Usage preference\n");}
  zt_r158_game_stop(fresh);free(fresh);unlink(save_path);
 }else{g.cheats.infinite_items=0;g.tick_hook=NULL;zt_r158_game_stop(&g);}

 }
 return 0;
}
