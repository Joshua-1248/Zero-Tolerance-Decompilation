#define main r420_main_unused
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char**argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.character[0]=s.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[0].context;
 ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
 assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE)&&zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
 memset(a->ram+0x1052,3,5);memset(b->ram+0x1052,6,5);
 uint8_t *saved=malloc(3*65536);assert(saved);ZtMpCommand cmd[36]={0};unsigned frames=0;
 for(unsigned tick=0;tick<7;tick++){
  assert(zt_mp_mode_tick(m,cmd)==1);
  for(unsigned j=0;j<5;j++){assert(a->ram[0x1052+j]==(tick<3?2-tick:0));assert(b->ram[0x1052+j]==(tick<6?5-tick:0));}
  assert(w->result.weapons[0].inventory_valid&&w->result.weapons[1].inventory_valid);
  if(tick==0)assert(w->result.weapons[0].inventory_count==0&&w->result.weapons[1].inventory_count==5);
  memcpy(saved,a->ram,65536);memcpy(saved+65536,b->ram,65536);memcpy(saved+2*65536,w->ram,65536);
  for(unsigned repeat=0;repeat<2;repeat++){
   const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));
   for(unsigned i=0;i<2;i++){
    const ZtMpRenderView*v=&m->world.view[i];const ZtMpWeaponEvent*e=&w->result.weapons[i];assert(v->valid&&v->subject==i);
    unsigned base=(v->vdp.reg[5]&0x7e)*512;unsigned count=0;
    unsigned markers=(word(w->ram,0xeb6)&1)?4:1; base+=markers*8;
    while(count<5&&(word(v->vdp.vram,base+count*8+4)&0xff00u)==0xe400u)count++;
    assert(count==e->inventory_count&&e->boundary_valid);
    for(unsigned j=0;j<count;j++){const uint8_t *q=v->vdp.vram+base+8*j;assert(!memcmp(q,e->inventory_sat[j],3)&&!memcmp(q+4,e->inventory_sat[j]+4,4));}
    for(unsigned j=0;j<4;j++){const uint8_t*q=v->vdp.vram+base+8*(count+j);assert(!memcmp(q,e->boundary_sat[j],3)&&!memcmp(q+4,e->boundary_sat[j]+4,4));}
   }
   assert(!memcmp(saved,a->ram,65536)&&!memcmp(saved+65536,b->ram,65536)&&!memcmp(saved+2*65536,w->ram,65536));frames++;
  }
 }
 printf("PASS 7 committed ticks, %u repeated split-screen presentations, independent native countdowns and captured SAT; no render writes to authoritative RAM\n",frames);
 free(saved);zt_mp_mode_stop(m);free(rom);return 0;
}
