#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
static void check_health(BZTFrontend*f,unsigned hp){unsigned tile=w(f->vdp.vram+0xc4ca)&0x7ff;unsigned number=hp?hp-1:0;uint32_t color=number>80?0x77777777u:number>60?0x76767676u:number>40?0x66666666u:number>20?0x65656565u:0x55555555u,rot=(color>>4)|(color<<28);for(unsigned d=0;d<2;d++)for(unsigned i=0;i<8;i++)assert(l(f->vdp.vram+32*(tile+d)+4*i)==(l(f->rom+0x1641e0+32*(d?number%10:number/10)+4*i)|(i&1?rot:color)));}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned ticks=0,health=0,vest=0;
 for(unsigned ch=0;ch<5;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);putw(f->ram+0x109a,0xffff);putw(f->ram+0x107c,0);putw(f->ram+0x107e,0);putw(f->ram+0xdf2,51);putw(f->ram+0xe28,0);putw(f->ram+0xdf0,0);f->ram[0x915]=0;putw(f->ram+0x10a8,0);
  unsigned damage=ch==3?3:ch==4?2:4;assert(!bzt_frontend_player_damage(f,768,768,0,1));assert(w(f->ram+0xdf2)==51-damage&&w(f->ram+0xdf4)==51);assert(w(f->ram+0xdfe)==0&&w(f->ram+0xe00)==0);assert(w(f->ram+0x910)==1&&l(f->ram+0x8d0)==0x21082);check_health(f,51-damage);health++;
  unsigned timer=w(f->ram+0x10a8);assert(timer);unsigned shown=0;for(unsigned i=0;i<24;i++){unsigned prior=timer;complete(f,0);timer=timer>3?timer-3:0;assert(w(f->ram+0x10a8)==timer);if(prior)assert(w(f->vdp.cram+126)==timer);if(w(f->ram+0x912)){assert(w(f->vdp.vram+0xca04)==w(f->rom+0x20a3c+2*('H'-32)));shown++;}ticks++;}assert(shown&&!w(f->ram+0x910)&&!w(f->ram+0x912));
  f->cheats.infinite_health=1;unsigned old=w(f->ram+0xdf2);assert(!bzt_frontend_player_damage(f,768,768,0,1)&&w(f->ram+0xdf2)==old&&w(f->ram+0x10a8)>0);check_health(f,old);health++;f->cheats.infinite_health=0;f->cheats.invincibility=1;uint8_t before[65536];memcpy(before,f->ram,sizeof before);assert(!bzt_frontend_player_damage(f,768,768,0,1)&&!memcmp(before,f->ram,sizeof before));f->cheats.invincibility=0;
  assert(bzt_frontend_grant(f,3));putw(f->ram+0x107e,0x101);assert(!bzt_frontend_player_damage(f,768,768,0,1)&&w(f->ram+0x107e)==1&&w(f->ram+0xdf2)==old);vest++;assert(!bzt_frontend_player_damage(f,768,768,0,1)&&w(f->ram+0x107e)==0&&w(f->ram+0x107c)==0&&w(f->ram+0x109a)==0xffff&&w(f->ram+0xdf2)==old);vest++;
  printf("PASS char %u injected original damage callback: health digits, threshold message, flash expiration, cheat policy, two vest debits\n",ch);close_f(f);
 }
 printf("PASS %u health HUD writes, %u vest debits, %u resumed gameplay ticks after injected damage\n",health,vest,ticks);return 0;}
