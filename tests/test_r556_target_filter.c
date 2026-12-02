#include "bzt/bzt_weapon_r546.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(65536,1),*saved=malloc(65536);assert(rom&&ram&&saved);assert(fread(rom,1,3145728,f)==3145728);fclose(f);
 ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;
 WR32(&c,0xff104e,0xffa5fa);WR32(&c,0xff0e20,0xffa5fa+16*32+16);WR16(&c,0xff0dfa,0x1080);WR16(&c,0xff0dfc,0x1080);WR16(&c,0xff0e0e,256);WR16(&c,0xff0e10,0);
 /* Place an ordinary solid wall outside the player's radius-one scan. */
 unsigned prop=0;while(prop<256&&rom[0xec6c+prop]!=1)prop++;assert(prop<256);ram[0xa4ea+1]=prop;ram[0xa5fa+16*32+18]=1;
 BZTShot555 plan;uint32_t pc=0x14620;memcpy(saved,ram,65536);assert(!bzt_r555_shot_plan(&c,&pc,&plan)&&plan.allocate&&plan.impact.step==12&&plan.impact.x==0x1200-32&&plan.impact.y==0x1080);assert(!memcmp(saved,ram,65536));
 uint32_t actor=0;assert(bzt_r552_impact_record(&c,plan.impact.x,plan.impact.y,&actor)==1);assert(RD16(&c,actor+0x24)==(unsigned)plan.impact.x&&RD16(&c,actor+0x26)==(unsigned)plan.impact.y);assert(bzt_r554_impact_context(&c));
 /* Target selection mask: $40 standing, $80 positive height, $08 negative. */
 static const uint8_t filter[]={0x3d,0x7c,0x00,0x40,0x90,0x9e,0x4a,0x6e,0x8e,0x28,0x67,0x10,0x6b,0x08,0x3d,0x7c,0x00,0x80,0x90,0x9e,0x60,0x06,0x3d,0x7c,0x00,0x08,0x90,0x9e,0x38,0x28,0x00,0x04,0xc8,0x6e,0x90,0x9e,0x67,0x00,0x00,0x66};
 assert(!memcmp(rom+0x1e936,filter,sizeof filter));
 for(unsigned h=0;h<3;h++){WR16(&c,0xff0e28,h==0?0:h==1?16:0xfff0);memcpy(saved,ram,65536);pc=0x14620;assert(!bzt_r555_shot_plan(&c,&pc,&plan)&&plan.allocate&&!memcmp(saved,ram,65536));}
 WR16(&c,0xff0e28,0);
 for(unsigned i=0;i<3;i++){WR16(&c,actor+4,8u<<(i==0?0:i==1?3:4));memcpy(saved,ram,65536);pc=0x14620;assert(bzt_r555_shot_plan(&c,&pc,&plan)==-2&&pc==0x1e91e&&!memcmp(saved,ram,65536));}
 WR16(&c,actor+4,1);WR32(&c,actor+0x16,0xdead);memcpy(saved,ram,65536);pc=0x14620;assert(bzt_r555_shot_plan(&c,&pc,&plan)==-2&&pc==0x1e91e&&!memcmp(saved,ram,65536));WR32(&c,actor+0x16,0x1dc20);
 puts("PASS impact targeting filter at three heights; enemy masks and unknown callbacks guarded without writes");
 for(int i=0;i<4;i++){assert(bzt_r552_impact_update(&c,actor)==(i<3));}assert(!RD16(&c,BZT_R552_COUNT));
 puts("PASS ordinary shot plan, impact record and expiry");
 /* Pool-capacity rejection must precede weapon debit and other writes. */
 for(unsigned i=0;i<64;i++){uint32_t a;assert(bzt_r552_impact_record(&c,0x11e0,0x1080,&a)==1);}
 memcpy(saved,ram,65536);pc=0x14620;assert(bzt_r555_shot_plan(&c,&pc,&plan)==-2&&pc==0x141ec&&!memcmp(saved,ram,65536));
 for(unsigned i=0;i<64;i++){uint32_t a=RD32(&c,BZT_R552_HEAD);for(unsigned j=0;j<4;j++)assert(bzt_r552_impact_update(&c,a)==(j<3));}
 assert(!RD16(&c,BZT_R552_COUNT));puts("PASS full impact pool guard preserves RAM and all 64 slots recycle");
 /* The wall impact's radius-one scan sees this trigger; player's does not. */
 for(unsigned k=0;k<8;k++){
  ram[0xa5fa+15*32+18]=rom[0x149f0+k];memcpy(saved,ram,65536);pc=0x14620;assert(bzt_r555_shot_plan(&c,&pc,&plan)==-2&&pc==0x14ae6);assert(!memcmp(saved,ram,65536));ram[0xa5fa+15*32+18]=0;
  ram[0xa5fa+15*32+16]=rom[0x149f0+k];memcpy(saved,ram,65536);pc=0x14620;assert(bzt_r555_shot_plan(&c,&pc,&plan)==-2&&pc==0x14a10);assert(!memcmp(saved,ram,65536));ram[0xa5fa+15*32+16]=0;
 }
 puts("PASS 16 player/impact special-tile guards preserve all RAM");
 ram[0xa5fa+16*32+18]=0;pc=0x14620;assert(!bzt_r555_shot_plan(&c,&pc,&plan)&&!plan.allocate);puts("PASS clear shot without impact allocation");
 free(saved);free(ram);free(rom);return 0;
}
