#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include <unistd.h>
static unsigned slot_of(BZTFrontend*f,unsigned kind){for(unsigned i=0;i<5;i++)if(w(f->ram+0x1060+4*i)==kind)return i;return 5;}
static void digits(BZTFrontend*f,unsigned slot){unsigned a=0x164148+24*(9/2)+2*(9&1);for(unsigned i=0;i<6;i++){assert(w(f->vdp.vram+0x9448+512*slot+4*i)==w(f->rom+a+4*i));assert(w(f->vdp.vram+0x944a+512*slot+4*i)==w(f->rom+a+4*i));}}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);char path[128];snprintf(path,sizeof path,"/tmp/bzt-r559-%ld.dat",(long)getpid());
 for(unsigned ch=0;ch<5;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
  uint8_t map[0x4000];memcpy(map,f->ram+0xb9fc,sizeof map);unsigned stat=w(f->ram+0xe34),select=f->ram[0x1080];
  unsigned kinds[]={2,8,12};for(unsigned i=0;i<3;i++){
   unsigned old=f->ram[0x1085],existing=slot_of(f,kinds[i]);assert(bzt_frontend_grant(f,kinds[i]));unsigned slot=slot_of(f,kinds[i]);assert(slot<5&&w(f->ram+0x1062+4*slot)==0x6300);assert(f->ram[0x1085]==old+(existing==5));digits(f,slot);assert(bzt_frontend_grant(f,kinds[i]));assert(f->ram[0x1085]==old+(existing==5));
  }
  assert(bzt_frontend_grant(f,1)&&bzt_frontend_grant(f,3));assert(w(f->ram+0x1078)==1&&w(f->ram+0x107a)==0xa00&&w(f->ram+0x107c)==3&&w(f->ram+0x107e)==0xa00&&w(f->ram+0x109a)==7);
  assert(bzt_frontend_scanner_state(f)==2&&bzt_frontend_toggle_scanner(f)&&bzt_frontend_scanner_state(f)==1);
  for(unsigned i=0;i<128;i++)complete(f,0);
  assert(w(f->ram+0x107a)==0xa00&&bzt_frontend_toggle_scanner(f)&&bzt_frontend_scanner_state(f)==2);
  for(unsigned i=0;i<128;i++)complete(f,0);
  assert(w(f->ram+0x107a)==0x900);
  f->cheats.infinite_items=1;for(unsigned i=0;i<128;i++)complete(f,0);assert(w(f->ram+0x107a)==0x900);f->cheats.infinite_items=0;
  assert(!bzt_frontend_grant(f,99));assert(!memcmp(map,f->ram+0xb9fc,sizeof map)&&w(f->ram+0xe34)==stat&&f->ram[0x1080]==select);
  complete(f,0);printf("PASS char %u three weapon grants, two fixed-slot item grants, scanner toggle and charge, HUD, no map/stat mutation\n",ch);
  /* Save at genuine frame boundary and replay the same input sequence. */
  printf("save preflight: audio events=%zu floor=%u floors=%u packed=%u z80=%d\n",f->audio.ev_n,f->campaign_floor.floor,f->campaign_map.floor_count,f->campaign_map.packed_bytes,f->z80.program);
  assert(!bzt_frontend_quicksave(f,path));unsigned tick=f->gameplay_ticks;
  uint8_t ram[65536],zram[8192],vram[65536];memcpy(ram,f->ram,sizeof ram);memcpy(zram,f->zram,sizeof zram);memcpy(vram,f->vdp.vram,sizeof vram);
  unsigned buttons[]={4,4,1,1,0,8,0,0};for(unsigned i=0;i<8;i++)complete(f,buttons[i]);
  uint8_t future[65536],future_z[8192],future_v[65536];memcpy(future,f->ram,sizeof future);memcpy(future_z,f->zram,sizeof future_z);memcpy(future_v,f->vdp.vram,sizeof future_v);
  f->audio.volume=37;assert(!bzt_frontend_quickload(f,path));assert(f->gameplay_ticks==tick&&f->audio.volume==37);assert(!memcmp(ram,f->ram,sizeof ram)&&!memcmp(zram,f->zram,sizeof zram)&&!memcmp(vram,f->vdp.vram,sizeof vram));
  for(unsigned i=0;i<8;i++)complete(f,buttons[i]);
  assert(!memcmp(future,f->ram,sizeof future)&&!memcmp(future_z,f->zram,sizeof future_z)&&!memcmp(future_v,f->vdp.vram,sizeof future_v));
  /* A fresh frontend can restore the same persistent file. */
  BZTFrontend*g=calloc(1,sizeof *g);assert(g&&!bzt_frontend_open(g,argv[1],0));wait(g,BZT_MENU_READY);assert(!bzt_frontend_quickload(g,path));assert(bzt_frontend_can_resume(g)&&g->gameplay_ticks==tick&&!memcmp(ram,g->ram,sizeof ram));complete(g,0);close_f(g);
  /* R562: cheat settings are host preferences and no longer gate restores. */
  f->cheats.infinite_ammo=1;assert(!bzt_frontend_quickload(f,path)&&f->cheats.infinite_ammo&&!memcmp(ram,f->ram,sizeof ram));f->cheats.infinite_ammo=0;
  for(unsigned i=0;i<8;i++){complete(f,buttons[i]);}assert(!memcmp(future,f->ram,sizeof future));
  FILE*file=fopen(path,"r+b");assert(file);int x=fgetc(file);rewind(file);fputc(x^1,file);fclose(file);assert(bzt_frontend_quickload(f,path)<0);assert(!memcmp(future,f->ram,sizeof future));
  printf("PASS char %u disk restore/replay: RAM, Z80 RAM, VRAM exact; changed cheat setting accepted; corrupt file refused\n",ch);if(ch==4){
   unsigned kinds[5]={4,5,7,10,11};for(unsigned i=0;i<5;i++){putw(f->ram+0x1060+4*i,kinds[i]);putw(f->ram+0x1062+4*i,0x100);}f->ram[0x1085]=5;
   uint8_t before[65536];memcpy(before,f->ram,sizeof before);assert(!bzt_frontend_grant(f,8));assert(!memcmp(before,f->ram,sizeof before));puts("PASS full inventory refuses grant without mutation");
  }
  close_f(f);unlink(path);
 }return 0;}
