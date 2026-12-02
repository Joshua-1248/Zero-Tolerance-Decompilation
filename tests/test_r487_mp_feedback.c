#include "../new/multiplayer/zt_mp_mode.c"
#include <assert.h>
static void frame(ZtMpMode*m){const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h)&&p&&w==640&&h==224);}
static void vb(ZtMpMode*m,unsigned flags){ZtMpCommand c[36]={0};c[0].flags=flags;assert(zt_mp_mode_vblank(m,c)==1);}
static void check_palette(ZtMpMode*m,unsigned flash){
 frame(m);const ZtMpRenderView*a=zt_mp_mode_view(m,0),*b=zt_mp_mode_view(m,1);assert(a&&b&&word(a->vdp.cram,0x7e)==0&&word(b->vdp.cram,0x7e)==flash);
 uint32_t *copy=malloc(sizeof b->raw),*other=malloc(sizeof a->raw);assert(copy&&other);memcpy(copy,b->raw,sizeof b->raw);memcpy(other,a->raw,sizeof a->raw);
 ZtMpCombatMember*t=m->session.actors[1];put(t->ram,0x1072,0);frame(m);assert(!memcmp(other,a->raw,sizeof a->raw));unsigned changed=0;for(unsigned i=0;i<320*224;i++)changed+=copy[i]!=b->raw[i];assert(changed);put(t->ram,0x1072,flash);frame(m);assert(!memcmp(copy,b->raw,sizeof b->raw));free(copy);free(other);printf("palette %03x changed %u pixels, other viewport identical\n",flash,changed);
}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned dm=0;dm<2;dm++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=dm;s.level=16;s.score_limit=s.time_limit=0;s.character[0]=0;s.character[1]=4;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];ZtMpCombatWorld*w=m->session.worlds[16].context;
 for(unsigned i=0;i<w->life.snapshot.count;i++){unsigned slot=w->life.snapshot.order[i];w->ram[0x11e8+slot*76+31]=100;}assert(zt_mp_pool_refresh(w->ram,&w->life));
 unsigned hp=word(b->ram,0xde4);assert(zt_mp_native_hit(b->ram,b->bank,16,0,512,0,0,rom,2097152,zt_mp_combat_native_hit,NULL)==1);unsigned flash=word(b->ram,0x1072);fprintf(stderr,"native hit hp %u -> %u flash %u mode %u\n",hp,word(b->ram,0xde4),flash,dm);assert(word(b->ram,0xde4)<hp&&flash>0&&flash<=15);check_palette(m,flash);
 for(unsigned j=0;j<5;j++){vb(m,0);flash=flash>=3?flash-3:0;assert(word(b->ram,0x1072)==flash);frame(m);assert(word(zt_mp_mode_view(m,1)->vdp.cram,0x7e)==flash);}assert(!flash);
 if(dm){
 ZTR160Enhancements e={0};e.quick_kick=1;zt_mp_mode_options(m,&e,100,1);
 while(m->subframe)vb(m,0);
 unsigned grid=GRID+1024*a->ram[0x1029],cell=0;for(unsigned j=33;j<991;j++)if(j%32>0&&j%32<31&&!w->ram[0x7bc6+w->ram[grid+j]]&&!w->ram[0x7bc6+w->ram[grid+j-32]]){cell=j;break;}assert(cell);
 put(a->ram,0xdec,cell%32*256+128);put(a->ram,0xdee,cell/32*256+128);put(b->ram,0xdec,word(a->ram,0xdec));put(b->ram,0xdee,word(a->ram,0xdee)-64);put(a->ram,0xe04,0);put(a->ram,0xe00,word(rom,0x8124));put(a->ram,0xe02,word(rom,0x8126));put(a->ram,0xe7e,0);put(a->ram,0xe1a,0);put(a->ram,0xdf0,0);put(a->ram,0xdf2,0);put(b->ram,0xdf0,0);put(b->ram,0xdf2,0);put(b->ram,0xe1a,0);put(b->ram,0xde4,1);
 vb(m,ZT_MP_CMD_KICK);for(unsigned j=0;j<7;j++)vb(m,0);fprintf(stderr,"kick lethal hit=%u peer=%u hp=%u alive=%u flash=%u\n",w->result.kicks[0].hit,w->result.kicks[0].peer,word(b->ram,0xde4),b->alive,word(b->ram,0x1072));assert(w->result.kicks[0].hit&&w->result.kicks[0].peer==1&&!b->alive&&word(b->ram,0x1072)==0xfff);check_palette(m,0xfff);
 flash=0xfff;for(unsigned j=0;j<30;j++){vb(m,0);flash=flash>15?flash-0x110:flash?flash-1:0;assert(word(b->ram,0x1072)==flash);frame(m);assert(word(zt_mp_mode_view(m,1)->vdp.cram,0x7e)==flash);}assert(!flash);for(unsigned j=0;j<180;j++)vb(m,0);assert(b->alive&&!word(b->ram,0x1072));frame(m);
 }
 zt_mp_mode_stop(m);
 }free(rom);puts("PASS native injury, per-view visible flash, VBlank decay, lethal PvP hit and respawn");return 0;}
