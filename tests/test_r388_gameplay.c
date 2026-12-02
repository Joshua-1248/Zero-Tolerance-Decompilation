/* R388: input-driven shared simulation, native movement+tile reference and
 * actual coordinator ticks. Native CPU exports are test-only. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../src/multiplayer/zt_mp_gameplay.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00DAB8(ZTCpu *);
static uint8_t rom[2097152],world_ram[65536],private_ram[65536],ref[65536],old_world[65536],old_member[65536];
static unsigned w(const uint8_t *r,unsigned a){return r[a]*256u+r[a+1];}
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void lng(uint8_t *r,unsigned a,uint32_t v){put(r,a,v>>16);put(r,a+2,v);}
static void init_world(uint8_t *r,unsigned level){
    memset(r,0,65536);r[0x28fc]=level;lng(r,0xec2,0xff0ec6);lng(r,0x1024,0xff7cd6);r[0x62f3]=0x80;r[0x62f4]=0x81;put(r,0xeb6,1);lng(r,6,0x1234abcd);
    /* Border walls, open interior. Geometry belongs only to the level. */
    r[0x7bc6+1]=1;r[0x7bc6+6]=6;
    for(unsigned f=0;f<16;f++)for(unsigned j=0;j<1024;j++)if(j%32==0||j%32==31||j/32==0||j/32==31)r[0x7cd6+1024*f+j]=1;
}
static void init_member(uint8_t *r,unsigned level,unsigned floor,unsigned id,unsigned x,unsigned y){
    memset(r,0,65536);r[0x28fc]=level;r[0x1029]=floor;put(r,0xdec,x);put(r,0xdee,y);put(r,0xde4,100);put(r,0xde6,100);put(r,0x1030,id%5);put(r,0x1064,0xffff);put(r,0xe04,128);put(r,0xe00,w(rom,0x8124+512));put(r,0xe02,w(rom,0x8126+512));
    for(unsigned i=0;i<5;i++){r[0x104a+i]=i;put(r,0x105eu+2*i,0xffff);}
    /* Deliberately stale private map pointer; movement uses world-owned floor. */
    lng(r,0x1024,0xff7cd6);lng(r,0xec2,0xff0ec6);
}
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void native_motion(uint8_t *r,uint8_t pad){
    r[0x2e]=pad;ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;
    f_00DAB8(&c);if(c.fault)fprintf(stderr,"native move fault pc=%x info=%x\n",c.fault_pc,c.fault_info);assert(!c.fault&&c.a[7]==0xfff004);r[0x32]=pad;
}
static void reference(void){
    const uint8_t pads[]={0,1,2,4,8,5,9,6,10,64,65,66,68,72};
    unsigned count=0,moved=0;
    for(unsigned k=0;k<144;k++){
        unsigned level=k%48,floor=k%16,id=k%36,grid=0x7cd6+1024*floor;
        init_world(world_ram,level);init_member(private_ram,level,floor,id,12*256+128,12*256+128);
        memcpy(ref,private_ram,65536);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);lng(ref,0x1024,0xff0000+grid);
        for(unsigned t=0;t<16;t++){
            unsigned x=w(private_ram,0xdec),y=w(private_ram,0xdee);uint8_t pad=pads[(k+t)%sizeof pads];ZtMpTileResult tile;
            assert(zt_mp_gameplay_move(world_ram,private_ram,rom,sizeof rom,id,pad,&tile));native_motion(ref,pad);
            static const unsigned fields[]={0xdec,0xdee,0xdf0,0xdf2,0xe00,0xe02,0xe04,0xe1a,0xe1c,0xe20,0xe24,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e};
            for(unsigned j=0;j<sizeof fields/sizeof *fields;j++)if(w(private_ram,fields[j])!=w(ref,fields[j])){fprintf(stderr,"case=%u tick=%u field=%04x got=%04x expected=%04x\n",k,t,fields[j],w(private_ram,fields[j]),w(ref,fields[j]));assert(0);}
            assert(!memcmp(world_ram+grid,ref+grid,1024));assert(private_ram[0x32]==pad&&private_ram[0x1029]==floor&&!tile.changed);
            moved+=x!=w(private_ram,0xdec)||y!=w(private_ram,0xdee);count++;
        }
    }
    printf("PASS %u movement+tile-dispatch comparisons to DAB8, %u changed poses, 48 maps / 16 floors / 36 IDs\n",count,moved);
}
static int new_level(void *u,unsigned level,void **out){(void)u;ZtMpCombatWorld *v=calloc(1,sizeof *v);assert(v);v->ram=malloc(65536);assert(v->ram);init_world(v->ram,level);assert(zt_mp_pool_refresh(v->ram,&v->life));*out=v;return 1;}
static void free_level(void *u,void *p){(void)u;ZtMpCombatWorld *v=p;free(v->ram);free(v);}
static int new_member(void *u,unsigned i,unsigned character,void **out){(void)u;ZtMpCombatMember *m=calloc(1,sizeof *m);assert(m);m->ram=malloc(65536);assert(m->ram);init_member(m->ram,16,i%2,character,3200,3200);m->alive=1;*out=m;return 1;}
static void free_member(void *u,void *p){(void)u;ZtMpCombatMember *m=p;free(m->ram);free(m);}
static int attach(void *u,void *wld,unsigned i,void *p){(void)u;(void)i;ZtMpCombatMember *m=p;ZtMpCombatWorld *v=wld;m->ram[0x28fc]=v->ram[0x28fc];return 1;}
static void detach(void *u,void *wld,unsigned i,void *p){(void)u;(void)wld;(void)i;(void)p;}
static int no_render(void *u,void *wld,unsigned i,void *p,unsigned viewer,ZtMpFrame *f){(void)u;(void)wld;(void)i;(void)p;(void)viewer;(void)f;return 0;}
static int sound_sink(void *u,const ZtMpCombatSound *sounds,size_t count){
    unsigned *n=u;assert(count==1&&sounds[0].sound==0x67&&sounds[0].slot==ZT_MP_NATIVE_SLOTS&&sounds[0].x==3200&&sounds[0].y==3200);++*n;return 1;
}
static void coordinator(void){
    ZtMpCombatDriver d={rom,sizeof rom,zt_mp_combat_native_hit,NULL};ZtMpBackend ops={new_level,free_level,new_member,free_member,attach,detach,zt_mp_gameplay_coordinator_tick,no_render};
    for(unsigned mode=0;mode<2;mode++){
        ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.level=16;setup.humans=4;setup.bots=32;setup.deathmatch=mode;ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,&d));ZtMpCommand cmds[36]={0};ZtMpCombatWorld *v=s.worlds[16].context;
        /* Two participants on the same floor see one original tile mutation;
         * other floors retain independent geometry. */
        unsigned cell=12*32+12;v->ram[0x7cd6+cell]=6;v->ram[0x7cd6+1024+cell]=6;
        assert(zt_mp_tick(&s,cmds)&&v->clock.last_tick==1);
        assert(v->result.tile_changed==3&&v->result.tile_sound[0]==0x67&&v->result.tile_sound[1]==0x67&&v->ram[0x7cd6+cell]==0x80&&v->ram[0x7cd6+1024+cell]==0x80&&w(v->ram,0xec4)==0xee2);
        unsigned heard=0;ZtMpCombatAudioCursor c0={0},c1={0};assert(zt_mp_combat_audio(v,0,&c0,sound_sink,&heard)==1&&heard==1);assert(zt_mp_combat_audio(v,1,&c1,sound_sink,&heard)==1&&heard==2);assert(zt_mp_combat_audio(v,0,&c0,sound_sink,&heard)==0&&heard==2);
        for(unsigned i=0;i<36;i++)cmds[i].pad=(i%2)?1:2;
        for(unsigned t=0;t<12;t++)assert(zt_mp_tick(&s,cmds));
        assert(v->result.moved&&v->clock.last_tick==13);
        ZtMpCombatMember *a=s.actors[0],*b=s.actors[1];assert(w(a->ram,0xdec)!=w(b->ram,0xdec));
        assert(zt_mp_move(&s,1,17));assert(zt_mp_tick(&s,cmds));assert(((ZtMpCombatWorld*)s.worlds[17].context)->clock.last_tick==14);
        /* A late unsupported actor callback must undo already simulated motion. */
        unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(v->ram,&v->life,&slot,&gen)==1);unsigned p=0x11e8+76*slot;put(v->ram,p+32,3200);put(v->ram,p+34,3200);lng(v->ram,p+18,0xdead);assert(zt_mp_pool_refresh(v->ram,&v->life));
        memcpy(old_world,v->ram,65536);memcpy(old_member,a->ram,65536);ZtMpActorLife life=v->life;ZtMpActorClock clock=v->clock;ZtMpCombatResult result=v->result;
        assert(!zt_mp_tick(&s,cmds)&&s.faulted);assert(!memcmp(old_world,v->ram,65536)&&!memcmp(old_member,a->ram,65536)&&!memcmp(&life,&v->life,sizeof life)&&!memcmp(&clock,&v->clock,sizeof clock)&&!memcmp(&result,&v->result,sizeof result));zt_mp_stop(&s);
    }
    puts("PASS actual coordinator input ticks, 36 participants, two modes, two floors, shared tile ownership, cross-level movement and rollback");
}
static void movement_and_injury(void){
    ZtMpCombatDriver d={rom,sizeof rom,zt_mp_combat_native_hit,NULL};ZtMpBackend ops={new_level,free_level,new_member,free_member,attach,detach,zt_mp_gameplay_coordinator_tick,no_render};
    ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.level=16;setup.humans=2;setup.bots=0;ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,&d));
    ZtMpCombatWorld *v=s.worlds[16].context;ZtMpCombatMember *a=s.actors[0],*b=s.actors[1];unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(v->ram,&v->life,&slot,&gen)==1);
    unsigned p=0x11e8+76*slot;put(v->ram,p+32,3400);put(v->ram,p+34,3200);put(v->ram,p+56,3424);put(v->ram,p+58,3200);v->ram[p+52]=9;v->ram[p+53]=7;put(v->ram,p+54,200);lng(v->ram,p+18,0x1a92a);lng(v->ram,p+6,0xff119c);lng(v->ram,p+22,0x13298);assert(zt_mp_pool_refresh(v->ram,&v->life));
    ZtMpCommand cmds[36]={0};cmds[0].pad=1;unsigned x=w(a->ram,0xdec);assert(zt_mp_tick(&s,cmds));assert(w(a->ram,0xdec)!=x&&v->result.moved==1&&v->result.behavior.attack_count==1&&v->result.behavior.attack[0].peer==0&&v->result.behavior.attack[0].hit&&v->result.injured==1&&w(a->ram,0xde4)<100&&w(b->ram,0xde4)==100);zt_mp_stop(&s);
    puts("PASS movement and native enemy injury committed in same coordinator tick; different-floor participant unharmed");
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));reference();coordinator();movement_and_injury();return 0;}
