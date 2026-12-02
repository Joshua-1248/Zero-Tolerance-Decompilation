#define _POSIX_C_SOURCE 200809L
#include "../new/multiplayer/zt_mp_mode.c"
#include <assert.h>
int main(int argc,char **argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=0;setup.level=16;setup.character[0]=0;setup.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[16].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
 assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheats(m,0)==ZT_MP_CHEAT_INVINCIBLE&&!zt_mp_mode_cheats(m,1));assert(!zt_mp_mode_cheat_toggle(m,2,ZT_MP_CHEAT_INVINCIBLE));
 uint8_t *r=malloc(RAM);ZTNativeMenuVDP*v=malloc(sizeof *v);assert(r&&v);unsigned expected[]={1371750,1371430,1371590,1371910,1372070};
 for(unsigned i=0;i<16;i++){memcpy(r,w->ram,RAM);*v=m->world.source->vdp;put(r,0x105e,65535);put(r,0x1060,65535);unsigned e=r[0x7cc6+i];if(e>4)e=0;assert(zt_mp_view_environment(r,rom,2097152,v,i,0));unsigned ptr=word(r,0xeae)*65536u+word(r,0xeb0);printf("floor=%u env=%u bg=%x range=%u\n",i,e,ptr,word(r,0xeb4));assert(ptr==expected[e]);}
 free(r);free(v);
 /* Position participants close to a real active enemy. Inspect actual
  * committed world positions, not render-only peer actors. */
 assert(w->life.snapshot.count);unsigned slot=w->life.snapshot.order[0];const uint8_t*n=w->life.snapshot.record[slot];unsigned x=word(n,32),y=word(n,34),floor=n[50];assert(x>=256&&y>=256&&x<7936&&y<7936);
 for(unsigned i=0;i<2;i++){ZtMpCombatMember*p=i?b:a;put(p->ram,0xdec,x);put(p->ram,0xdee,y);put(p->ram,0x1028,floor);lng(p->ram,0x1024,0xff0000+GRID+floor*1024);lng(p->ram,0xe12,0xff0000+GRID+floor*1024+(y>>8)*32+(x>>8));lng(p->ram,0xe16,0xff0000+GRID+floor*1024+(y>>8)*32+(x>>8));put(p->ram,0xde4,100);
 /* Controlled unarmored fixture: remove the starting vest from its actual native inventory slot. */
 unsigned vest=word(p->ram,0x1064);if(vest<5){assert(word(p->ram,0x1036+4*vest)==3);put(p->ram,0x1036+4*vest,0);put(p->ram,0x1038+4*vest,0);p->ram[0x104f]--;p->ram[0x1052+vest]=0;put(p->ram,0x1064,65535);}ZtMpInventoryActor inventory;assert(zt_mp_inventory_capture(p->ram,&inventory));}
 ZtMpCommand cmd[36]={0};unsigned attacks=0,hits=0,move=0,hp=word(a->ram,0xde4);for(unsigned i=0;i<60;i++){assert(zt_mp_mode_tick(m,cmd)==1);attacks+=w->result.behavior.attack_count;for(unsigned j=0;j<w->result.behavior.attack_count;j++)hits+=w->result.behavior.attack[j].hit;if(w->life.snapshot.occupied&(UINT64_C(1)<<slot)){n=w->life.snapshot.record[slot];move|=word(n,32)!=x||word(n,34)!=y;}}
 printf("enemy move=%u events=%u hits=%u protected hp=%u->%u other hp=%u\n",move,attacks,hits,hp,word(a->ram,0xde4),word(b->ram,0xde4));assert(move&&attacks&&hits&&word(a->ram,0xde4)==hp);
 assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));
 unsigned injured=0;for(unsigned i=0;i<180&&word(a->ram,0xde4)==hp;i++){
   assert(zt_mp_mode_tick(m,cmd)==1);injured|=!!(w->result.injured&1);
   for(unsigned j=0;j<w->result.behavior.attack_count;j++){const ZtMpActorAttackEvent*e=&w->result.behavior.attack[j];if(e->hit)printf("hit tick=%u peer=%u mag=%u phase=%u vest=%x health=%u\n",i,e->peer,e->magnitude,word(a->ram,0xde2),word(a->ram,0x1064),word(a->ram,0xde4));}
 }
 printf("unprotected health %u -> %u, injury event=%u\n",hp,word(a->ram,0xde4),injured);assert(injured&&word(a->ram,0xde4)<hp);
 zt_mp_mode_stop(m);free(rom);return 0;
}
