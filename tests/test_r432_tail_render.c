#define main r420_main_unused
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char**argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=16;s.character[0]=s.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[16].context;
 uint8_t *saved=malloc(3*65536);assert(saved);ZtMpCommand cmd[36]={0};unsigned views=0,records=0;
 for(unsigned i=0;i<2;i++){ZtMpCombatMember*p=m->session.actors[i];assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));unsigned yaw=128+16*i;put(p->ram,0xe04,yaw);put(p->ram,0xe00,word(rom,0x8124+4*yaw));put(p->ram,0xe02,word(rom,0x8126+4*yaw));}
 assert(zt_mp_mode_tick(m,cmd)==1);
 for(unsigned i=0;i<2;i++){ZtMpCombatMember*p=m->session.actors[i];memcpy(saved+i*65536,p->ram,65536);assert(w->result.weapons[i].tail_count);}
 memcpy(saved+2*65536,w->ram,65536);
 for(unsigned swap=0;swap<2;swap++){
  if(swap){assert(zt_mp_spy(&m->session,0,1)&&zt_mp_spy(&m->session,1,0));}
  for(unsigned repeat=0;repeat<2;repeat++){
   const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));
   for(unsigned i=0;i<2;i++){unsigned subject=i^swap;const ZtMpRenderView*v=&m->world.view[i];const ZtMpWeaponEvent*e=&w->result.weapons[subject];assert(v->valid&&v->subject==subject);unsigned base=(v->vdp.reg[5]&0x7e)*512;unsigned n=((word(w->ram,0xeb6)&1)?4:1)+e->inventory_count+4+e->sprite_count;
    assert(!memcmp(v->vdp.vram+0xa2a0,rom+0x16da58,1536));for(unsigned j=0;j<e->tail_count;j++){const uint8_t*q=v->vdp.vram+base+8*(n+j);assert(!memcmp(q,e->tail_sat[j],3)&&!memcmp(q+4,e->tail_sat[j]+4,4));records++;}views++;}
   for(unsigned i=0;i<2;i++){ZtMpCombatMember*p=m->session.actors[i];assert(!memcmp(saved+i*65536,p->ram,65536));}assert(!memcmp(saved+2*65536,w->ram,65536));
  }
 }
 printf("PASS %u actual split-screen/Spycam view presentations, %u tail SAT records and original art; no state changes during render\n",views,records);free(saved);zt_mp_mode_stop(m);free(rom);return 0;
}
