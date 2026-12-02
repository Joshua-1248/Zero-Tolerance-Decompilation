/* R481: exercise single-view wall helper and existing multi-view worker boundary with retail scenes.
 * Serial and parallel workers have independent storage; never use X11 here. */
#include "../src/gui_x11.c"
#include <assert.h>
static void clear_views(ZTR147CharacterView *v){
    for(unsigned i=0;i<4;i++){
        R217OverlayWorker *o=v->match_overlay[i];
        if(o&&o->threaded)r217_overlay_destroy(o);else r469_overlay_free_storage(o);
        v->match_overlay[i]=NULL;
    }
}
int main(int argc,char **argv){
    assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
    ZTR147CharacterView *a=calloc(1,sizeof *a),*b=calloc(1,sizeof *b);ZTNativePort *port=calloc(1,sizeof *port);assert(a&&b&&port);port->native.rom=rom;port->native.rom_len=2097152;a->port=b->port=port;a->match_profile=b->match_profile=1;
    uint64_t pixels=0,serial=0,parallel=0;unsigned comparisons=0,batches=0,cache=0,worker_jobs=0,wall_jobs=0,single_jobs=0;
    for(unsigned env=0;env<3;env++)for(unsigned humans=1;humans<=4;humans++){
        ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=humans;s.bots=humans==1?1:0;s.level=env*16;s.deathmatch=env%2;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
        ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCommand cmd[36]={0};
        for(unsigned i=0;i<humans;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
        for(unsigned t=0;t<8;t++){
            ZTR160Enhancements opt={0};opt.window_resolution_3d=1;opt.smooth_gradients=1;opt.remove_vertical_striping=t%2;opt.remove_checkerboarding=t%2;
            a->enhancements=b->enhancements=opt;a->video.smooth_presentation=b->video.smooth_presentation=1;
            zt_mp_mode_options(m,&opt,100,1);for(unsigned i=0;i<humans;i++)cmd[i].pad=(t%2?1:4)|((i%2)?8:16);assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,(t%3+1)/4.0);
            const uint32_t *p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));R479MpOverlay x[4]={0},y[4]={0};ZTR159Viewport vp[4];
            for(unsigned i=0;i<humans;i++){ZtMpRect dst;assert(zt_mp_rect(humans,i,t%2?2560:1601,t%2?1440:899,&dst));assert(!zt_r159_viewport(dst.w,dst.h,&vp[i]));}
            for(unsigned repeat=0;repeat<2;repeat++){
                a->match_prof_misses=b->match_prof_misses=0;assert(!setenv("ZT_MP_SERIAL","1",1));uint64_t begin=zt_r213_monotonic_ns();
                for(unsigned i=humans;i-->0;)x[i]=r479_mp_prepare(a,i,&vp[i],zt_mp_mode_view(m,i));
                for(unsigned i=0;i<humans;i++)r479_mp_wait(x[i].o);
                if(!repeat)serial+=zt_r213_monotonic_ns()-begin;
                assert(!unsetenv("ZT_MP_SERIAL"));begin=zt_r213_monotonic_ns();
                for(unsigned i=humans;i-->0;)y[i]=r479_mp_prepare(b,i,&vp[i],zt_mp_mode_view(m,i));
                for(unsigned i=0;i<humans;i++)r479_mp_wait(y[i].o);
                if(!repeat){parallel+=zt_r213_monotonic_ns()-begin;batches++;assert(a->match_prof_misses==humans&&b->match_prof_misses==humans);}else{assert(!a->match_prof_misses&&!b->match_prof_misses);cache+=humans;}
                for(unsigned i=0;i<humans;i++){
                    R217OverlayWorker *u=x[i].o,*v=y[i].o;assert(u&&v&&u->ok&&v->ok&&u->ready&&v->ready&&u!=v);assert(!u->threaded&&v->threaded==(i!=0));assert(r217_key_equal(&u->key,&v->key));assert(x[i].w==y[i].w&&x[i].h==y[i].h);size_t n=(size_t)x[i].w*x[i].h;assert(!memcmp(u->pixels,v->pixels,n*4));assert(!memcmp(&u->stats,&v->stats,sizeof u->stats));assert(u->edges==v->edges&&u->actors==v->actors&&u->changed==v->changed&&u->destriped==v->destriped&&u->gradient_pixels==v->gradient_pixels&&u->dither_pixels==v->dither_pixels);pixels+=n;comparisons++;assert(!u->wall_helper_used);if(!repeat&&v->wall_helper_used){wall_jobs++;if(humans==1)single_jobs++;}if(humans==1&&!repeat)assert(v->wall_helper_used==((size_t)x[i].w*x[i].h>=200000u));if(i&&!repeat)worker_jobs++;
                }
            }
        }
        clear_views(a);clear_views(b);zt_mp_mode_stop(m);printf("PASS region %u viewers %u\n",env,humans);fflush(stdout);
    }
    assert(single_jobs==24);printf("PASS wall helper jobs %u single-view jobs %u\n",wall_jobs,single_jobs);printf("PASS %u batches %u viewer comparisons %u cache hits %u worker jobs %llu pixels; serial %.3f ms parallel %.3f ms per cold batch\n",batches,comparisons,cache,worker_jobs,(unsigned long long)pixels,serial/1e6/batches,parallel/1e6/batches);free(a);free(b);free(port);free(rom);return 0;
}
