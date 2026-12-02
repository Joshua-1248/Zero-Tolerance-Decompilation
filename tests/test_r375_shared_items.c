#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_shared_items.h"
#include "../new/multiplayer/zt_mp_damage.h"
extern void f_00D800(ZTCpu *);
extern void f_00D7DC(ZTCpu *);
extern void f_00D7C0(ZTCpu *);
extern void f_0186B8(ZTCpu *);
static ZTCpu scratch_cpu(uint8_t *r,const uint8_t *cart,size_t len){ZTCpu c={0};c.ram=r;c.rom=cart;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;return c;}
static int receipt(void *user,uint8_t *r,const uint8_t *cart,size_t len,unsigned kind){(void)user;ZTCpu c=scratch_cpu(r,cart,len);c.d[0]=kind;zt_r305_test_pickup(&c);if(c.fault||c.a[7]!=0xfff004)return -1;return (uint16_t)c.d[7]==0;}
static int broken_receipt(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned kind){(void)u;(void)cart;(void)len;(void)kind;memset(r,0xaa,65536);return -1;}
static void distance_test(void){unsigned cases=0;uint32_t seed=0x76543210;
 for(unsigned i=0;i<65536;i++){seed=seed*1664525u+1013904223u;ZTCpu c=scratch_cpu(ram,rom,sizeof rom);c.d[0]=i;c.d[1]=seed>>16;f_00D7C0(&c);assert(!c.fault&&c.a[7]==0xfff004&&(uint16_t)c.d[0]==zt_mp_native_distance(i,(uint16_t)(seed>>16)));cases++;}
 for(int x=-128;x<=128;x++)for(int y=-128;y<=128;y++){ZTCpu c=scratch_cpu(ram,rom,sizeof rom);c.d[0]=(uint16_t)x;c.d[1]=(uint16_t)y;f_00D7C0(&c);assert(!c.fault&&(uint16_t)c.d[0]==zt_mp_native_distance((uint16_t)x,(uint16_t)y));cases++;}
 printf("PASS %u native distance comparisons\n",cases);
}
static void stop_contact(ZTCpu*c){if(c->last_pc==0x1871a||c->last_pc==0x18726||c->last_pc==0x187a0)zt_cpu_fault(c,c->last_pc,0x375c);}
static void contact_test(void){unsigned cases=0;ZtMpActorLife life={0};
 for(int x=-104;x<=104;x+=4)for(int y=-104;y<=104;y+=4)for(unsigned status=2;status<=4;status++){
  memset(ram,0,sizeof ram);ram[0x28fc]=0x10;w(0x24e8,1);l(0x24ea,0xff11e8);l(0x11e8+6,0xff119c);w(0x11e8+32,0x1000+x);w(0x11e8+34,0x1000+y);ram[0x11e8+52]=(uint8_t)status;w(0x119c+32,0x1000);w(0x119c+34,0x1000);
  ZtMpActorSnapshot s;assert(zt_mp_actor_snapshot(ram,&s)&&zt_mp_life_update(&life,&s));ZTCpu c=scratch_cpu(ram,rom,sizeof rom);c.a[0]=0xff11e8;c.raster_hook=stop_contact;c.raster_at=0;f_0186B8(&c);assert(c.fault_info==0x375c);int expected=c.fault_pc==0x18726;assert(expected==zt_mp_contact_186b8(&life,0x10,0,1,0x1000,0x1000));cases++;
 }
 printf("PASS %u original pickup contact branch comparisons (stopped before receipt or distant update)\n",cases);
}
static void life_test(void){ZtMpActorLife life={0};ZtMpActorSnapshot s={.level=7,.count=64,.occupied=UINT64_MAX};for(unsigned i=0;i<64;i++)s.order[i]=(uint8_t)i;assert(zt_mp_life_update(&life,&s));for(unsigned i=0;i<64;i++)assert(zt_mp_life_matches(&life,7,i,1));
 for(unsigned round=0;round<64;round++){unsigned i=round;assert(zt_mp_life_retire(&life,i,1));assert(!zt_mp_life_matches(&life,7,i,1));assert(zt_mp_life_update(&life,&s));assert(zt_mp_life_matches(&life,7,i,2));assert(!zt_mp_life_retire(&life,i,1));}
 ZtMpActorLife before=life;s.order[1]=0;assert(!zt_mp_life_update(&life,&s)&&!memcmp(&before,&life,sizeof life));s.order[1]=1;s.level=8;assert(!zt_mp_life_update(&life,&s));s.level=7;s.count=0;s.occupied=0;assert(zt_mp_life_update(&life,&s));s.count=1;s.occupied=1;s.order[0]=0;assert(zt_mp_life_update(&life,&s)&&zt_mp_life_matches(&life,7,0,3));puts("PASS 64 slot retire/reuse cycles, observed despawn, stale/cross-level/malformed rejection");}
static void center_bank(struct zt_native_bank *b){assert(!zt_native_import(b,ram,sizeof ram,rom,sizeof rom));assert(!zt_scroll_init(&b->bank.cursor,(b->bank.cursor.selected+13u)%15u,b->bank.cursor.selected));assert(!zt_native_publish(b,ram,sizeof ram,rom,sizeof rom));}
static unsigned findkind(const struct zt_native_bank *b,unsigned kind){for(unsigned i=0;i<15;i++)if(b->bank.items[i].kind==kind)return i;return 15;}
static void expanded_one(unsigned rotation,unsigned selection){init(1,0,0,selection);struct zt_native_bank bank;center_bank(&bank);ZtMpPickupWorld world={.level=0x10};
 for(unsigned j=0;j<14;j++){unsigned k=1+(j+rotation)%14;assert(zt_mp_pick_publish(&world,j,1,k,0));uint8_t prior[65536];memcpy(prior,ram,sizeof prior);int rc=zt_mp_expanded_collect(&world,&bank,ram,0,j,1,rom,sizeof rom,receipt,NULL);if(rc!=1)fprintf(stderr,"grant rot=%u sel=%u k=%u rc=%d\n",rotation,selection,k,rc);assert(rc==1);unsigned i=findkind(&bank,k);assert(i<15&&bank.bank.items[i].amount==((unsigned)rom[0x11222+2*k]*256+rom[0x11223+2*k]));assert(world.entry[j].collected_by==1);assert(!memcmp(prior+0x11e8,ram+0x11e8,0x24ea-0x11e8)&&!memcmp(prior+0xde2,ram+0xde2,4));assert(!zt_native_sync(&bank,ram,sizeof ram));assert(!zt_native_cycle(&bank,1,ram,sizeof ram,rom,sizeof rom));}
 for(unsigned k=1;k<=14;k++){unsigned i=findkind(&bank,k);assert(i<15);uint16_t cap=(uint16_t)((unsigned)rom[0x11240+2*k]*256+rom[0x11241+2*k]);assert(zt_mp_pick_publish(&world,k-1,2,k,cap));struct zt_native_bank old=bank;uint8_t prior[65536];memcpy(prior,ram,sizeof prior);int rc=zt_mp_expanded_collect(&world,&bank,ram,0,k-1,2,rom,sizeof rom,receipt,NULL);if(old.bank.items[i].amount==cap){assert(rc==0&&!memcmp(&old,&bank,sizeof bank)&&!memcmp(prior,ram,sizeof ram)&&!world.entry[k-1].collected_by);}else{assert(rc==1&&bank.bank.items[i].amount==cap);} }
 assert(zt_mp_pick_publish(&world,63,1,8,1));struct zt_native_bank old=bank;uint8_t prior[65536];memcpy(prior,ram,sizeof prior);assert(zt_mp_expanded_collect(&world,&bank,ram,0,63,1,rom,sizeof rom,broken_receipt,NULL)==-1);assert(!memcmp(&old,&bank,sizeof bank)&&!memcmp(prior,ram,sizeof ram)&&!world.entry[63].collected_by);
 w(0x0002,1);assert(zt_mp_expanded_collect(&world,&bank,ram,0,63,1,rom,sizeof rom,receipt,NULL)==2);w(0x0002,0);w(0xde2,1);assert(zt_mp_expanded_collect(&world,&bank,ram,0,63,1,rom,sizeof rom,receipt,NULL)==0);w(0xde2,0);assert(zt_mp_expanded_collect(&world,&bank,ram,0,63,2,rom,sizeof rom,receipt,NULL)==-1);
}
static void expanded(void){for(unsigned r=0;r<14;r++)for(unsigned s=0;s<5;s++)expanded_one(r,s);puts("PASS 70 full fourteen-item banks, 980 grants, 980 max-refill attempts, 70 rollback/busy/phase fixtures");}
static void native_sweep(void){unsigned records=0;for(unsigned slot=0;slot<48;slot++){ZTR158Game*g=boot(slot);ZtMpActorLife life={0};for(unsigned t=0;t<120;t++){step(g,t%60<20?1:0);if(t%15==14){ZtMpActorSnapshot s;assert(zt_mp_actor_snapshot(g->head_ram,&s)&&zt_mp_life_update(&life,&s));records+=s.count;}}
 memcpy(ram,g->head_ram,sizeof ram);w(0xde2,0);w(0x0002,0);struct zt_native_bank bank;center_bank(&bank);ZtMpPickupWorld world={.level=slot};for(unsigned k=1;k<=14;k++){assert(zt_mp_pick_publish(&world,k-1,1,k,0));int rc=zt_mp_expanded_collect(&world,&bank,ram,0,k-1,1,rom,sizeof rom,receipt,NULL);assert(rc==0||rc==1);assert(findkind(&bank,k)<15);}
 printf("native slot=%02x final records=%u\n",slot,life.snapshot.count);zt_r158_game_stop(g);free(g);}printf("PASS 48 native maps, 384 snapshot updates, %u observed records, 672 scratch expanded receipts\n",records);}
static void stop_damage(ZTCpu*c){if(c->last_pc==0xd89e)zt_cpu_fault(c,c->last_pc,0x375d);}
static void damage_test(void){unsigned cases=0,hit=0;const unsigned mods[]={0,1,0xffff},vests[]={0xffff,0,5},healths[]={0,1,15,50,100};
 for(unsigned k=0;k<5;k++)for(unsigned m=0;m<3;m++)for(unsigned v=0;v<3;v++)for(unsigned h=0;h<5;h++)for(unsigned ph=0;ph<2;ph++)for(unsigned mag=0;mag<=0x500;mag+=7){
  memset(ram,0,sizeof ram);ram[0x28fc]=0x10;w(0xde4,healths[h]);w(0xde6,0x55);w(0xde2,ph);w(0x1030,k);w(0xe1a,mods[m]);w(0x1064,vests[v]);w(0xe20,(h&1)?4:0);w(0x1072,h);
  ZtMpDamageActor a,b;assert(zt_mp_damage_capture(ram,&a));int rc=zt_mp_damage_stage(&a,0x10,(uint16_t)mag,rom,sizeof rom);ZTCpu c=scratch_cpu(ram,rom,sizeof rom);c.d[0]=mag;c.raster_hook=stop_damage;c.raster_at=0;f_00D800(&c);assert((!c.fault&&c.a[7]==0xfff004)||(c.fault_info==0x375d&&c.fault_pc==0xd89e));assert(rc==(c.fault_info==0x375d));assert(zt_mp_damage_capture(ram,&b));assert(a.health==b.health&&a.previous_health==b.previous_health&&a.phase==b.phase&&a.character==b.character&&a.modifier==b.modifier&&a.vest_reference==b.vest_reference&&a.reaction==b.reaction&&a.flash==b.flash);hit+=(unsigned)rc;cases++;
 }
 ZtMpDamageActor a,b;assert(zt_mp_damage_capture(ram,&a));b=a;assert(zt_mp_damage_stage(&a,0x11,0,rom,sizeof rom)==-1&&!memcmp(&a,&b,sizeof a));printf("PASS %u native damage-stage comparisons (%u reaction-stage entries), cross-level guard\n",cases,hit);
}
static void contact_contention(void){ZtMpActorLife life={0};ZtMpActorSnapshot s={.level=0x10,.count=1,.occupied=1};s.record[0][32]=0x10;s.record[0][34]=0x10;s.record[0][52]=3;assert(zt_mp_life_update(&life,&s));ZtMpPickupWorld wld={.level=0x10};assert(zt_mp_pick_publish(&wld,0,1,8,0));ZtMpInventoryActor a;init(8,0,0,0);assert(zt_mp_inventory_capture(ram,&a));assert(zt_mp_collect_186b8(&wld,&life,&a,0,0,1,0x1060,0x1000,rom,sizeof rom)==0&&!wld.entry[0].collected_by);assert(zt_mp_collect_186b8(&wld,&life,&a,0,0,1,0x105f,0x1000,rom,sizeof rom)==1);assert(zt_mp_life_retire(&life,0,1));assert(zt_mp_life_update(&life,&s));assert(zt_mp_pick_publish(&wld,0,2,8,0));assert(zt_mp_collect_186b8(&wld,&life,&a,0,0,1,0x1000,0x1000,rom,sizeof rom)==-1);
 struct zt_native_bank banks[36];static uint8_t states[36][65536];for(unsigned p=0;p<36;p++){init(8,0,0,p%5);center_bank(&banks[p]);memcpy(states[p],ram,sizeof ram);}
 for(unsigned p=0;p<36;p++)assert(zt_mp_expanded_collect_186b8(&wld,&life,&banks[p],states[p],p,0,2,p==0?0x1060:0x105f,0x1000,rom,sizeof rom,receipt,NULL)==(p==1?1:0));
 for(unsigned p=0;p<36;p++)assert((findkind(&banks[p],8)<15)==(p==1));
 assert(wld.entry[0].collected_by==2);puts("PASS integrated native contact + original/expanded inventory, 36-participant contention and stale identity");}
static int native_hit(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned fire,uint16_t mag,uint16_t dx,uint16_t dy){(void)u;ZTCpu c=scratch_cpu(r,cart,len);c.d[0]=mag;c.d[3]=dx;c.d[4]=dy;if(fire)f_00D7DC(&c);else f_00D800(&c);if(c.fault||c.a[7]!=0xfff004){fprintf(stderr,"native hit fire=%u magnitude=%u pc=%x fault=%x sp=%x\n",fire,mag,c.fault_pc,c.fault_info,c.a[7]);return -1;}return 1;}
static int broken_hit(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned f,uint16_t m,uint16_t dx,uint16_t dy){(void)u;(void)cart;(void)len;(void)f;(void)m;(void)dx;(void)dy;memset(r,0xaa,65536);return -1;}
static void full_damage(void){unsigned cases=0;static uint8_t reference[65536],prior[65536];
 for(unsigned fire=0;fire<2;fire++)for(unsigned armor=0;armor<4;armor++)for(unsigned character=0;character<5;character++)for(unsigned mag=0;mag<=1024;mag+=128){
  unsigned kind=fire?5:3;init(kind,0,0,0);w(0xde4,100);w(0xde6,100);w(0x1030,character);if(armor){w(0x1036,kind);w(0x1038,armor==1?0x100:armor==2?0x200:0x800);ram[0x104f]=1;w(fire?0x1066:0x1064,0);}
  memcpy(reference,ram,sizeof ram);memcpy(prior,ram,sizeof ram);assert(native_hit(NULL,reference,rom,sizeof rom,fire,mag,0x100,0x80)==1);assert(zt_mp_native_hit(ram,NULL,0x10,fire,mag,0x100,0x80,rom,sizeof rom,native_hit,NULL)==1);
  static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0x1072,0x1074},{0x2728,0x272a}};for(unsigned i=0;i<sizeof spans/sizeof spans[0];i++)assert(!memcmp(ram+spans[i][0],reference+spans[i][0],spans[i][1]-spans[i][0]));assert(!memcmp(ram+0x11e8,prior+0x11e8,0x24ea-0x11e8));cases++;
 }
 printf("PASS %u complete original injury/debit scratch transactions\n",cases);
 for(unsigned fire=0;fire<2;fire++)for(unsigned quantity=1;quantity<=3;quantity++){
  unsigned kind=fire?5:3;init(kind,0,0,0);w(0xde4,100);struct zt_native_bank bank;center_bank(&bank);ZtMpPickupWorld wld={.level=0x10};for(unsigned k=1;k<=14;k++){assert(zt_mp_pick_publish(&wld,k-1,1,k,k==kind?(uint16_t)(quantity*256):0));assert(zt_mp_expanded_collect(&wld,&bank,ram,0,k-1,1,rom,sizeof rom,receipt,NULL)==1);}
  unsigned id=findkind(&bank,kind);assert(id<15);while((unsigned)ram[(fire?0x1066:0x1064)+1]!=5u)assert(!zt_native_cycle(&bank,1,ram,sizeof ram,rom,sizeof rom));
  struct zt_native_bank old=bank;memcpy(prior,ram,sizeof ram);assert(zt_mp_native_hit(ram,&bank,0x10,fire,0,256,128,rom,sizeof rom,broken_hit,NULL)==-1&&!memcmp(prior,ram,sizeof ram)&&!memcmp(&old,&bank,sizeof bank));
  for(unsigned j=0;j<quantity;j++){assert(zt_mp_native_hit(ram,&bank,0x10,fire,0,256,128,rom,sizeof rom,native_hit,NULL)==1);assert(bank.bank.items[id].amount==(quantity-j-1)*256);assert((bank.bank.items[id].kind==kind)==(j+1<quantity));assert(zt_native_sync(&bank,ram,sizeof ram)==0);assert(((unsigned)ram[0xde4]*256+ram[0xde5])==100);}
  assert(zt_mp_native_hit(ram,&bank,0x10,fire,0,256,128,rom,sizeof rom,native_hit,NULL)==1);assert(((unsigned)ram[0xde4]*256+ram[0xde5])<100);for(unsigned k=1;k<=14;k++)if(k!=kind){unsigned at=findkind(&bank,k);assert(at<15&&bank.bank.items[at].amount==old.bank.items[at].amount);} 
 }
 puts("PASS six expanded hidden-armor depletion sequences, damage after depletion, independent bank items and fault rollback");
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));distance_test();contact_test();life_test();expanded();contact_contention();damage_test();full_damage();native_sweep();return 0;}
