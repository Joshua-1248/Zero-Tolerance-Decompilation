#define _POSIX_C_SOURCE 200809L
#define main old_carousel_main
#include "test_r312_carousel.c"
#undef main
#include "zt_inventory_persist_r309.h"
#include <stdlib.h>
#include <unistd.h>
extern void f_058720(ZTCpu*);
static uint8_t detached[65536];
static struct zt_native_bank target;
static unsigned restored;
static unsigned stack_has(unsigned low,unsigned high){unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+200;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=low&&v<high)return 1;}return g.irq_pc>=low&&g.irq_pc<high;}
static void press(unsigned b){for(unsigned i=0;i<5;i++)step(b);for(unsigned i=0;i<6;i++)step(0);}
static unsigned row(void){return word(g.ram,0x6e4);}
static unsigned col(void){return word(g.ram,0x6e2);}
static void navigate(unsigned r,unsigned c){for(unsigned i=0;i<20&&row()!=r;i++)press(row()>r?1:2);assert(row()==r);for(unsigned i=0;i<12&&col()!=c;i++)press(col()>c?4:8);assert(col()==c);}
static void observe(ZTR158Game *game){const struct zt_r305_hooks *p=zt_r311_current(&game->cpu);if(!p||!p->restores||p->retired||p->suspended)return;for(unsigned i=0;i<15;i++){assert(p->restored.bank.items[i].kind==target.bank.items[i].kind);assert(p->restored.bank.items[i].amount==target.bank.items[i].amount);}assert(p->restored.bank.cursor.selected==13&&p->restored.active_mask==31);restored=1;}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2||argc==3);unsigned mismatch=argc==3;FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 char dir[]="/tmp/zt318-XXXXXX",path[256];assert(mkdtemp(dir));assert(snprintf(path,sizeof path,"%s/record.zti",dir)>0);
 ZTCpu c={0};c.ram=detached;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff5000;c.step_limit=1000000;
 for(unsigned i=0;i<5;i++){detached[0x28ec+i]=1;}detached[0x28fb]=100;detached[0x28fc]=31;
 PUSH32(&c,0xdead);f_058720(&c);assert(!c.fault&&c.a[7]==0xfff000);uint8_t key[9];memcpy(key,detached+0x5000,9);
 target.bank.reserved=14;target.bank.cursor=(struct zt_scroll){11,13};target.active_mask=31;
 for(unsigned i=0;i<14;i++)target.bank.items[i]=(struct zt_scroll_item){(uint16_t)(i+1),(uint16_t)(4096+3*i),0};
 uint8_t saved_key[9];memcpy(saved_key,key,9);if(mismatch)saved_key[0]=key[0]=='A'?'B':'A';
 assert(!zt_r309_save(path,&target,saved_key,rom,sizeof rom));assert(!setenv("ZT_INVENTORY_CONTINUATION_LOAD",path,1));
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
 for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++){step(0);}assert(zt_r165_game_intro_stage(&g)==5);
 if(!word(g.ram,0x872))press(128);
 for(unsigned i=0;i<100&&word(g.ram,0x872)!=2;i++)step(2);
 printf("title option=%u pc=%x\n",word(g.ram,0x872),g.irq_pc);press(64);
 for(unsigned i=0;i<1000&&!stack_has(0x10b120,0x10b3d1);i++){step(0);}assert(stack_has(0x10b120,0x10b3d1));printf("options selection=%u\n",word(g.ram,0x2704));
 for(unsigned i=0;i<60;i++){step(0);}for(unsigned i=0;i<6&&word(g.ram,0x2704)!=0;i++){press(2);}assert(word(g.ram,0x2704)==0);press(64);
 for(unsigned i=0;i<1000&&!stack_has(0x5819e,0x584b0);i++){step(0);}assert(stack_has(0x5819e,0x584b0));printf("password editor row=%u col=%u len=%u key=%.9s\n",row(),col(),word(g.ram,0x6e6),key);
 for(unsigned j=0;j<9;j++){const uint8_t *p=memchr(rom+0x585a2,key[j],64);assert(p);unsigned k=(unsigned)(p-(rom+0x585a2));navigate(k/8,k%8);press(64);assert(word(g.ram,0x6e6)==j+1&&g.ram[0x6e8+j]==key[j]);}
 navigate(8,5);press(64);for(unsigned i=0;i<1000&&!stack_has(0x10b120,0x10b3d1);i++){step(0);}assert(!memcmp(g.ram+0xa,key,9));printf("password accepted by original screen, options=%u\n",word(g.ram,0x2704));
 for(unsigned i=0;i<6&&word(g.ram,0x2704)!=5;i++){press(1);}assert(word(g.ram,0x2704)==5);press(128);printf("after options exit pc=%x title=%u stage=%d\n",g.irq_pc,word(g.ram,0x872),zt_r165_game_intro_stage(&g));for(unsigned i=0;i<1000&&zt_r165_game_intro_stage(&g)!=5;i++){step(0);}
 assert(!zt_r161_game_stabilize_set(&g,1));g.tick_hook=observe;for(unsigned i=0;i<4000&&!zt_r164_in_gameplay(&g);i++){step(i%68<8?128:0);}printf("end pc=%x stage=%d roster=%d title=%u bank restored=%u\n",g.irq_pc,zt_r165_game_intro_stage(&g),roster(),word(g.ram,0x872),restored);assert(zt_r164_in_gameplay(&g));for(unsigned i=0;i<90;i++)step(0);assert(restored==!mismatch);g.tick_hook=hook;attached=0;for(unsigned i=0;i<100&&!attached;i++)step(0);assert(attached);printf("level=%u initial tick=%llu\n",g.ram[0x28fc],(unsigned long long)g.ticks);assert(g.ram[0x28fc]==32);assert(word(g.ram,0xdec)==0x1880&&word(g.ram,0xdee)==0x1c80);ZTR160Motion m={.enabled=1};assert(!zt_r158_game_modern_set(&g,&m));printf("pose=%04x,%04x bank=%u sp=%08x\n",word(g.ram,0xdec),word(g.ram,0xdee),h.bank.bank.cursor.selected,g.cpu.a[7]);circuit(h.bank.bank.cursor.selected,1);circuit(h.bank.bank.cursor.selected,-1);fill_requested=1;for(unsigned i=0;i<600&&!filled;i++)step(0);assert(filled);circuit(h.bank.bank.cursor.selected,1);circuit(h.bank.bank.cursor.selected,-1);assert(g.r322_inventory_fault.stage==ZT_INV_CYCLE_COMPLETE&&g.r322_inventory_fault.sp_after==g.r322_inventory_fault.sp_before+4u);printf("PASS %u forward and %u reverse steps at selector 32, stabilization on\n",h.next,h.previous);printf("PASS password-screen-to-campaign %s\n",mismatch?"mismatched companion rejected, retail campaign continued":"restored all 15 slots and quantities");g.tick_hook=NULL;zt_r158_game_stop(&g);assert(!unlink(path));assert(!rmdir(dir));return 0;
}
