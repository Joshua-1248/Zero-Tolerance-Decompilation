#define main r420_main_unused
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char**argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=16;s.character[0]=s.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[16].context;
 unsigned cell=1024,floor=0;
 for(unsigned i=0;i<16&&cell==1024;i++)for(unsigned c=33;c<991;c++)if(w->ram[0x7bc6+w->ram[GRID+1024*i+c]]==40){cell=c;floor=i;break;}
 assert(cell<1024);ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];position(a,rom,floor,cell);lng(a->ram,0xe16,0xff0000+GRID+1024*floor+cell-1);
 for(unsigned i=0;i<2;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
 ZtMpCommand cmd[36]={0};unsigned views=0,records=0,active_frames=0;uint8_t *saved=malloc(3*65536);assert(saved);
 for(unsigned tick=0;tick<15;tick++){
  assert(zt_mp_mode_tick(m,cmd)==1);if(tick==0){assert(a->ram[0x1074]&& !b->ram[0x1074]);printf("PASS retail High-Rise effect cell floor=%u x=%u y=%u\n",floor,cell%32,cell/32);fflush(stdout);}
  const ZtMpWeaponEvent*e=&w->result.weapons[0];unsigned active=0;for(unsigned j=0;j<e->tail_count;j++)if((word(e->tail_sat[j],4)&0x7ff)>=0x545)active++;
  if(!active)continue;
  active_frames++;
  memcpy(saved,a->ram,65536);memcpy(saved+65536,b->ram,65536);memcpy(saved+2*65536,w->ram,65536);
  for(unsigned swap=0;swap<2;swap++){
   assert(zt_mp_spy(&m->session,0,swap?1:0)&&zt_mp_spy(&m->session,1,swap?0:1));
   const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));
   const ZtMpRenderView*v=&m->world.view[swap];assert(v->valid&&v->subject==0);assert(!memcmp(v->vdp.vram+0xa8a0,rom+0x16e058,1472));
   unsigned base=(v->vdp.reg[5]&0x7e)*512,n=((word(w->ram,0xeb6)&1)?4:1)+e->inventory_count+4+e->sprite_count;
   for(unsigned j=0;j<e->tail_count;j++){const uint8_t*q=v->vdp.vram+base+8*(n+j);assert(!memcmp(q,e->tail_sat[j],3)&&!memcmp(q+4,e->tail_sat[j]+4,4));records++;}views++;
   assert(!memcmp(saved,a->ram,65536)&&!memcmp(saved+65536,b->ram,65536)&&!memcmp(saved+2*65536,w->ram,65536));
  }
 }
 assert(active_frames&&views&&records);printf("PASS %u active retail frames, %u split-screen/Spycam presentations, %u SAT records; render leaves state unchanged\n",active_frames,views,records);free(saved);zt_mp_mode_stop(m);free(rom);return 0;
}
