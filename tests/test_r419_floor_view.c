#include "../src/multiplayer/zt_mp_mode.c"
#include <assert.h>
static uint8_t before[65536],player_before[2][65536],scratch[65536];
static uint32_t expected_map[256*256],saved_frame[2][320*224];
static ZTNativeMenuVDP vdp;
static unsigned longword(const uint8_t*r,unsigned a){return word(r,a)*65536u+word(r,a+2);}
static void place(ZtMpCombatMember*m,unsigned floor,unsigned c){
    put(m->ram,0x1028,floor);put(m->ram,0xdec,256*(c%32)+128);put(m->ram,0xdee,256*(c/32)+128);
    lng(m->ram,0x1024,0xff0000+GRID+1024*floor);lng(m->ram,0xe12,0xff0000+GRID+1024*floor+c);lng(m->ram,0xe16,0xff0000+GRID+1024*floor+c);
    put(m->ram,0x116e,0);put(m->ram,0x1170,0);
}
static void check_map(ZtMpMode*m,unsigned viewer,unsigned id,ZtMpCombatWorld*w,const uint8_t*rom){
    const ZtMpRenderView*v=zt_mp_mode_view(m,viewer);const ZtMpCombatMember*p=m->session.actors[id];assert(v&&v->map_valid&&v->subject==id&&v->floor==p->ram[0x1029]);
    memcpy(scratch,w->ram,sizeof scratch);put(scratch,0x1028,p->ram[0x1029]);lng(scratch,0x1024,0xff0000+GRID+1024*p->ram[0x1029]);scratch[0x1062]=p->ram[0x1062];
    ZTR352Markers markers;assert(r352_world(scratch,p->ram,rom,2097152,&v->vdp,word(w->ram,0xeb6),expected_map,&markers));
    assert(!memcmp(v->map_pixels,expected_map,sizeof expected_map));
}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
    unsigned count=0,views=0;
    for(unsigned env=0;env<3;env++){
        ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=16*env;s.character[0]=s.character[1]=0;
        ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;
        memcpy(before,w->ram,sizeof before);
        const unsigned bg[]={1371750,1371430,1371590,1371910,1372070};
        for(unsigned floor=0;floor<16;floor++){
            memcpy(scratch,before,sizeof scratch);vdp=m->world.source->vdp;
            put(scratch,0x105e,65535);put(scratch,0x1060,65535);
            /* Poison the previous floor's three glyphs to require all writes. */
            put(scratch,0x6506,0xffff);put(scratch,0x650a,0xffff);put(scratch,0x650e,0xffff);
            assert(zt_mp_view_environment(scratch,rom,2097152,&vdp,floor,0));
            unsigned n=165-floor,e=before[0x7cc6+floor];if(e>4)e=0;
            assert(word(scratch,0x6506)==word(rom,0xb992+2*(n/100)));
            assert(word(scratch,0x650a)==word(rom,0xb992+2*((n/10)%10)));
            assert(word(scratch,0x650e)==word(rom,0xb992+2*(n%10)));
            assert(word(scratch,0x1028)==floor&&longword(scratch,0x1024)==0xff0000+GRID+1024*floor);
            assert(word(scratch,0xeb2)==e&&longword(scratch,0xeae)==bg[e]);count++;
        }
        assert(!memcmp(w->ram,before,sizeof before));
        ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
        unsigned floor=1,c=0;uint8_t used[1024]={0};
        while(floor<16&&!zt_mp_spawn_native(w->ram,rom,2097152,floor,used,528,0,0,&c))floor++;
        assert(floor<16);place(b,floor,c);
        a->ram[0x1062]=0;b->ram[0x1062]=128;
        memcpy(player_before[0],a->ram,65536);memcpy(player_before[1],b->ram,65536);
        const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));check_map(m,0,0,w,rom);check_map(m,1,1,w,rom);views+=2;
        memcpy(saved_frame[0],m->world.view[0].raw,sizeof saved_frame[0]);memcpy(saved_frame[1],m->world.view[1].raw,sizeof saved_frame[1]);
        assert(zt_mp_spy(&m->session,0,1)&&zt_mp_spy(&m->session,1,0));assert(zt_mp_mode_frame(m,&p,&x,&y));
        check_map(m,0,1,w,rom);check_map(m,1,0,w,rom);views+=2;
        assert(!memcmp(saved_frame[0],m->world.view[1].raw,sizeof saved_frame[0])&&!memcmp(saved_frame[1],m->world.view[0].raw,sizeof saved_frame[1]));
        assert(!memcmp(w->ram,before,sizeof before)&&!memcmp(a->ram,player_before[0],65536)&&!memcmp(b->ram,player_before[1],65536));
        printf("PASS env=%u 16 floor glyph/environment selections, floor 0/%u views, independent radar, swapped Spycam, read-only state\n",env,floor);zt_mp_mode_stop(m);
    }
    printf("PASS %u retail floor selections, %u actual viewport renders\n",count,views);free(rom);return 0;
}
