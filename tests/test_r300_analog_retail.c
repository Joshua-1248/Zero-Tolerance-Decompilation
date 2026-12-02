#include "native_game_r158.h"
#include "native_controls_r159.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152];
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(void){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(!zt_r165_game_set_options(&g,0,0,1,1,0));}
static int rw(const uint8_t *p,unsigned o){return (int16_t)((p[o]<<8)|p[o+1]);}
static unsigned n;static struct {int target,speed,delta,vectors;} obs[512];
static void observe(ZTR158Game *p){assert(n<512);unsigned h=p->head_pose[1][2];obs[n].target=rw(p->head_ram,0xe80);obs[n].speed=rw(p->head_ram,0xe7e);obs[n].delta=((h-p->head_pose[0][2]+256u)&511u)-256;obs[n].vectors=rw(p->head_ram,0xe00)==rw(rom,0x8124+4*h)&&rw(p->head_ram,0xe02)==rw(rom,0x8126+4*h);n++;}
static void run(ZTR159Controls *cfg,ZTHostGamepadR151 *pad,unsigned char *keys,int raw,int expected,int digital){
 pad->axes[3]=(int16_t)raw;ZTR160Motion m;uint8_t b;zt_r160_modern_sample(cfg,keys,pad,&m,&b);assert(!b);assert(!zt_r158_game_modern_set(&g,&m));n=0;
 for(unsigned i=0;i<100&&n<6;i++)step(0);
 unsigned found=0;int first=0,last=0;for(unsigned i=0;i<n;i++)if(obs[i].target==expected){if(!found)first=obs[i].speed;last=obs[i].speed;assert(obs[i].vectors);assert(obs[i].delta==obs[i].speed);if(!digital)assert(obs[i].speed==expected);found++;}
 assert(found>=3);printf("raw=%d target=%d first=%d last=%d matching ticks=%u digital=%d\n",raw,expected,first,last,found,digital);if(digital==1)assert(first>0&&first<16&&last>first);if(digital==2)assert(first>0&&first<16&&last<first);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));boot();
 ZTR159Controls cfg;zt_r159_controls_defaults(&cfg);ZTHostGamepadR151 pad;zt_host_pad_init(&pad);pad.enabled=1;pad.fd=0;pad.axis_count=4;unsigned char keys[ZT_R159_ACTIONS]={0};
 g.tick_hook=observe;run(&cfg,&pad,keys,32767,16,0);run(&cfg,&pad,keys,21299,8,0);run(&cfg,&pad,keys,-32767,-16,0);run(&cfg,&pad,keys,-15565,-4,0);run(&cfg,&pad,keys,0,0,0);
 keys[ZT_R159_TURN_RIGHT]=1;run(&cfg,&pad,keys,0,16,1);keys[ZT_R159_TURN_RIGHT]=0;run(&cfg,&pad,keys,0,0,2);
 g.tick_hook=NULL;zt_r158_game_stop(&g);puts("PASS retail original motion integration, immediate proportional analog yaw and original digital ramp");return 0;
}
