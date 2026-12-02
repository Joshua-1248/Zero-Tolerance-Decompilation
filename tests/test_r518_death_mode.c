#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
int main(int argc,char**argv){
 assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=1;setup.deathmatch_character_select=0;setup.level=16;setup.score_limit=0;setup.time_limit=0;setup.character[0]=0;setup.character[1]=4;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);ZTR160Enhancements e={0};e.quick_kick=1;zt_mp_mode_options(m,&e,100,1);
 ZtMpCombatWorld*w=m->session.worlds[16].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned grid=GRID+1024*a->ram[0x1029],cell=0;
 for(unsigned j=33;j<991;j++){if(j%32>0&&j%32<31&&!w->ram[0x7bc6+w->ram[grid+j]]&&!w->ram[0x7bc6+w->ram[grid+j-32]]){cell=j;break;}}assert(cell);
 put(a->ram,0xdec,cell%32*256+128);put(a->ram,0xdee,cell/32*256+128);put(b->ram,0xdec,word(a->ram,0xdec));put(b->ram,0xdee,word(a->ram,0xdee)-64);put(a->ram,0xe04,0);put(a->ram,0xe00,word(rom,0x8124));put(a->ram,0xe02,word(rom,0x8126));put(a->ram,0xe7e,0);put(a->ram,0xe1a,0);put(a->ram,0xdf0,0);put(a->ram,0xdf2,0);put(b->ram,0xdf0,0);put(b->ram,0xdf2,0);put(b->ram,0xde4,1);
 for(unsigned i=0;i<w->life.snapshot.count;i++){unsigned s=w->life.snapshot.order[i];w->ram[0x11e8+s*76+31]=100;}assert(zt_mp_pool_refresh(w->ram,&w->life));
 ZtMpCommand cmd[36]={0};cmd[0].flags=ZT_MP_CMD_KICK;assert(zt_mp_mode_tick(m,cmd)==1);cmd[0].flags=0;assert(zt_mp_mode_tick(m,cmd)==1);
 assert(!b->alive&&word(b->ram,0xde2)==1);assert(w->result.kicks[0].hit&&w->result.kicks[0].peer==1);unsigned x=word(b->ram,0xdec),y=word(b->ram,0xdee);m->session.spy[1]=1;
 const uint32_t*px;unsigned width,height;uint8_t initial[10240];
 m->world.alpha=1.0;assert(zt_mp_mode_frame(m,&px,&width,&height));const ZtMpRenderView*v=zt_mp_mode_view(m,1);assert(v&&v->subject==1&&v->pose.vertical==0);memcpy(initial,v->raster,sizeof v->raster);
 for(unsigned i=1;i<=8;i++){assert(zt_mp_mode_tick(m,cmd)==1);m->world.alpha=1.0;assert(zt_mp_mode_frame(m,&px,&width,&height));v=zt_mp_mode_view(m,1);assert(v->pose.vertical==-(int)(4*(i>7?7:i)));assert(word(b->ram,0xdec)==x&&word(b->ram,0xdee)==y);}
 assert(memcmp(initial,v->raster,sizeof v->raster));
 unsigned elapsed=8;while(!b->alive&&elapsed++<50)assert(zt_mp_mode_tick(m,cmd)==1);assert(b->alive&&word(b->ram,0xde2)==0&&word(b->ram,0xe1a)==0);m->world.alpha=1.0;assert(zt_mp_mode_frame(m,&px,&width,&height));assert(zt_mp_mode_view(m,1)->pose.vertical==0);
 puts("PASS live native PvP lethal kick, self-view lowering, ground-level raster, 45-tick respawn and standing camera restoration");zt_mp_mode_stop(m);free(rom);return 0;
}
