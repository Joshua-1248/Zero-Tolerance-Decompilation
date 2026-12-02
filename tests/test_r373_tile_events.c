/* Scoped reference tests, generated original handler bodies, private retail ROM.
 * Synthetic interior tiles select all 12 handlers; no claim of live gameplay. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../new/multiplayer/zt_mp_tile_events.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],ram[65536];
static void w(unsigned a,unsigned v){ram[a]=v>>8;ram[a+1]=v;}
static void l(unsigned a,uint32_t v){w(a,v>>16);w(a+2,v);}
static unsigned r(unsigned a){return (unsigned)ram[a]*256u+ram[a+1];}
static uint32_t rl(unsigned a){return (uint32_t)r(a)*65536u+r(a+2);}
#define F(x) extern void f_##x(ZTCpu *);
F(00A3DE) F(00A33A) F(00A3EC) F(00A38C) F(00A456) F(00A472) F(00A48E) F(00A4AA) F(00A4C6) F(00A4EC) F(00B25E) F(00B29A)
static void (*const fn[12])(ZTCpu*)={f_00A3DE,f_00A33A,f_00A3EC,f_00A38C,f_00A456,f_00A472,f_00A48E,f_00A4AA,f_00A4C6,f_00A4EC,f_00B25E,f_00B29A};
static unsigned sound_count,sound_id;
static void trace(ZTCpu*c){if(c->last_pc==0xd760){sound_count++;sound_id=c->d[0]&65535u;}}
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void init(unsigned event,unsigned j,unsigned full,unsigned fallback){
    memset(ram,0,sizeof ram);unsigned grid=fallback?0xd000u:0x7cd6u;
    l(0x1024,0xff0000u+grid);l(0xec2,0xff0ec6u+14u*full);ram[0x28fc]=0x10;ram[0x1029]=j%36u;ram[0x62f3]=0x80;ram[0x62f4]=0x81;ram[0xccd6]=0x92;
    for(unsigned i=0;i<256;i++)ram[0x7bc6+i]=(uint8_t)i;
    unsigned prop=0;for(unsigned i=0;i<256;i++)if(zt_tile_event_codes_r13[i]==event){prop=i;break;}
    const unsigned cell=16*32+16;ram[grid+cell]=(uint8_t)prop;
    if(event==9||event==10){int sign=event==9?1:-1;switch(j%4){case 0:ram[grid+cell+sign]=0x17;break;case 1:ram[grid+cell-sign]=0x3f;break;case 2:ram[grid+cell+32*sign]=0x47;break;default:break;}}
    w(0xdec,0x1000u+((j*17u)&255u));w(0xdee,0x1000u+((j*29u)&255u));w(0xe1a,j*23u-2200u);w(0xe1c,3);w(0xe20,4);w(0xe82,17);w(0xe86,-19);w(0xdf0,33);w(0xdf2,-55);w(0x116e,j*7u-200u);
}
static void compare_current(unsigned event,unsigned j){
    ZtMpTileWorld world;ZtMpTileActor actor,expected;ZtMpTileResult res;
    assert(zt_mp_tile_world(ram,rom,sizeof rom,&world));assert(zt_mp_tile_actor(ram,&actor));
    unsigned cell=(r(0xdee)>>8)*32+(r(0xdec)>>8),grid=rl(0x1024)&65535u;
    ram[0x1029]=(uint8_t)(j%36);
    int ret=zt_mp_tile_event(&world,&actor,j%36,&res);assert(ret>=0&&res.selection.event_id==event);
    if(event){ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000u+grid+cell;c.a[5]=0xff7bc6;c.irq_at=INT64_MAX;c.raster_hook=trace;c.raster_at=0;c.step_limit=20000;c.io_read=io_read;c.io_write=io_write;sound_count=sound_id=0;fn[event-1](&c);
       if(c.fault)fprintf(stderr,"event=%u case=%u fault=%x pc=%x sp=%x\n",event,j,c.fault_info,c.fault_pc,c.a[7]);
       assert(!c.fault&&c.a[7]==0xfff004);
       assert(sound_count==res.changed&&sound_id==res.sound);
    }
    assert(zt_mp_tile_actor(ram,&expected));const ZTPlayerMotionR10*m=&actor.actor.motion.input_and_smoothing,*n=&expected.actor.motion.input_and_smoothing;const ZTPlayerDisplacementR11*d=&actor.actor.motion.displacement,*e=&expected.actor.motion.displacement;
    if(d->x!=e->x||d->y!=e->y)fprintf(stderr,"event=%u j=%u position %d,%d vs %d,%d\n",event,j,d->x,d->y,e->x,e->y);
    assert(d->x==e->x&&d->y==e->y&&d->residual_x==e->residual_x&&d->residual_y==e->residual_y&&m->vertical_motion==n->vertical_motion&&m->scripted_motion==n->scripted_motion&&m->motion_acceleration==n->motion_acceleration&&m->forward_current==n->forward_current&&m->lateral_current==n->lateral_current&&actor.boundary_gate==expected.boundary_gate);
    assert(!memcmp(world.geometry.grid,ram+grid,1024)&&world.fallback==ram[0xccd6]&&world.map_changed==r(0xeb8));
    assert(rl(0xec2)==0xff0ec6u+14u*world.record_count);
    for(unsigned i=0;i<world.record_count;i++){unsigned a=0xec6+14*i;ZTMapMutationRecordR14 *rec=&world.records[i];assert(rec->cell_bus_address==rl(a)&&rec->event_type==r(a+4)&&rec->previous_tile==r(a+6)&&rec->x_tile_origin==r(a+8)&&rec->y_tile_origin==r(a+10)&&rec->zero==ram[a+12]&&rec->player_slot==ram[a+13]);}
}
static void run(unsigned event,unsigned j,unsigned full,unsigned fallback){init(event,j,full,fallback);compare_current(event,j);}
static void shared(void){
    init(11,0,0,0);ZtMpTileWorld wld;ZtMpTileActor a[36],before[36];ZtMpTileResult res;assert(zt_mp_tile_world(ram,rom,sizeof rom,&wld));for(unsigned i=0;i<36;i++)assert(zt_mp_tile_actor(ram,&a[i]));memcpy(before,a,sizeof a);
    unsigned changes=0;for(unsigned i=0;i<36;i++){int rc=zt_mp_tile_event(&wld,&a[i],i,&res);assert(rc==(i==0?ZT_TILE_APPLIED:ZT_TILE_NONE));changes+=res.changed;}
    assert(changes==1&&wld.record_count==1&&wld.records[0].player_slot==0&&!memcmp(a,before,sizeof a));
    ZtMpTileWorld snapshot=wld;ZtMpTileActor other=a[0];other.actor.level=0;assert(zt_mp_tile_event(&wld,&other,0,&res)==ZT_TILE_INVALID&&!memcmp(&wld,&snapshot,sizeof wld));ZTMapMutationRecordR14 record;assert(!zt_mp_tile_take(&wld,&record,2));assert(zt_mp_tile_take(&wld,&record,1)&&wld.record_count==0&&wld.geometry.grid[528]==0x80&&wld.map_changed==1);
    puts("PASS 36 participants contend for one mutation; one record, later actors observe replacement; queue drain and cross-level rejection");
}
static void step(ZTR158Game*g,unsigned pad){assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);}
static ZTR158Game*boot(unsigned slot){ZTR158Game*g=calloc(1,sizeof *g);assert(g);assert(!zt_r164_game_init_boot(g,rom,sizeof rom));g->skip_intro_parts=1;assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)step(g,0);assert(zt_r165_game_intro_stage(g)==5);unsigned selected=0;for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++){unsigned sp=g->cpu.a[7]&65535u;for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g->cpu,0xff0000u+j)==0xe10){g->ram[0x28fc]=(uint8_t)slot;selected=1;break;}step(g,i%68<8?128:0);}assert(selected&&zt_r164_in_gameplay(g)&&g->ram[0x28fc]==slot&&!g->cheats.no_clip);return g;}
static void native_maps(void){
    unsigned slots[]={0,1,2,3,0x10,0x11,0x15,0x16,0x20,0x21,0x22,0x23};unsigned counts[13]={0},total=0;
    for(unsigned i=0;i<sizeof slots/sizeof slots[0];i++){
        ZTR158Game*g=boot(slots[i]);for(unsigned t=0;t<120;t++)step(g,0);
        ZtMpTileWorld world;ZtMpTileActor actor;assert(zt_mp_tile_world(g->head_ram,rom,sizeof rom,&world));assert(zt_mp_tile_actor(g->head_ram,&actor));assert(world.geometry.level==slots[i]);
        unsigned seen=0,found=0,grid=world.grid_bus_address&65535u;
        for(unsigned cell=33;cell<991;cell++){
            if(cell%32==0||cell%32==31)continue;
            unsigned id=zt_tile_event_codes_r13[world.geometry.property[world.geometry.grid[cell]]];
            if(seen&(1u<<id))continue;
            seen|=1u<<id;
            /* The original handler is run only on a scratch copy. The parked
             * live game is never repositioned or mutated by the fixture. */
            memcpy(ram,g->head_ram,sizeof ram);w(0xdec,(cell%32)*256+128);w(0xdee,(cell/32)*256+128);w(0x2912,0);
            compare_current(id,i);counts[id]++;total++;found++;
        }
        assert(!memcmp(world.geometry.grid,g->head_ram+grid,1024));printf("native slot=%02x event mask=%04x comparisons=%u queue=%zu\n",slots[i],seen,found,world.record_count);fflush(stdout);
        zt_r158_game_stop(g);free(g);
    }
    printf("PASS native map snapshots=12 scoped cases=%u event counts",total);for(unsigned i=0;i<13;i++)printf(" %u:%u",i,counts[i]);puts("");
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned count=0;for(unsigned event=0;event<=12;event++){for(unsigned j=0;j<128;j++){run(event,j,event>=11&&j%4==0?16:0,event>=11&&j%4==1);count++;}printf("event=%u cases=128\n",event);}shared();printf("PASS %u scoped synthetic cases, including %u generated original handler executions\n",count,count-128);native_maps();return 0;}
