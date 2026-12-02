/* Retail-backed mixed input and repeated disk rewind regression. */
#define ZT_R331_EMBED 1
#include "test_r331_lifecycle.c"
#undef ZT_R331_EMBED
#undef main
#define REPLAY 8u
static unsigned stage, progress, sequences, samples, quantity_changes, removals, scroll_changes;
static unsigned prior_kind[15],prior_amount[15],prior_selected,prior_valid;
static uint64_t reference[REPLAY], captured;
static void inventory_check(ZTR158Game*p){
 const struct zt_r305_hooks*h=zt_r311_current(&p->cpu);
 if(!expanded){assert(!h);return;}
 assert(h&&!h->retired&&!h->suspended&&!h->depth);
 unsigned mask=0;
 for(unsigned i=0;i<15;i++){
  unsigned k=h->bank.bank.items[i].kind,a=h->bank.bank.items[i].amount;
  assert(k<=14);if(k){assert(!(mask&(1u<<k)));mask|=1u<<k;}
  if(prior_valid&&stage==1){if(k&&k==prior_kind[i]&&a<prior_amount[i])quantity_changes++;if(!k&&prior_kind[i])removals++;}
  prior_kind[i]=k;prior_amount[i]=a;
 }
 unsigned selected=h->bank.bank.cursor.selected;assert(selected<15);
 if(prior_valid&&stage==1&&selected!=prior_selected)scroll_changes++;
 prior_selected=selected;prior_valid=1;
 for(unsigned i=0;i<5;i++){
  unsigned l=h->bank.view.view.logical[i];assert(l<15);
  unsigned k=RD16(&p->cpu,0xff1036+4*i),a=k?RD16(&p->cpu,0xff1038+4*i):0;
  assert(h->bank.bank.items[l].kind==k&&h->bank.bank.items[l].amount==a);
  assert(p->r312_inventory_kind[i]==k&&p->r312_inventory_amount[i]==a);
 }samples++;
}
static void combat(ZTR158Game*p){
 if(stage==0){if(zt_r324_save(p,path))return;captured=digest(p);prior_valid=0;inventory_check(p);stage=1;progress=0;return;}
 if(stage==1){inventory_check(p);reference[progress++]=digest(p);if(progress==REPLAY)stage=2;return;}
 if(stage==2){if(zt_r324_load(p,path))return;assert(digest(p)==captured);progress=0;stage=3;prior_valid=0;return;}
 if(stage==3){inventory_check(p);uint64_t actual=digest(p);if(actual!=reference[progress])fprintf(stderr,"replay divergence sequence=%u head=%u expected=%016llx actual=%016llx\n",sequences,progress,(unsigned long long)reference[progress],(unsigned long long)actual);assert(actual==reference[progress]);if(++progress==REPLAY)stage=4;}
}
int main(int argc,char**argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);snprintf(path,sizeof path,"/tmp/zt-r332-%ld.dat",(long)getpid());FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(expanded=0;expanded<=1;expanded++){
  sequences=samples=quantity_changes=removals=scroll_changes=0;phase=0;
  if(expanded){boot_exp(0);fill_request=1;g.tick_hook=observe;for(unsigned i=0;i<600&&fill_request!=2;i++)step(0);assert(fill_request==2);fill_request=0;}else boot(0);
  assert(!zt_r161_game_stabilize_set(&g,1));for(unsigned i=0;i<60;i++)step(0);
  g.tick_hook=combat;
  const unsigned buttons[]={16,32,17,0,16,32,16,4,32,16,0,32,16,17,32,16};
  const unsigned base=sizeof buttons/sizeof buttons[0];
  for(unsigned j=0;j<base+(expanded?60u:0u);j++){
   const unsigned input=j<base?buttons[j]:((j-base)%2?16u:32u);
   stage=0;progress=0;prior_valid=0;
   for(unsigned i=0;i<4000&&stage!=4;i++)step(stage==0||stage==2?0:input);
   if(stage!=4)fprintf(stderr,"timeout mode=%u sequence=%u stage=%u progress=%u\n",expanded,j,stage,progress);
   assert(stage==4);sequences++;
   for(unsigned i=0;i<12;i++)step(0);
   printf("PASS mode=%u sequence=%u input=%u replay_heads=%u\n",expanded,j,input,REPLAY);
  }
  if(expanded)assert(scroll_changes==35&&quantity_changes>0);
  printf("PASS mode=%u sequences=%u replay_heads=%u inventory_checks=%u quantity_changes=%u removals=%u scroll_changes=%u\n",expanded,sequences,sequences*REPLAY,samples,quantity_changes,removals,scroll_changes);
  g.tick_hook=NULL;zt_r158_game_stop(&g);unlink(path);
 }
 return 0;
}
