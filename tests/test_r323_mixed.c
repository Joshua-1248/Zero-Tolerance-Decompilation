/* Retail controller-driven fire/scroll stress; injected pickups fill the bank.
 * Check the logical bank and presentation values at every safe main-loop head. */
#define main r312_carousel_main
#include "test_r312_carousel.c"
#undef main
static unsigned heads, fractional, changes, removals;
static unsigned prev_kind[15],prev_amount[15],prev_valid;
static void observe(ZTR158Game *p){
 const struct zt_r305_hooks *q=zt_r311_current(&p->cpu);
 if(q&&!q->retired&&!q->suspended&&!q->depth){
  unsigned count=0;
  for(unsigned i=0;i<5;i++){
   unsigned l=q->bank.view.view.logical[i],k=word(p->ram,0x1036+4*i),a=k?word(p->ram,0x1038+4*i):0;
   if(q->bank.bank.items[l].kind!=k||q->bank.bank.items[l].amount!=a||p->r312_inventory_kind[i]!=k||p->r312_inventory_amount[i]!=a){fprintf(stderr,"stale head: tick=%llu logical=%u native=%u/%u logical=%u/%u HUD=%u/%u\n",(unsigned long long)p->ticks,l,k,a,q->bank.bank.items[l].kind,q->bank.bank.items[l].amount,p->r312_inventory_kind[i],p->r312_inventory_amount[i]);assert(0);}
   count+=k!=0;
  }
  assert(count==p->ram[0x104f]);heads++;
  for(unsigned i=0;i<15;i++){
   unsigned k=q->bank.bank.items[i].kind,a=q->bank.bank.items[i].amount;
   if(prev_valid&&filled){if(k&&k==prev_kind[i]&&a<prev_amount[i]){changes++;if(rom[0x11c1c+k]&&((prev_amount[i]-a)%256u))fractional++;}if(!k&&prev_kind[i])removals++;}
   prev_kind[i]=k;prev_amount[i]=a;
  }
  prev_valid=filled;
 }
 hook(p);
}
int main(int argc,char**argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 boot(0);attached=highlights=fill_requested=filled=0;g.tick_hook=observe;
 assert(!zt_r161_game_stabilize_set(&g,1));for(unsigned i=0;i<600&&!attached;i++)step(0);assert(attached);
 fill_requested=1;for(unsigned i=0;i<600&&!filled;i++)step(0);assert(filled);
 ZTR160Motion m={.enabled=1};assert(!zt_r158_game_modern_set(&g,&m));
 unsigned start=h.bank.bank.cursor.selected;
 for(unsigned j=0;j<30;j++){
  unsigned k=h.bank.bank.items[h.bank.bank.cursor.selected].kind;
  unsigned before=h.bank.bank.items[h.bank.bank.cursor.selected].amount;
  if(rom[0x11c1c+k])for(unsigned i=0;i<240;i++)step(16);else for(unsigned i=0;i<20;i++)step(0);
  for(unsigned i=0;i<20;i++)step(0);
  printf("selected=%u kind=%u amount=%u -> %u\n",h.bank.bank.cursor.selected,k,before,h.bank.bank.items[h.bank.bank.cursor.selected].amount);
  unsigned n=j<15?h.next:h.previous;
  if(j>=15){m.previous=1;assert(!zt_r158_game_modern_set(&g,&m));}
  for(unsigned i=0;i<600&&(j<15?h.next:h.previous)==n;i++)step(j<15?32:0);
  assert((j<15?h.next:h.previous)==n+1);
  m.previous=0;assert(!zt_r158_game_modern_set(&g,&m));for(unsigned i=0;i<30;i++)step(0);
  assert(h.bank.bank.cursor.selected==(start+(j<15?j+1:29-j))%15);check_display();
 }
 assert(fractional&&changes&&removals);printf("PASS heads=%u ammo_changes=%u fractional_weapon_debits=%u removals=%u scrolls=%u\n",heads,changes,fractional,removals,h.next+h.previous);
 g.tick_hook=NULL;zt_r158_game_stop(&g);return 0;
}
