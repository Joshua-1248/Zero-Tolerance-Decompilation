/* Normal collision enabled. Real campaign + responsive movement + extended
 * inventory. Use host movement and fire/cycle inputs, not direct movement
 * or ammo calls. Fill only through the existing diagnostic pickup dispatch. */
#define main r312_carousel_main
#include "test_r312_carousel.c"
#undef main
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);assert(!zt_r315_movement_set(&g,1));assert(!zt_r165_game_set_options(&g,0,0,1,0,0));assert(!g.cheats.no_clip);attached=highlights=fill_requested=filled=0;g.tick_hook=hook;
  for(unsigned j=0;j<600&&!attached;j++)step(0);
  assert(attached&&g.r315_real_campaign);
  fill_requested=1;for(unsigned j=0;j<600&&!filled;j++)step(0);
  assert(filled);
  unsigned start=h.bank.bank.cursor.selected,x=g.head_pose[1][0],y=g.head_pose[1][1],moved=0;
  ZTR160Motion m={.enabled=1};
  for(unsigned j=0;j<30;j++){
   unsigned next=h.next,prev=h.previous;
   m.forward=j%4<2?32767:-32767;m.lateral=j%4<2?-16000:16000;m.previous=j>=15;
   assert(!zt_r158_game_modern_set(&g,&m));
   for(unsigned i=0;i<600&&(j<15?h.next==next:h.previous==prev);i++)step(j<15?32:0);
   assert(j<15?h.next==next+1:h.previous==prev+1);
   m.previous=0;assert(!zt_r158_game_modern_set(&g,&m));
   for(unsigned i=0;i<30;i++)step(i<8?16:0);
   check_display();
   if(g.head_pose[1][0]!=x||g.head_pose[1][1]!=y)moved++;
   x=g.head_pose[1][0];y=g.head_pose[1][1];
   assert(h.bank.bank.cursor.selected==(start+(j<15?j+1:29-j))%15);
  }
  assert(moved&&h.bank.bank.cursor.selected==start);printf("PASS ch=%u combined movement/collision + fire + 30 carousel steps (%u changed poses)\n",ch,moved);g.tick_hook=NULL;zt_r158_game_stop(&g);
 }
}
