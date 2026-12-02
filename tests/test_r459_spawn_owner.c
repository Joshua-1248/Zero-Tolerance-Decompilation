/* R458: drive the recovered tile dispatcher, then publish the same native
 * activation to a detached world with a stale draw-only gate. */
#include <assert.h>
#ifdef R457_BASELINE
#include "../src/multiplayer/zt_mp_spawn_r457_testonly.inc"
#else
#include "../src/multiplayer/zt_mp_spawn.c"
#endif
static uint8_t rom[2097152],world_ram[65536],scratch[65536],reference[65536];
static uint8_t poses[36][65536];
static ZTNativeMenuVDP vdp;
static ZTR352Markers markers;
static uint32_t map[256*256],screen[80*80];
static void row(void*u,unsigned y,const uint32_t*p,unsigned n){(void)u;assert(n==80);memcpy(screen+y*n,p,n*sizeof *p);}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;(void)e;return 1;}
static void activation(void){
    const unsigned classes[]={0x29,0x2a,0x2b,0x65,0x66,0x67,0x68,0x69,0x6a,0x6b};
    unsigned cases=0,activated=0;
    ZTR158Game *g=calloc(1,sizeof *g);Trace *t=calloc(1,sizeof *t);ZtMpCombatWorld *w=calloc(1,sizeof *w);assert(g&&t&&w);
    for(unsigned i=0;i<10;i++){
        unsigned cls=classes[i],a=template_address(cls);
        putl(rom,0x923a+4*cls,i<5?0x9a6a+20*i:0x9acc+18*(i-5));
        putl(rom,a,0x1a92a);putl(rom,a+4,0x13298);putl(rom,a+8,0x13298);putl(rom,a+12,0x13298);put(rom,a+16,0x14);put(rom,a+18,100);put(rom,a+36,38);
    }
    for(unsigned f=0;f<16;f++)for(unsigned i=0;i<10;i++){
        unsigned cls=classes[i],grid=GRID+1024*f,cell=12*32+13;memset(world_ram,0,sizeof world_ram);memset(w,0,sizeof *w);w->ram=world_ram;
        world_ram[0x28fc]=16;world_ram[grid+cell]=7;world_ram[0x7bc6+7]=cls;put(world_ram,0xe7c,0xff00);put(world_ram,0x1028,f);putl(world_ram,0x1024,BUS+grid);put(world_ram,0xdec,12*256+128);put(world_ram,0xdee,12*256+128);put(world_ram,0xe06,12);put(world_ram,0xe08,12);putl(world_ram,6,0x12345678);assert(zt_mp_pool_refresh(world_ram,&w->life));
        memcpy(reference,world_ram,sizeof reference);memset(t,0,sizeof *t);t->grid=grid;t->all=1;t->observer=35;
        /* Native draw-only visit must neither allocate nor consume the
         * candidate. A later native activation of the same tile must. */
        ZTCpu c=cpu(reference,rom,g);c.a[0]=BUS+grid+cell;c.d[0]=1;c.d[3]=cls;c.raster_hook=discover;trace=t;f_009226(&c);trace=NULL;
        #ifdef R457_BASELINE
        assert(!c.fault&&reference[grid+cell]==7&&t->count==1);
        /* R457 misidentifies the draw-only call as the activation, and
         * silently succeeds without allocating when the stale gate is replayed. */
        assert(replay(w,f,&t->list[0],rom,scratch,g)&&!w->life.snapshot.count&&!w->result.spawn_count&&world_ram[grid+cell]==7);
        puts("CONFIRMED R457 defect: draw-only visit captured; stale-gate replay returns success with no authoritative actor");
        free(w);free(t);free(g);return;
#endif
        assert(!c.fault&&c.a[7]==BUS+0xef04&&reference[grid+cell]==7&&!t->count);
        put(reference,0xe7c,0);c=cpu(reference,rom,g);c.a[0]=BUS+grid+cell;c.d[0]=1;c.d[3]=cls;c.raster_hook=discover;trace=t;f_009226(&c);trace=NULL;
        if(c.fault||t->count!=1||reference[grid+cell])fprintf(stderr,"native class=%x floor=%u fault=%x info=%x candidates=%u tile=%u\n",cls,f,c.fault_pc,c.fault_info,t->count,reference[grid+cell]);
        assert(!c.fault&&c.a[7]==BUS+0xef04&&t->count==1&&!reference[grid+cell]);
        assert(replay(w,f,&t->list[0],rom,scratch,g));
        assert(w->life.snapshot.count==1&&w->result.spawn_count==1&&!world_ram[grid+cell]&&word(world_ram,0xe7c)==0xff00);
        unsigned slot=w->result.spawn[0].slot,a=POOL+76*slot;assert(!memcmp(world_ram+a,reference+a,76));assert(w->life.owner_peer[slot]==36&&w->life.owner_generation[slot]==w->life.generation[slot]);
        assert(replay(w,f,&t->list[0],rom,scratch,g)&&w->result.spawn_count==1);
        /* Advance the freshly activated synthetic soldier, with two
         * participant positions and the nearer one on the current floor. */
        ZtMpActorPeer p[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};p[35]=(ZtMpActorPeer){1,1,16,f,12*256+128,12*256+128};p[0]=(ZtMpActorPeer){1,1,16,(f+1)%16,13*256+128,12*256+128};ZtMpActorBehaviorEffects e={0};
        assert(zt_mp_actor_behavior_pass_live(world_ram,&w->life,&w->clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e)==1);
        assert((e.alerted&bit(slot))&&world_ram[a+52]==8&&e.peer[slot]==35);
        unsigned ox=word(world_ram,a+32),oy=word(world_ram,a+34);
        assert(zt_mp_actor_behavior_pass_live(world_ram,&w->life,&w->clock,2,rom,sizeof rom,p,NULL,prof,accept,NULL,&e)==1);
        assert(word(world_ram,a+32)!=ox||word(world_ram,a+34)!=oy);
        activated++;cases++;
    }
    printf("PASS %u native activation/replay and observer-owner seed cases; %u newly spawned soldiers entered pursuit then moved over two shared ticks (synthetic template)\n",cases,activated);free(w);free(t);free(g);
}
static void automap(void){
    ZtMpCombatMember m[36];const ZtMpCombatMember *roster[36];uint64_t members=(UINT64_C(1)<<36)-1;
    for(unsigned i=0;i<36;i++){m[i]=(ZtMpCombatMember){poses[i],NULL,1};roster[i]=&m[i];poses[i][0x28fc]=16;poses[i][0x1029]=4;put(poses[i],0xdec,4096+i*32);put(poses[i],0xdee,4096);put(poses[i],0xe00,64);put(poses[i],0xe02,(uint16_t)-64);}
    for(unsigned i=0;i<8;i++){put(rom,0xeb4a+2*i,0xe350);put(rom,0xe956+2*i,0xe350);}
    put(vdp.cram,49*2,0x00ee);memset(vdp.vram+0x350*32,0x10,32);memset(vdp.vram+0x34f*32,0x10,32);
    for(unsigned phase=0;phase<8;phase++){
        unsigned n=(phase&1)?4:1;memset(&markers,0,sizeof markers);markers.count=n;
        assert(zt_mp_coop_map_markers(&markers,&vdp,rom,sizeof rom,&m[0],roster,members,phase,(ZTR352Point){4096,4096},0));assert(markers.count==36*n);
        for(unsigned i=1;i<36;i++){const ZTR352Marker *g=&markers.marker[i*n];assert(g->dx==(int)i*32-64&&g->dy==-64&&g->texels[0]==0xffffff00u&&!g->texels[1]);if(n==4){assert(g[1].dx==g->dx+32&&g[1].dy==g->dy-32);assert(g[2].dx==g->dx+64&&g[2].dy==g->dy-64);assert(g[3].dx==g->dx+96&&g[3].dy==g->dy-96);}}
        assert(r352_marker_pixel(&markers,35*32-64,-64,0)==0xffffff00u);assert(r353_rows(map,&markers,(ZTR352Point){4096,4096},32,80,80,1,row,NULL));
        unsigned ink=0;for(unsigned k=0;k<80*80;k++)ink+=screen[k]==0xffffff00u;assert(ink);
        markers.count=n;assert(zt_mp_coop_map_markers(&markers,&vdp,rom,sizeof rom,&m[0],roster,members,phase,(ZTR352Point){4096,4096},1)&&markers.count==n);
        m[35].alive=0;poses[34][0x1029]=3;poses[33][0x28fc]=17;markers.count=n;
        assert(zt_mp_coop_map_markers(&markers,&vdp,rom,sizeof rom,&m[0],roster,members,phase,(ZTR352Point){4096,4096},0)&&markers.count==33*n);
        m[35].alive=1;poses[34][0x1029]=4;poses[33][0x28fc]=16;
    }
    puts("PASS all 8 native marker phases, 36 players, yellow palette, direction offsets, full-map scaling, same-floor/level/alive filters, deathmatch exclusion");
}
int main(void){activation();automap();return 0;}
