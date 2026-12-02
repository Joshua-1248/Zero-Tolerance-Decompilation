/* Retail controller-driven discharge and depletion, no direct weapon calls. */
#define main r311_original_test_main
#include "test_r311_candidate.c"
#undef main
static void advance(void){unsigned n=h.next;for(unsigned i=0;i<600&&h.next==n;i++)step(32);assert(h.next==n+1);for(unsigned i=0;i<30;i++)step(0);}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);attached=highlights=fill_requested=filled=0;g.tick_hook=hook;for(unsigned j=0;j<600&&!attached;j++)step(0);assert(attached);
  printf("character %u start",ch);for(unsigned i=0;i<15;i++)if(h.bank.bank.items[i].kind)printf(" %u:%u",h.bank.bank.items[i].kind,h.bank.bank.items[i].amount);puts("");
  unsigned have=0;for(unsigned i=0;i<15;i++)have|=rom[0x11c1c+h.bank.bank.items[i].kind];
  if(!have){ /* Empty-start character: keep retail fist selection, then inject original pickup dispatcher. */
   unsigned start=h.bank.bank.cursor.selected;for(unsigned i=0;i<90;i++)step(i%60<8?16:0);assert(h.bank.bank.cursor.selected==start&&!h.bank.bank.items[start].kind);
   fill_requested=1;for(unsigned i=0;i<600&&!filled;i++)step(0);assert(filled);
  }
  unsigned n=0;while(!rom[0x11c1c+h.bank.bank.items[h.bank.bank.cursor.selected].kind]&&n++<15)advance();
  unsigned id=h.bank.bank.cursor.selected,phys=h.bank.view.view.selected_physical,k=h.bank.bank.items[id].kind,q=h.bank.bank.items[id].amount;
  assert(k&&rom[0x11c1c+k]&&q);printf(" selected=%u physical=%u kind=%u amount=%u\n",id,phys,k,q);
  unsigned prev=q,changes=0,frames=0;
  for(unsigned i=0;i<3600;i++){
   step(i%90<12?16:0);frames++;unsigned now=word(g.ram,0x1038+phys*4),kind=word(g.ram,0x1036+phys*4);
   if(now!=prev){printf("  debit frame=%u amount=%u -> %u kind=%u\n",i,prev,now,kind);assert(now<prev);prev=now;changes++;}
   if(!kind){assert(!now);break;}
   
  }
  assert(changes&&prev==0);for(unsigned j=0;j<90;j++)step(0);
  unsigned actual=word(g.ram,0x1038+phys*4),actual_kind=word(g.ram,0x1036+phys*4);
  printf("  before cycle native=%u/%u bank=%u/%u\n",actual_kind,actual,h.bank.bank.items[id].kind,h.bank.bank.items[id].amount);
  assert(h.bank.bank.items[id].kind==actual_kind&&h.bank.bank.items[id].amount==actual);
  advance();assert(h.bank.bank.items[id].kind==actual_kind&&h.bank.bank.items[id].amount==actual);
  for(unsigned j=0;j<14;j++)advance();
  assert(h.bank.bank.cursor.selected==id);phys=h.bank.view.view.selected_physical;assert(word(g.ram,0x1036+4*phys)==actual_kind&&word(g.ram,0x1038+4*phys)==actual);
  printf("PASS ch=%u weapon=%u debits=%u frames=%u persisted=%u\n",ch,k,changes,frames,actual);g.tick_hook=NULL;zt_r158_game_stop(&g);
 }
}
