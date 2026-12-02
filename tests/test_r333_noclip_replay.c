/* Retail-backed no-clipping movement and disk rewind regression. */
#define ZT_R331_EMBED 1
#include "test_r331_lifecycle.c"
#undef ZT_R331_EMBED
#undef main
#define REPLAY 8u
static unsigned stage, progress, sequences, samples, quantity_changes, removals, scroll_changes;
static unsigned prior_kind[15],prior_amount[15],prior_selected,prior_valid;
static unsigned moved, prior_x, prior_y, bounds_checks;
static uint64_t reference[REPLAY], captured;
static void inventory_check(ZTR158Game*p){
 assert(p->cheats.no_clip);
 unsigned px=RD16(&p->cpu,0xff0dec),py=RD16(&p->cpu,0xff0dee);
 if(px<0x100||px>0x1eff||py<0x100||py>0x1eff)fprintf(stderr,"out of bounds %x,%x\n",px,py);
 assert(px>=0x100&&px<=0x1eff&&py>=0x100&&py<=0x1eff);bounds_checks++;
 if(prior_valid&&stage==1&&(px!=prior_x||py!=prior_y))moved++;
 prior_x=px;prior_y=py;
 const struct zt_r305_hooks*h=zt_r311_current(&p->cpu);
 if(!expanded){assert(!h);prior_valid=1;return;}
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
/* Controlled placement at the original game-loop head, then real controller motion. */
static unsigned place_x,place_y,place_pending;static int place_dx,place_dy;
static void place_at_head(ZTR158Game *game){
 assert(game==&g);if(!place_pending)return;
 unsigned x=place_x,y=place_y;int dx=place_dx,dy=place_dy;
 unsigned angle=0;for(;angle<512;angle++)if((int16_t)RD16(&g.cpu,0x8124+angle*4)==dx&&(int16_t)RD16(&g.cpu,0x8126+angle*4)==dy)break;
 assert(angle<512);
 WR16(&g.cpu,0xff0dec,x);WR16(&g.cpu,0xff0dee,y);WR16(&g.cpu,0xff0e04,angle);
 WR16(&g.cpu,0xff0e00,(uint16_t)dx);WR16(&g.cpu,0xff0e02,(uint16_t)dy);
 WR16(&g.cpu,0xff0df0,0);WR16(&g.cpu,0xff0df2,0);
 WR16(&g.cpu,0xff0e7e,0);WR16(&g.cpu,0xff0e80,0);place_pending=0;
}
static void place(unsigned x,unsigned y,int dx,int dy){
 place_x=x;place_y=y;place_dx=dx;place_dy=dy;place_pending=1;
 g.tick_hook=place_at_head;
 for(unsigned i=0;i<120&&place_pending;i++)step(0);
 assert(!place_pending);g.tick_hook=NULL;
}
static unsigned tile(unsigned x,unsigned y){unsigned grid=RD32(&g.cpu,0xff1024)&65535u;return g.ram[0x7bc6+g.ram[grid+y*32+x]];}
static void edges(void){
 printf("edge fixture selector=%u mode=%u\n",g.ram[0x28fc],expanded);
 unsigned xx=0,yy=0;
 for(unsigned y=2;y<29&&!xx;y++)for(unsigned x=2;x<28&&!xx;x++)if(tile(x,y)==0&&rom[0xe23e + tile(x+1,y)]==1){xx=x;yy=y;}
 assert(xx);
 for(unsigned en=0;en<2;en++){
  assert(!zt_r245_set_noclip(&g,en));place(xx*256+128,yy*256+128,256,0);
  unsigned max=0;
  for(unsigned i=0;i<48;i++){step(1);unsigned x=RD16(&g.cpu,0xff0dec);if(x>max)max=x;}
  printf("wall mode=%u no_clip=%u start=%04x wall=%04x max=%04x\n",expanded,en,xx*256+128,(xx+1)*256,max);
  assert(en?max>=(xx+1)*256:max<(xx+1)*256);
 }
 for(unsigned side=0;side<4;side++){
  int dx=side==0?256:side==1?-256:0,dy=side==2?256:side==3?-256:0;
  unsigned fixed=0;for(unsigned n=3;n<29&&!fixed;n++){
   unsigned x=dx>0?30:dx<0?1:n,y=dy>0?30:dy<0?1:n,p=tile(x,y);
   if(p==0||rom[0xe23e + p]==1)fixed=n*256+128;
  }assert(fixed);
  unsigned x=dx>0?0x1e80:dx<0?0x180:fixed,y=dy>0?0x1e80:dy<0?0x180:fixed;
  place(x,y,dx,dy);unsigned reached=0,expected=side%2?0x100:0x1eff;
  for(unsigned i=0;i<100;i++){
   step(1);unsigned a=RD16(&g.cpu,0xff0dec),b=RD16(&g.cpu,0xff0dee);
   assert(a>=0x100&&a<=0x1eff&&b>=0x100&&b<=0x1eff);
   if((dx?a:b)==expected)reached++;
  }
  printf("edge mode=%u side=%u limit=%04x hits=%u start=%04x,%04x end=%04x,%04x facing=%04x lock=%04x health=%04x selector=%u prop=%02x\n",expanded,side,expected,reached,x,y,RD16(&g.cpu,0xff0dec),RD16(&g.cpu,0xff0dee),RD16(&g.cpu,0xff0e04),RD16(&g.cpu,0xff0de2),RD16(&g.cpu,0xff0de4),g.ram[0x28fc],tile(x/256,y/256));assert(reached);
 }
}
/* Diagnostic selector setup at the original parked roster. The retail
 * level initializer still loads the complete authored map and starts play. */
static void boot_floor(unsigned selector){
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=expanded;
 assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
 for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);
 assert(zt_r165_game_intro_stage(&g)==5);
 for(unsigned i=0;i<2600&&!roster();i++)step(i%68<8?128:0);
 assert(roster());for(unsigned i=0;i<30;i++)step(0);
 for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(&g);i++){
  unsigned sp=g.cpu.a[7]&65535u;
  for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g.cpu,0xff0000u+j)==0xe10){g.ram[0x28fc]=(uint8_t)selector;break;}
  step(i%68<8?128:0);
 }
 assert(zt_r164_in_gameplay(&g)&&g.ram[0x28fc]==selector);
 assert(!zt_r165_game_set_options(&g,0,0,1,0,1));assert(!zt_r161_game_stabilize_set(&g,1));
 assert(!zt_r245_set_noclip(&g,1));for(unsigned i=0;i<90;i++)step(0);
}
int main(int argc,char**argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);snprintf(path,sizeof path,"/tmp/zt-r333-%ld.dat",(long)getpid());FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(expanded=0;expanded<=1;expanded++){
  sequences=samples=quantity_changes=removals=scroll_changes=moved=bounds_checks=0;phase=0;
  if(expanded){boot_exp(0);fill_request=1;g.tick_hook=observe;for(unsigned i=0;i<600&&fill_request!=2;i++)step(0);assert(fill_request==2);fill_request=0;}else boot(0);
  assert(!zt_r245_set_noclip(&g,1));assert(!zt_r165_game_set_options(&g,0,0,1,0,1));assert(!zt_r161_game_stabilize_set(&g,1));for(unsigned i=0;i<60;i++)step(0);
  g.tick_hook=combat;
  const unsigned buttons[]={1,1,17,2,4,1,32,8,1,16,2,32,17,17,32,16};
  const unsigned base=sizeof buttons/sizeof buttons[0];
  for(unsigned j=0;j<base+(expanded?12u:0u);j++){
   const unsigned input=j<base?buttons[j]:((j-base)%2?16u:32u);
   stage=0;progress=0;prior_valid=0;
   for(unsigned i=0;i<4000&&stage!=4;i++)step(stage==0||stage==2?0:input);
   if(stage!=4)fprintf(stderr,"timeout mode=%u sequence=%u stage=%u progress=%u\n",expanded,j,stage,progress);
   assert(stage==4);sequences++;
   for(unsigned i=0;i<12;i++)step(0);
   printf("PASS mode=%u sequence=%u input=%u replay_heads=%u\n",expanded,j,input,REPLAY);
  }
  assert(moved>0);if(expanded)assert(scroll_changes>0);
  printf("PASS mode=%u moving_heads=%u bounds_checks=%u\n",expanded,moved,bounds_checks);
  printf("PASS mode=%u sequences=%u replay_heads=%u inventory_checks=%u quantity_changes=%u removals=%u scroll_changes=%u\n",expanded,sequences,sequences*REPLAY,samples,quantity_changes,removals,scroll_changes);
  g.tick_hook=NULL;edges();
  loaded=&g;g.tick_hook=life;request(1,0);assert(g.cheats.no_clip);printf("PASS mode=%u floor 0 -> 1 with no-clipping\n",expanded);
  g.tick_hook=NULL;zt_r158_game_stop(&g);unlink(path);
 }
 for(expanded=0;expanded<=1;expanded++)for(unsigned selector=16;selector<=32;selector+=16){
  boot_floor(selector);edges();assert(g.ram[0x28fc]==selector);zt_r158_game_stop(&g);
  
 }
 return 0;
}
