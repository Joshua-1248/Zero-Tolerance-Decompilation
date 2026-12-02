#define _POSIX_C_SOURCE 200809L
#include "native_crash_worker_r355.h"
#include "native_present_r158.h"
#include "native_game_r158_gen.h"
#include "native_texture_clock_r209.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
/* Native full module entry, also used by multiplayer environment setup. */
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
#ifdef ZT_R311_CANDIDATE
#include "zt_inventory_hud_r304.h"
#endif
#ifdef ZT_R284_COMPOSITE_AUDIT
#include <stdio.h>
#endif

uint64_t zt_r213_monotonic_ns(void){
    struct timespec t;
    if(clock_gettime(CLOCK_MONOTONIC,&t)!=0)return 0;
    return (uint64_t)t.tv_sec*UINT64_C(1000000000)+(uint64_t)t.tv_nsec;
}
/* Async work is charged for CPU time rather than scheduler descheduling.
 * Keep a separate wall-clock ceiling so an old job cannot block new work
 * indefinitely. Synchronous callers retain their original absolute deadline. */
static uint64_t r262_thread_ns(void){
    struct timespec t;
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)!=0)return 0;
    return (uint64_t)t.tv_sec*UINT64_C(1000000000)+(uint64_t)t.tv_nsec;
}
#define ZT_R213_SCRATCH_TIMEOUT 0x2130u
static uint16_t rw(const uint8_t *r, unsigned a) { return (uint16_t)((r[a] << 8) | r[a + 1u]); }
static void ww(uint8_t *r, unsigned a, uint16_t v) { r[a] = (uint8_t)(v >> 8); r[a + 1u] = (uint8_t)v; }

const ZTR208RenderSnapshot *zt_r208_displayed_snapshot(const ZTR158Game *g){
    if(!g||!g->capture_render)return NULL;
    for(unsigned i=0;i<3;i++){
        const ZTR208RenderSnapshot *s=&g->render_snapshot[(g->render_slot+3u-i)%3u];
        if(s->valid&&!memcmp(g->vdp.vram+0x20u,s->raster,10240u))return s;
    }
    return NULL;
}
int zt_r208_view_matches(const ZTR158Game *g){
    if(!g||g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active)return 0;
    if(zt_r208_displayed_snapshot(g))return 1;
    /* Compatibility for exact mode and historical synthetic fixtures. */
    return !g->capture_render && g->head_valid>=2 && !memcmp(g->vdp.vram+0x20u,g->head_ram+0x3926u,10240u);
}
/* The original 32x10, column-major playfield pattern map is the positive
 * proof that a completed scene may be presented. Don't guess by RGB. */
static int r220_playfield_layout(const ZTNativeMenuVDP *v){
    unsigned scroll=(v->reg[13]&0x3fu)*1024u;
    if(!(v->reg[1]&0x40u)||(v->reg[12]&15u)!=1u||(v->reg[16]&3u)!=1u||
       (v->reg[11]&7u)||v->vram[scroll+2u]||v->vram[scroll+3u]||v->vsram[2]||v->vsram[3])return 0;
    unsigned base=(v->reg[4]&7u)*8192u,found=0;
    for(unsigned y=0;y<=18u;y++)for(unsigned x=0;x<=8u;x++){
        int valid=1;
        for(unsigned j=0;j<10u&&valid;j++)for(unsigned i=0;i<32u;i++){
            unsigned a=(base+2u*((y+j)*64u+x+i))&65535u;
            if((rw(v->vram,a)&0x1fffu)!=1u+i*10u+j){valid=0;break;}
        }
        if(valid)found++;
    }
    return found==1u;
}
const ZTR208RenderSnapshot *zt_r220_source_snapshot(const ZTR158Game *g){
    if(!g||!g->capture_render||g->head_valid<2||!zt_r164_in_gameplay(g))return NULL;
    /* R228: the original uploads its raster during ordinary gameplay. A
     * complete private snapshot remains safe while the live DMA is active,
     * provided the actual playfield layout is still present. */
    int dma=g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active;
    if(dma&&!r220_playfield_layout(&g->vdp))return NULL;
    const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(g);
    const ZTR208RenderSnapshot *matched=s&&s->ram[0x28fcu]==g->ram[0x28fcu]&&s->cadence_generation==g->cadence_generation&&s->vblank<=g->vblanks?s:NULL;
    /* R230: exact VRAM matching may find an older uploaded scene after
     * a newer render has completed. Never roll the independent source
     * backward on an identified playfield. Exact legacy fixtures retain
     * the matched raster when the layout cannot be established. */
    if(!r220_playfield_layout(&g->vdp))return matched;
    const ZTR208RenderSnapshot *latest=matched;
    for(unsigned i=0;i<3u;i++){
        s=&g->render_snapshot[i];
        if(!s->valid||s->ram[0x28fcu]!=g->ram[0x28fcu]||s->cadence_generation!=g->cadence_generation||
           s->vblank>g->vblanks||g->vblanks-s->vblank>=90u)continue;
        if(!latest||s->serial>latest->serial)latest=s;
    }
    return latest;
}
uint64_t zt_r220_source_key(const ZTR158Game *g){
    const ZTR208RenderSnapshot *s=zt_r220_source_snapshot(g);return s?s->serial:zt_r208_view_key(g);
}
uint64_t zt_r208_view_key(const ZTR158Game *g){
    const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(g);
    return s?s->serial:g->ticks;
}

/* Scratch-only animation replay, independent of when the original pass can
 * next safely commit the list. Keys represent the number of updates since
 * the captured render input, so an unchanged camera still redraws at 15 Hz. */
static uint64_t r209_texture_steps(const ZTR158Game *g,const ZTR208RenderSnapshot *s){
    if(!g||!s||!g->smooth_enabled||!g->cadence_armed||g->texture_failed||g->texture_busy||
       g->cadence_generation!=s->cadence_generation||g->cadence_level!=s->ram[0x28fcu]||
       g->cadence_level!=g->ram[0x28fcu]||!g->texture_next||
       g->texture_ticks<s->texture_tick||!rw(s->ram,0xbcd6u))return 0;
    uint64_t steps=g->texture_ticks-s->texture_tick;
    if(g->vblanks>=g->texture_next){uint64_t pending=1u+(g->vblanks-g->texture_next)/4u;if(pending>64u)return 0;steps+=pending;}
    return steps<=64u?steps:0;
}
uint64_t zt_r209_visual_texture_key(const ZTR158Game *g){return r209_texture_steps(g,zt_r208_displayed_snapshot(g));}
uint64_t zt_r220_texture_key(const ZTR158Game *g){return r209_texture_steps(g,zt_r220_source_snapshot(g));}
int zt_r209_replay_visual_textures(const ZTR158Game *g,const ZTR208RenderSnapshot *s,uint8_t ram[65536]){
    uint64_t steps=r209_texture_steps(g,s);
    for(uint64_t i=0;i<steps;i++)if(zt_r209_texture_apply(ram)){
        /* All callers start with the unmodified captured RAM. */
        memcpy(ram,s->ram,65536u);return -1;
    }
    return (int)steps;
}

void zt_r208_automap_present(ZTR208MapCache *cache,uint32_t *frame,size_t stride,
                             uint64_t vblank,unsigned level,int enabled){
    if(!cache)return;
    if(!enabled||!frame||stride<320u){cache->valid=0;return;}
    uint64_t slot=zt_r345_map_slot(vblank);
    if(!cache->valid||cache->slot!=slot||cache->level!=level){
        for(unsigned y=0;y<80;y++)memcpy(cache->pixels+y*80u,frame+(136u+y)*stride+104u,80u*sizeof(uint32_t));
        cache->slot=slot;cache->level=level;cache->valid=1;
    }else for(unsigned y=0;y<80;y++)memcpy(frame+(136u+y)*stride+104u,cache->pixels+y*80u,80u*sizeof(uint32_t));
}
void zt_r166_upscale_2x_xrgb32(const uint32_t *src,size_t src_stride,
                               uint8_t *dst,size_t dst_bytes_per_line,
                               unsigned width,unsigned height){
    if(!src || !dst)return;
    for(unsigned y=0u;y<height;y++){
        uint32_t *line=(uint32_t *)(void *)(dst+(size_t)(2u*y)*dst_bytes_per_line);
        for(unsigned x=0u;x<width;x++){
            uint32_t pixel=src[(size_t)y*src_stride+x]&0x00ffffffu;
            line[2u*x]=pixel;
            line[2u*x+1u]=pixel;
        }
        memcpy(dst+(size_t)(2u*y+1u)*dst_bytes_per_line,
               line,(size_t)(2u*width)*sizeof(uint32_t));
    }
}

void zt_r158_pose_from_ram(const uint8_t ram[65536], ZTR158Pose *out) {
    out->x = rw(ram, 0x0DECu); out->y = rw(ram, 0x0DEEu);
    out->angle = (uint16_t)(rw(ram, 0x0E04u) & 0x1FFu);
    out->vertical = (int16_t)rw(ram, 0x0E1Au);
    out->tick = 0;
}
int zt_r158_pose_lerp(const ZTR158Pose *a, const ZTR158Pose *b, double t, ZTR158Pose *out) {
    int dx = (int)(int16_t)(b->x - a->x), dy = (int)(int16_t)(b->y - a->y);
    int da = ((int)b->angle - (int)a->angle) & 0x1FF;
    /* A modern quick turn is +256, plus at most one native yaw step.
     * Preserve clockwise motion instead of snapping or choosing the opposite arc. */
    int quick = da >= 240 && da <= 272;
    if(da >= 256 && !quick) da -= 512;
    if(t < 0.0) t = 0.0;
    if(t > 1.0) t = 1.0;
    *out = *b;
    if(dx > 256 || dx < -256 || dy > 256 || dy < -256 || (!quick && (da > 64 || da < -64)) ||
       b->vertical - a->vertical > 512 || b->vertical - a->vertical < -512) return 1;
    out->x = (uint16_t)(a->x + (int)(dx * t));
    out->y = (uint16_t)(a->y + (int)(dy * t));
    out->angle = (uint16_t)((a->angle + (int)(da * t) + 512) & 0x1FF);
    out->vertical = (int16_t)(a->vertical + (int)((b->vertical - a->vertical) * t));
    return 0;
}

/* Scratch renders must have no side effects: VDP/Z80/sound requests the
 * original renderer may issue (palette pulse, HUD digits, door sounds) are
 * absorbed here.  The live game already performed them once per pass. */
static uint32_t scratch_read(ZTCpu *c, uint32_t addr, unsigned size) {
    (void)c; (void)size;
    if(addr == 0xA11100u || addr == 0xA11101u) return 0;
    return 0;
}
static void scratch_write(ZTCpu *c, uint32_t addr, uint32_t value, unsigned size) {
    (void)c; (void)addr; (void)value; (void)size;
}

/* The original actor blitters write packed raster bytes in $EDA0..$F6E6.
 * Reuse the runtime's existing instruction hook and byte-write footprint,
 * never patch original renderer code. Mark both nibbles conservatively. */
typedef struct {uint8_t *actors;ZTR206WallTrace *walls;int column;
    unsigned actor_id;uint32_t source;uint64_t deadline,cpu_deadline;uint32_t composite_desc,composite_bank;} R206TraceContext;
static int r262_budget_expired(const R206TraceContext *t){
    return (t->deadline && zt_r213_monotonic_ns()>=t->deadline)||
        (t->cpu_deadline && r262_thread_ns()>=t->cpu_deadline);
}
static const uint8_t wall_store_bits[]={
#include "native_wall_trace_r206.inc"
};
static const uint8_t shaded_store_bits[]={
#include "native_shaded_store_r230.inc"
};
static const uint8_t wall_row_source[]={
#include "native_wall_rows_r238.inc"
};
static unsigned trace_word(const ZTCpu *c,int off){return rw(c->ram,(c->a[6]+(uint32_t)off)&65535u);}
static unsigned trace_long(const ZTCpu *c,int off){return (trace_word(c,off)<<16)|trace_word(c,off+2);}
static int trace_byte(const ZTCpu *c,uint32_t a,uint8_t *out){
    a&=0xffffffu;
    if(a>=0xff0000u){*out=c->ram[a&65535u];return 0;}
    if(a<c->rom_len){*out=c->rom[a];return 0;}
    return -1;
}
static void capture_column(ZTCpu *c,R206TraceContext *t,int unsupported){
    ZTR206WallTrace *w=t->walls;
    unsigned p=c->a[4]&0xffffffu;
    if(unsupported)p-=2u; /* $D6A2 already postincremented A4 */
    t->column=-1;
    if(p<0xff6126u || p>=0xff6226u || (p&1u))return;
    unsigned x=(p-0xff6126u)/2u;
    ZTR206WallColumn *v=&w->column[x];
    /* $D6A8 draws only the original upper/lower background spans.
     * Keep the earlier wall provenance until an actual overwrite. */
    if(unsupported)return;
    memset(v,0,sizeof(*v));
    for(unsigned y=0;y<80;y++){
        unsigned o=80u*(x&~3u)+(x&3u)+4u*y;
        w->wall[o]=w->span_clip[o]=0;
    }
    if(!w->segments)return;
    unsigned ptr=trace_long(c,-29072)&0xffffffu;
    unsigned art=0x12ef26u;
    if(ptr<0xff63c6u || ptr>=0xff73c6u || ((ptr-0xff63c6u)&3u))return;
    unsigned rel=ptr-0xff63c6u, group=rel%16u, base=ptr-group;
    for(unsigned i=0;i<8;i++)v->tex[i]=rw(c->ram,(base&65535u)+2u*i);
    if(v->tex[group/2u]>=255u||v->tex[group/2u+1u]>=255u)return;
    unsigned a1=c->a[1]&0xffffffu,a2=c->a[2]&0xffffffu;
    unsigned upper=art+512u*v->tex[group/2u],lower=art+512u*v->tex[group/2u+1u];
    if(a1<upper || a1>=upper+512u || (a1-upper)%32u || a2!=lower+(a1-upper))return;
    unsigned h=c->d[2];
    if(h<256u || h>0x7fff00u)return;
    v->height256=h;v->height_step=(int32_t)c->d[1];v->segment=w->segments;
    v->u256=(uint16_t)((group/4u*16u+(a1-upper)/32u)*256u+(trace_word(c,-29092)&255u));
    v->u_step=(int16_t)c->d[6];
    if(c->last_pc==0xd210u){v->pitch=(int16_t)trace_word(c,-29158);v->offset=(int16_t)trace_word(c,-28292);}
    unsigned table=trace_long(c,-29014)&0xffffffu;
    if(table!=0x4392u && table!=0x4436u)return;
    /* The actual wall-store instruction selects its shade mapping. Do
     * not infer it from the projected height or the nominal dispatch table.
     * Publish a valid column only after its first verified texture store. */
    t->column=(int)x;
}
static void capture_actor(ZTCpu *c,R206TraceContext *t){
    ZTR206WallTrace *w=t->walls;
    int x=(int16_t)c->d[1],y=(int16_t)c->d[2],h=(int16_t)c->d[0],width=(int16_t)c->d[4];
    uint32_t art=c->a[1]&0xffffffu;
    t->actor_id=0;t->source=UINT32_MAX;
    if(!w||w->actor_count>=ZT_R207_MAX_ACTORS||width<=0||h<=0||x>=128||y>=80||x+width<=0||y+h<=0||
       art>=c->rom_len||c->rom_len-art<512u)return;
    ZTR207Actor *a=&w->actors[w->actor_count++];
    *a=(ZTR207Actor){art,(int16_t)x,(int16_t)y,(int16_t)width,(int16_t)h,
        (int16_t)trace_word(c,-28524),(uint8_t)(trace_word(c,-28536)!=0)};
    t->actor_id=w->actor_count;
    /* The two original descriptor loops call the same cell scaler. Check
       the actual return address, source pointer, cell coordinates and flip. */
    unsigned d=t->composite_desc,b=t->composite_bank,sp=c->a[7]&65535u,cell=c->a[3]&0xffffffu;
    if(d&&b&&d<c->rom_len&&c->rom_len-d>=38u&&b<c->rom_len&&sp<=65532u){
        unsigned ret=((unsigned)rw(c->ram,sp)<<16)|rw(c->ram,sp+2);
        const uint8_t *p=c->rom+d;
        if((ret==0x1bd58u||ret==0x1be28u)&&cell>=d+6u&&cell<d+22u&&p[4]&&p[4]<=4&&p[5]&&p[5]<=4){
            unsigned i=cell-d-6u,xx=i%4u,yy=i/4u;
            if(xx<p[4]&&yy<p[5]&&art==b+512u*p[22+i]&&a->flip==!!p[6+i]){
                unsigned k=w->actor_count-1;w->composite[k].id=((uint64_t)d<<24)|b;
                w->composite[k].x=(uint8_t)xx;w->composite[k].y=(uint8_t)yy;
                w->composite[k].w=p[4];w->composite[k].h=p[5];
            }
        }
    }
}
static void capture_actor_store(ZTCpu *c,R206TraceContext *t,unsigned pc){
    ZTR206WallTrace *w=t->walls;
    unsigned at=c->a[0]&0xffffffu;
    if(at<0xff3926u||at>=0xff6126u)return;
    ZTR207ActorSample *s=&w->sample[at-0xff3926u];
    memset(&w->transparent[at-0xff3926u],0,sizeof w->transparent[0]);
    memset(&w->transparent_prior[at-0xff3926u],0,sizeof w->transparent_prior[0]);
    uint8_t under=c->ram[at&65535u];
    uint8_t under_valid=(uint8_t)(t->actors && !(t->actors[at&65535u]&2u));
    /* R243: retain a proven earlier actor write, not an arbitrary byte
     * from an overlapping/unknown renderer. The new store is still checked
     * below before any metadata is published. */
    if(t->actors && (t->actors[at&65535u]&2u) && s->id &&
       s->id!=t->actor_id && s->id<=w->actor_count && s->value==under)
        under_valid=2u;
    ZTR207ActorSample previous=*s;
    ZTR207ActorSample *prior=&w->prior[at-0xff3926u];
    ZTR207ActorSample earlier=*prior;
    ZTR207ActorSample *deep=&w->prior_deep[at-0xff3926u];
    memset(deep,0,sizeof *deep);
    memset(prior,0,sizeof(*prior));
    memset(s,0,sizeof(*s));
    if(!t->actor_id)return;
    const ZTR207Actor *a=&w->actors[t->actor_id-1u];
    uint32_t shade=c->a[3]&0xffffffu;
    if(t->source<a->art||t->source-a->art>=512u||shade>=c->rom_len||c->rom_len-shade<256u)return;
    uint8_t raw=c->rom[t->source];
    uint8_t value=c->rom[shade+raw];
    if(!raw||!value)return;
    if(pc==0xf126u||pc==0xf136u){if((uint8_t)c->d[1]!=value)return;}
    else if((uint16_t)c->d[1]!=raw)return;
    *s=(ZTR207ActorSample){shade,(uint16_t)t->actor_id,(uint16_t)(t->source-a->art),value,under,under_valid};
    if(under_valid==2u){
        *prior=previous;
        if(previous.under_valid==2u&&earlier.id&&earlier.id<previous.id&&
           earlier.value==previous.under&&earlier.source<512u)*deep=earlier;
    }
    w->actor_stores++;
}
/* Record depth-approved zero reads, including a later actor over a
 * verified earlier opaque store. The skipped read never owns the raster. */
static void capture_actor_transparent(ZTCpu *c,R206TraceContext *t){
    ZTR206WallTrace *w=t->walls;
    unsigned at=c->a[0]&0xffffffu;
    if(!t->actor_id||at<0xff3926u||at>=0xff6126u||!t->actors||
       (uint8_t)c->d[1])return;
    const ZTR207Actor *a=&w->actors[t->actor_id-1u];
    uint32_t shade=c->a[3]&0xffffffu;
    if(t->source<a->art||t->source-a->art>=512u||shade>=c->rom_len||
       c->rom_len-shade<256u||c->rom[t->source])return;
    unsigned o=at-0xff3926u;
    uint8_t background=c->ram[at&65535u];
    const ZTR207ActorSample *previous=&w->sample[o];
    if(t->actors[at&65535u]&2u){
        if(!previous->id||previous->id>=t->actor_id||previous->value!=background)return;
    }else if(previous->id)return;
    ZTR207ActorSample *last=&w->transparent[o],*prior=&w->transparent_prior[o];
    if(last->id!=t->actor_id){
        memset(prior,0,sizeof *prior);
        if(last->id && last->id<t->actor_id && last->value==background)*prior=*last;
    }else if(prior->value!=background)memset(prior,0,sizeof *prior);
    w->transparent[o]=(ZTR207ActorSample){shade,(uint16_t)t->actor_id,
        (uint16_t)(t->source-a->art),background,background,1};
}
static void trace_step(ZTCpu *c,R206TraceContext *t){
    unsigned pc=c->last_pc;
    if((t->deadline||t->cpu_deadline) && !(c->steps&1023u) && r262_budget_expired(t)){
        zt_cpu_fault(c,pc,ZT_R213_SCRATCH_TIMEOUT);return;
    }
    c->footprint=(pc>=0xEDA0u && pc<=0xF6E6u)?t->actors:NULL;
    if(!t->walls)return;
    if(pc==0x1bd1eu||pc==0x1bdeeu){t->composite_desc=c->a[1]&0xffffffu;t->composite_bank=c->a[2]&0xffffffu;}
#ifdef ZT_R284_COMPOSITE_AUDIT
    /* Diagnostic only: original descriptor pointer before the 4x4 cell
       iteration, and the original graphics-bank pointer. */
    if(pc==0x1bd1eu||pc==0x1bdeeu){
        unsigned d=c->a[1]&0xffffffu,b=c->a[2]&0xffffffu;
        if(d<c->rom_len&&c->rom_len-d>=38u&&b<c->rom_len){
            const uint8_t *p=c->rom+d;unsigned w=p[4],h=p[5];int valid=w&&h&&w<=4&&h<=4&&p[2]&&p[3];
            for(unsigned y=0;y<h&&valid;y++)for(unsigned x=0;x<w;x++){
                unsigned at=b+512u*p[22+y*4+x];if(at>=c->rom_len||c->rom_len-at<512u)valid=0;
            }
            if(valid){static unsigned seen_d[8192],seen_b[8192],count;unsigned i=0;
                while(i<count&&(seen_d[i]!=d||seen_b[i]!=b))i++;
                if(i==count&&count<8192){seen_d[count]=d;seen_b[count++]=b;
                    printf("COMPOSITE %06x bank=%06x pc=%06x descriptor=",d,b,pc);
                    for(unsigned j=0;j<38;j++)printf("%02x",p[j]);
                    puts("");
                }
            }
        }
    }
#endif
    if(pc==0xeda0u)capture_actor(c,t);
    if(pc==0xf110u||pc==0xf11eu)t->source=c->a[1]&0xffffffu;
    if(pc>=0xf28au&&pc<=0xf6dcu&&(pc-0xf28au)%14u==0u)
        t->source=(c->a[1]+(uint32_t)(int32_t)(int16_t)c->d[1])&0xffffffu;
    if(pc==0xf120u||pc==0xf134u||(pc>=0xf28eu&&pc<=0xf6e0u&&(pc-0xf28eu)%14u==0u))
        capture_actor_transparent(c,t);
    if(pc==0xf126u||pc==0xf136u||(pc>=0xf290u&&pc<=0xf6e2u&&(pc-0xf290u)%14u==0u))
        capture_actor_store(c,t,pc);
    if(pc==0xccb6u){t->walls->segments++;t->column=-1;}
    if(pc==0xce46u||pc==0xcf84u||pc==0xd210u)capture_column(c,t,0);
    if(pc==0xd6a8u)capture_column(c,t,1);
    /* R290: observe both unrolled background copiers and all pitched/close
     * column background loops, independently of the wall capture. A later
     * wall store invalidates that byte even when its texture is unsupported. */
    unsigned dst=c->a[0]&0xffffffu;
    unsigned bg_pc=((pc>=0x4766u&&pc<=0x48a2u&&(pc-0x4766u)%4u==0u)||
                    (pc>=0x7fdau&&pc<=0x8116u&&(pc-0x7fdau)%4u==0u));
    unsigned bg_loop=pc==0xd27eu||pc==0xd2d6u||pc==0xd350u||pc==0xd370u||pc==0xd40au;
    if(bg_pc||bg_loop){
        if(dst>=0xff3926u&&dst<0xff6126u){
            unsigned o=dst-0xff3926u,y=(o%320u)/4u;
            unsigned col=(o/320u)*4u+(o&3u);
            /* The unrolled copier is also called by $D6DE/$D716. Their
             * return addresses identify actual upper/lower clip writes,
             * not the ordinary wall scaler's background copies. A clip
             * may write zero, some or all rows; do not discard surviving
             * wall source coordinates, shade, or effective scaler height. */
            unsigned sp=c->a[7]&65535u;
            if(bg_pc&&sp<=65532u){
                unsigned ret=((unsigned)rw(c->ram,sp)<<16)|rw(c->ram,sp+2u);
                if(ret==0xd6e0u||ret==0xd718u){
                    t->walls->wall[o]=0;
                    t->walls->span_clip[o]=1;
                    t->walls->column[col].direct_row[y]=0;
                    t->walls->column[col].background_flags=4u;
                }
            }
            unsigned src=c->a[bg_pc?5:3]&0xffffffu,base=src-y;
            t->walls->gradient_source[o]=0;
            if(base==0xff6226u||base==0xff6276u){
                unsigned idx=src-0xff6226u;
                if(!t->walls->gradient_valid){memcpy(t->walls->gradient_tables,c->ram+0x6226u,160u);t->walls->gradient_valid=1;}
                if(t->walls->gradient_tables[idx]==c->ram[src&65535u])t->walls->gradient_source[o]=(uint8_t)(1u+idx/80u);
            }
        }
    }else{
        unsigned store=0;
        if(pc>=0x48a8u&&pc<=0x7e9eu&&!(pc&1u)){
            unsigned i=(pc-0x48a8u)/2u;store=(wall_store_bits[i/8u]>>(i%8u))&1u;
        }else if(pc>=0x7ea4u&&pc<=0x7f80u){
            /* All actual move.b stores in the special small-wall scaler. */
            switch(pc){
            case 0x7ea4u:case 0x7eaau:case 0x7eaeu:case 0x7eb2u:case 0x7eb8u:case 0x7ebcu:case 0x7ec2u:case 0x7ec6u:case 0x7ecau:case 0x7ed0u:case 0x7ed4u:case 0x7edau:case 0x7edeu:case 0x7ee2u:case 0x7ee8u:case 0x7eecu:case 0x7ef0u:case 0x7ef6u:case 0x7efau:case 0x7f00u:case 0x7f04u:case 0x7f08u:case 0x7f0eu:
            case 0x7f16u:case 0x7f1cu:case 0x7f20u:case 0x7f24u:case 0x7f2au:case 0x7f2eu:case 0x7f34u:case 0x7f38u:case 0x7f3cu:case 0x7f42u:case 0x7f46u:case 0x7f4cu:case 0x7f50u:case 0x7f54u:case 0x7f5au:case 0x7f5eu:case 0x7f62u:case 0x7f68u:case 0x7f6cu:case 0x7f72u:case 0x7f76u:case 0x7f7au:case 0x7f80u:store=1;break;
            default:break;
            }
        }else if(pc==0xce94u||pc==0xcfd2u){dst=c->a[3]&0xffffffu;store=1;}
        else if(pc==0xce96u||pc==0xcfd4u||pc==0xd2fcu||pc==0xd328u||pc==0xd3a0u||pc==0xd3e2u)store=1;
        if(store&&dst>=0xff3926u&&dst<0xff6126u)t->walls->gradient_source[dst-0xff3926u]=0;
    }
    if(t->column<0)return;
    unsigned a=c->a[0]&0xffffffu;
    /* R224: the original $4766..$48A2 scaler copies A5 sequentially
     * to raster rows and skips the wall span. Recover its full source
     * column, accepting only the known two 80-byte background tables.
     * Both upper and lower copies must corroborate the same mapping. */
    if(pc>=0x4766u&&pc<=0x48a2u&&(pc-0x4766u)%4u==0u &&
       a>=0xff3926u&&a<0xff6126u){
        unsigned o=a-0xff3926u,x=(o/320u)*4u+(o&3u),y=(o%320u)/4u;
        ZTR206WallColumn *v=&t->walls->column[t->column];
        if(x==(unsigned)t->column && !(v->background_flags&4u)){
            unsigned src=c->a[5]&0xffffffu,base=src-y;
            if((base!=0xff6226u&&base!=0xff6276u)||
               (v->background_flags&&v->background_base!=(base&65535u))){
                v->background_flags=4u;
            }else{
                if(!v->background_flags){v->background_base=(uint16_t)base;
                    memcpy(v->background,c->ram+(base&65535u),80);}
                if(v->background[y]!=c->ram[src&65535u])v->background_flags=4u;
                else v->background_flags|=(uint8_t)(y<40u?1u:2u);
            }
        }
    }
    int art_store=0;
    if(pc>=0x48a8u&&pc<=0x7e9eu && !(pc&1u)){
        unsigned n=(pc-0x48a8u)/2u;
        art_store=(wall_store_bits[n/8u]>>(n%8u))&1u;
    }else if(pc==0xce94u||pc==0xcfd2u){a=c->a[3]&0xffffffu;art_store=1;}
    else if(pc==0xce96u||pc==0xcfd4u||pc==0xd2fcu||pc==0xd328u||pc==0xd3a0u||pc==0xd3e2u)art_store=1;
    if(art_store && a>=0xff3926u && a<0xff6126u){
        unsigned o=a-0xff3926u,x=(o/320u)*4u+(o&3u);
        if(x==(unsigned)t->column){
            ZTR206WallColumn *v=&t->walls->column[x];
            /* Observe the actual scaler store, rather than trusting its
             * earlier dispatch prediction. For table-scaled walls A3 is
             * the selected shade table; close/direct scalers bypass it. */
            if(!v->shade_observed){
                int shaded=0;
                if(pc>=0x48a8u&&pc<=0x7e9eu){unsigned n=(pc-0x48a8u)/2u;shaded=(shaded_store_bits[n/8u]>>(n%8u))&1u;}
                v->valid=1;
                for(unsigned i=0;i<256u;i++){
                    if(!shaded)v->shade[i]=(uint8_t)i;
                    else if(trace_byte(c,(c->a[3]&0xffffffu)+i,&v->shade[i])){v->valid=0;break;}
                }
                v->shade_observed=1;
                if(v->valid)t->walls->accepted++;
            }
            t->walls->wall[o]=1;t->walls->sample[o].id=0;
            /* The close/pitched direct loops have already loaded the
             * byte at the store hook. Their source pointer is either
             * still at the predecrement upper byte, or one beyond the
             * postincrement lower/upper byte. Validate against the
             * original captured pair and the byte about to be written. */
            unsigned y=(o%320u)/4u,half=0,src=0,value=0;
            int check_value=1;
            switch(pc){
            case 0xce94u: case 0xcfd2u: src=c->a[4];value=c->d[5];break;
            case 0xce96u: case 0xcfd4u: half=1;src=c->a[5]-1u;value=c->d[6];break;
            case 0xd2fcu: case 0xd3a0u: src=c->a[1]-1u;value=c->d[0];break;
            case 0xd328u: case 0xd3e2u: half=1;src=c->a[2]-1u;value=c->d[0];break;
            default:
                if(pc>=0x48a8u&&pc<=0x7e9eu){
                    unsigned desc=wall_row_source[(pc-0x48a8u)/2u];
                    if(desc){
                        check_value=(desc&128u)!=0;
                        unsigned code=(desc&127u)-1u;
                        half=code/34u;
                        src=c->a[1u+half]+(uint32_t)((int)(code%34u)-1);
                        value=c->d[0];
                    }
                }
                break;
            }
            v->direct_row[y]=0;
            if(src){
                unsigned pair=v->u256/256u,tex=v->tex[(pair/16u)*2u+half];
                unsigned base=0x12ef26u+tex*512u+(pair%16u)*32u;
                src&=0xffffffu;
                if(tex<255u&&src>=base&&src-base<32u&&src<c->rom_len&&
                   (!check_value||c->rom[src]==(uint8_t)value))
                    v->direct_row[y]=(uint8_t)(half*32u+src-base+1u);
            }

            /* The centered table dispatch clears bit 0 of integer height.
             * Only publish its effective height when the actual stores
             * corroborate the entire centered footprint. Near/clipped and
             * pitched paths retain the original continuous projection. */
            if(pc>=0x48a8u&&pc<=0x7e9eu&&!v->pitch&&!v->offset){
                unsigned h=(v->height256/256u)&~1u,y=(o%320u)/4u;
                if(h>=2u&&h<=80u){
                    unsigned first=40u-h/2u,last=40u+h/2u-1u;
                    if(y<first||y>last)v->scaler_height=0;
                    else if(y==last){
                        unsigned ok=1;
                        for(unsigned row=0;row<80u;row++){
                            unsigned off=80u*(x&~3u)+(x&3u)+4u*row;
                            if((t->walls->wall[off]!=0)!=(row>=first&&row<=last)){ok=0;break;}
                        }
                        if(ok)v->scaler_height=(uint8_t)h;
                    }
                }
            }
        }
    }
}
static void actor_trace_step(ZTCpu *c){
    ZTR158Game *scratch=c->user;
    trace_step(c,scratch->hook_user);
}
/* A live trace is attached to exactly the original snapshot slot. No scratch
 * replay, time budget or interpolated pose is needed for this fallback. */
typedef struct {
    ZTR206WallTrace walls[3];
    uint8_t actors[3][10240],footprint[65536];
    uint64_t serial[3];
    R206TraceContext context;
    unsigned slot;
} R229LiveTrace;
int zt_r229_trace_begin(ZTR158Game *g,unsigned slot){
    if(!g||slot>=3u)return 0;
    R229LiveTrace *t=g->r229_trace;
    if(!t){t=calloc(1,sizeof *t);if(!t)return 0;g->r229_trace=t;}
    t->slot=slot;t->serial[slot]=0;
    memset(&t->walls[slot],0,sizeof t->walls[slot]);
    memset(t->footprint,0,sizeof t->footprint);
    t->context=(R206TraceContext){t->footprint,&t->walls[slot],-1,0,UINT32_MAX,0,0,0,0};
    return 1;
}
void zt_r229_trace_step(ZTR158Game *g,ZTCpu *c){
    R229LiveTrace *t=g->r229_trace;
    if(t&&!c->in_irq){
        unsigned pc=c->last_pc;
        /* Most original instructions cannot draw a wall or actor. */
        if((pc>=0x4766u&&pc<=0x8116u)||(pc>=0xccb6u&&pc<=0xd6a8u)||
           (pc>=0xeda0u&&pc<=0xf6e6u))trace_step(c,&t->context);
        else c->footprint=NULL;
    }else c->footprint=NULL;
}
void zt_r229_trace_end(ZTR158Game *g,unsigned slot,uint64_t serial){
    R229LiveTrace *t=g?g->r229_trace:NULL;
    if(!t||slot>=3u||slot!=t->slot)return;
    for(unsigned i=0;i<10240u;i++)t->actors[slot][i]=(uint8_t)((t->footprint[0x3926u+i]&2u)!=0u);
    if(t->walls[slot].accepted||t->walls[slot].actor_stores||t->walls[slot].gradient_valid)t->serial[slot]=serial;
}
void zt_r229_trace_destroy(ZTR158Game *g){if(g){free(g->r229_trace);g->r229_trace=NULL;}}
int zt_r229_live_cache(const ZTR158Game *g,ZTR166ViewCache *cache){
    const ZTR208RenderSnapshot *s=zt_r220_source_snapshot(g);
    const R229LiveTrace *t=g?g->r229_trace:NULL;
    if(!s||!t||!cache||!g->r229_window3d)return 0;
    unsigned slot=(unsigned)(s-g->render_snapshot);
    if(slot>=3u||!t->serial[slot]||t->serial[slot]!=s->serial){
        const ZTR208RenderSnapshot *prior=NULL;
        for(unsigned i=0;i<3u;i++){
            const ZTR208RenderSnapshot *q=&g->render_snapshot[i];
            if(!q->valid||!t->serial[i]||q->serial!=t->serial[i]||q->serial>s->serial||
               q->cadence_generation!=g->cadence_generation||q->ram[0x28fcu]!=g->ram[0x28fcu]||
               q->vblank>g->vblanks||g->vblanks-q->vblank>6u)continue;
            if(!prior||q->serial>prior->serial)prior=q;
        }
        if(!prior)return 0;
        s=prior;slot=(unsigned)(s-g->render_snapshot);
    }
    if(!cache->valid||cache->head_tick!=s->serial){
        cache->head_tick=s->serial;cache->texture_key=s->texture_tick;
        cache->pose=(ZTR158Pose){s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        memcpy(cache->raster,s->raster,sizeof cache->raster);
        memcpy(cache->actor,t->actors[slot],sizeof cache->actor);
        cache->walls=t->walls[slot];cache->valid=cache->actor_valid=1;
    }
    cache->r220_origin=g->vblanks;cache->r220_independent=cache->r220_late=1;
    return 1;
}
/* Untraced smooth presentation only checks time at a virtual cycle
 * boundary, not at every original instruction. */
static void r213_budget_step(ZTCpu *c){
    ZTR158Game *scratch=c->user;
    R206TraceContext *t=scratch->hook_user;
    if(r262_budget_expired(t))
        zt_cpu_fault(c,c->last_pc,ZT_R213_SCRATCH_TIMEOUT);
    c->raster_at=c->cycles+4096;
}
static int r213_render_view_trace(const ZTR158Game *g,const ZTR158Pose *pose,
                             uint8_t raster[10240],uint8_t actor[10240],ZTR206WallTrace *walls,
                             uint64_t deadline,uint64_t cpu_deadline,ZTR166ViewCache *diagnostics) {
    uint8_t *ram,*footprint=NULL;
    ZTCpu c;R206TraceContext trace={NULL,walls,-1,0,UINT32_MAX,deadline,cpu_deadline,0,0};
    ZTR158Game *scratch=NULL;
    if(walls)memset(walls,0,sizeof(*walls));
    if(!g || !pose || !raster || !g->cpu.rom || pose->angle>=512u ||
       g->cpu.rom_len<0x8124u+512u*4u) return -1;
    ram = (uint8_t *)malloc(65536);
    if(!ram) return -1;
    if(actor){footprint=(uint8_t*)calloc(65536u,1u);if(!footprint){free(ram);return -1;}}
    const ZTR208RenderSnapshot *snapshot=zt_r208_displayed_snapshot(g);
    memcpy(ram, snapshot?snapshot->ram:g->head_ram, 65536);
    if(snapshot)zt_r209_replay_visual_textures(g,snapshot,ram);
    /* R232: the original main loop sets FF0002=2 before rendering;
     * VBlank's $29E6/$2CEC paths release the shared DMA raster. Original
     * wall/actor routines wait on this word ($CD00, $D60A, etc.). Our
     * isolated raster has no DMA reader and no live IRQ, so it is already
     * writable. Release only this private buffer, after texture replay
     * (which may restore snapshot RAM on failure). Never touch live RAM. */
    ww(ram, 0x0002u, 0u);
    ww(ram, 0x0DECu, pose->x); ww(ram, 0x0DEEu, pose->y);
    ww(ram, 0x0E04u, pose->angle);
    /* original $DC84: direction vector pair from the ROM table at $8124 */
    if(!snapshot || pose->angle!=snapshot->pose[2]) {
    ww(ram, 0x0E00u, (uint16_t)((g->cpu.rom[0x8124u + 4u * pose->angle] << 8) | g->cpu.rom[0x8125u + 4u * pose->angle]));
    ww(ram, 0x0E02u, (uint16_t)((g->cpu.rom[0x8126u + 4u * pose->angle] << 8) | g->cpu.rom[0x8127u + 4u * pose->angle]));
    }
    ww(ram, 0x0E1Au, (uint16_t)pose->vertical);
    memset(&c, 0, sizeof c);
    c.ram = ram; c.rom = g->cpu.rom; c.rom_len = g->cpu.rom_len;
    c.io_read = scratch_read; c.io_write = scratch_write;
    c.a[6] = 0xFF8000u; c.a[7] = 0xFFF000u - 0x100u;
    if(snapshot && snapshot->regs_valid){
        memcpy(c.d,snapshot->d,sizeof c.d);memcpy(c.a,snapshot->a,sizeof c.a);SR_SET(&c,snapshot->sr);
    }
    c.step_limit = 20000000u; c.irq_at = INT64_MAX;
    /* Full original dispatcher includes $F104 and other dynamic actor paths
     * missing from the reduced view module. Use an isolated, zeroed game
     * context so optional host hooks cannot act on live gameplay. */
    {
        scratch=calloc(1,sizeof(*scratch));
        if(!scratch){free(footprint);free(ram);return -1;}
        scratch->hook_user=&trace;trace.actors=footprint;
        c.user=scratch;
        if(actor||walls){c.raster_hook=actor_trace_step;c.raster_at=0;}
        else if(deadline||cpu_deadline){c.raster_hook=r213_budget_step;c.raster_at=0;}
    }
    /* $16C8 calls $D49A before $B9A6 in the original frame.  A
     * displaced/interpolated pitch may differ from the snapshot's cached
     * gradient pitch. Rebuild the native tables in PRIVATE render RAM.
     * Keep raster-entry registers and trace hooks separate: the prepass
     * is not a wall/actor write, and the snapshot already holds those
     * registers at the raster boundary. Legacy reduced-module harnesses
     * lacking the full dispatcher retain their previous replay behavior. */
    if(module_dispatch&&rw(ram,0x0E1Au)!=rw(ram,0x0E1Eu)){
        ZTCpu prep={0};
        prep.ram=ram;prep.rom=c.rom;prep.rom_len=c.rom_len;
        prep.io_read=scratch_read;prep.io_write=scratch_write;
        prep.a[6]=0xFF8000u;prep.a[7]=0xFFEF00u;
        prep.step_limit=100000u;prep.irq_at=INT64_MAX;
        module_dispatch(&prep,0xD49Au,0);
        if(prep.fault||prep.a[7]!=0xFFEF04u||rw(ram,0x0E1Eu)!=rw(ram,0x0E1Au)){
            free(scratch);free(footprint);free(ram);return -2;
        }
    }
    PUSH32(&c, 0x16D4u);
    zt_r158_game_00B9A6(&c);
    /* Also check short async jobs that finish between periodic checkpoints. */
    if(!c.fault&&cpu_deadline&&r262_budget_expired(&trace))
        zt_cpu_fault(&c,c.last_pc,ZT_R213_SCRATCH_TIMEOUT);
    if(!c.fault){
        memcpy(raster, ram + 0x3926u, 10240);
        if(actor)for(unsigned i=0;i<10240u;i++)actor[i]=(uint8_t)((footprint[0x3926u+i]&2u)!=0u);
    }
    free(scratch);free(footprint);free(ram);
    if(diagnostics){diagnostics->scratch_steps=c.steps;diagnostics->scratch_fault_pc=c.fault_pc;diagnostics->scratch_fault_info=c.fault_info;}
    if(c.fault && walls)memset(walls,0,sizeof(*walls));
    return c.fault ? (c.fault_info==ZT_R213_SCRATCH_TIMEOUT?-3:-2) : 0;
}
int zt_r206_render_view_trace(const ZTR158Game *g,const ZTR158Pose *pose,
                             uint8_t raster[10240],uint8_t actor[10240],ZTR206WallTrace *walls){
    return r213_render_view_trace(g,pose,raster,actor,walls,0,0,NULL);
}
int zt_r205_render_view_trace(const ZTR158Game *g,const ZTR158Pose *pose,uint8_t raster[10240],uint8_t actor[10240]){
    return zt_r206_render_view_trace(g,pose,raster,actor,NULL);
}
int zt_r158_render_view_scratch(const ZTR158Game *g,const ZTR158Pose *pose,uint8_t raster[10240]){
    return zt_r205_render_view_trace(g,pose,raster,NULL);
}

static int r220_smooth_pose(const ZTR158Game *g, double vblank_phase, ZTR158Pose *out,int independent) {
    ZTR158Pose a, b;
    double span, t;
    if(!g || !out || g->head_valid < 2 || !zt_r164_in_gameplay(g)) return -1;
    const ZTR208RenderSnapshot *current=independent?zt_r220_source_snapshot(g):zt_r208_displayed_snapshot(g);
    if(g->capture_render){
        if(!current)return -1;
        b=(ZTR158Pose){current->pose[0],current->pose[1],current->pose[2],(int16_t)current->pose[3],current->serial};
        const ZTR208RenderSnapshot *prev=NULL;
        for(unsigned i=0;i<3;i++){
            const ZTR208RenderSnapshot *candidate=&g->render_snapshot[i];
            if(candidate->valid&&(!independent||candidate->cadence_generation==current->cadence_generation)&&candidate->serial<current->serial&&(independent||!current->visible||candidate->visible)&&(!prev||candidate->serial>prev->serial))prev=candidate;
        }
        if(!prev||current->vblank<=prev->vblank){*out=b;return 0;}
        a=(ZTR158Pose){prev->pose[0],prev->pose[1],prev->pose[2],(int16_t)prev->pose[3],prev->serial};
        /* Do not interpolate across level changes. */
        if(prev->ram[0x28fcu]!=current->ram[0x28fcu]){*out=b;return 0;}
        span=(double)(current->vblank-prev->vblank);
        /* Start interpolation when the completed raster actually becomes
         * visible, not at the end of the render that produced it. */
        /* Independent presentation may already be displaying this private
         * scene during upload. Switching to visible_vblank when DMA ends
         * would rewind the interpolation partway through its movement. */
        uint64_t start=(!independent&&current->visible)?current->visible_vblank:current->vblank;
        if(!independent&&current->visible&&prev->visible&&current->visible_vblank>prev->visible_vblank)
            span=(double)(current->visible_vblank-prev->visible_vblank);
        t=((double)(g->vblanks>=start?g->vblanks-start:0u)+vblank_phase)/span;
        if(zt_r158_pose_lerp(&a,&b,t,out))*out=b;
        return 0;
    }
    a.x = g->head_pose[0][0]; a.y = g->head_pose[0][1]; a.angle = g->head_pose[0][2]; a.vertical = (int16_t)g->head_pose[0][3];
    b.x = g->head_pose[1][0]; b.y = g->head_pose[1][1]; b.angle = g->head_pose[1][2]; b.vertical = (int16_t)g->head_pose[1][3];
    a.tick = b.tick = g->ticks;
    span = (double)(g->head_vblank[1] - g->head_vblank[0]);
    if(span <= 0.0) { *out = b; return 0; }
    /* previous -> current over one original pass, displayed one pass late
     * exactly like the AVP technique (never extrapolate past the original). */
    t = ((double)(g->vblanks - g->head_vblank[1]) + vblank_phase) / span;
    if(zt_r158_pose_lerp(&a, &b, t, out)) *out = b;
    return 0;
}
int zt_r158_smooth_pose(const ZTR158Game *g,double phase,ZTR158Pose *out){return r220_smooth_pose(g,phase,out,0);}
int zt_r220_smooth_pose(const ZTR158Game *g,double phase,ZTR158Pose *out){return r220_smooth_pose(g,phase,out,1);}
/* Only replace an already-present, uniquely recognized marker group in the
 * scratch SAT. Never add/delete/relink sprites or alter live hardware. */
static unsigned r210_sat_byte(const ZTNativeMenuVDP *v,unsigned base,unsigned i,unsigned j){
    return j<4u&&v->sat_cache_live?v->sat_cache[i][j]:v->vram[base+i*8u+j];
}
static unsigned r210_sat_word(const ZTNativeMenuVDP *v,unsigned base,unsigned i,unsigned j){
    return r210_sat_byte(v,base,i,j)*256u+r210_sat_byte(v,base,i,j+1u);
}
int zt_r210_map_marker_apply(const ZTR158Game *g,ZTNativeMenuVDP *v){
    if(!g||!v||!g->smooth_enabled||!g->map_valid||!g->marker_count||!g->cpu.rom||g->cpu.rom_len<0xeb5au||
       g->map_level!=g->ram[0x28fcu]||!zt_r209_map_layout(v)||(v->reg[12]&6u))return 0;
    unsigned base=(v->reg[5]&0x7eu)<<9u,idx=0,found=0,match[4]={0},visited[80]={0};
    if(g->marker_count!=1u&&g->marker_count!=4u)return 0;
    for(unsigned n=0;n<80u&&idx<80u&&!visited[idx];n++){
        visited[idx]=1;
        unsigned attr=r210_sat_word(v,base,idx,4),x=r210_sat_word(v,base,idx,6),y=r210_sat_word(v,base,idx,0);
        unsigned table=(g->map_marker_mode?0xe956u:0xeb4au),known=0;
        for(unsigned j=0;j<8;j++)if(attr==rw(g->cpu.rom,table+2u*j))known=1;
        if(known&&attr!=0xe34fu&&x>=230u&&x<=309u&&y>=262u&&y<=341u&&!(r210_sat_byte(v,base,idx,2)&15u)){
            unsigned group[4]={idx,0,0,0},cur=idx,ok=1;
            for(unsigned j=1;j<g->marker_count;j++){
                cur=r210_sat_byte(v,base,cur,3)&127u;
                if(!cur||cur>=80u||cur==idx||r210_sat_word(v,base,cur,4)!=0xe34fu||(r210_sat_byte(v,base,cur,2)&15u)){ok=0;break;}
                for(unsigned k=0;k<j;k++)if(group[k]==cur)ok=0;
                group[j]=cur;
            }
            unsigned next=ok?(r210_sat_byte(v,base,cur,3)&127u):0u;
            if(g->marker_count==1u&&next&&next<80u&&r210_sat_word(v,base,next,4)==0xe34fu)ok=0;
            if(ok){if(found++)return 0;memcpy(match,group,sizeof match);}
        }
        idx=r210_sat_byte(v,base,idx,3)&127u;if(!idx)break;
    }
    if(found!=1u)return 0;
    for(unsigned j=0;j<g->marker_count;j++){
        unsigned i=match[j],at=base+i*8u;
        for(unsigned k=0;k<3;k++){
            unsigned off=k==0?0:k==1?4:6,w=g->map_marker[j][k];
            v->vram[at+off]=(uint8_t)(w>>8);v->vram[at+off+1u]=(uint8_t)w;
        }
        if(v->sat_cache_live){v->sat_cache[i][0]=v->vram[at];v->sat_cache[i][1]=v->vram[at+1u];}
    }
    return 1;
}
static int r221_present_owned(const ZTR158Game *g, const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb, size_t stride,
                           unsigned width, unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette,uint64_t deadline,int transparent,uint8_t *under,ZTNativeMenuVDP *scenery) {
    if(cache){cache->used=0;cache->scratch_status=0;}
    if(!g || !rgb || (!!owner != !!palette)) return -1;
    int map=g->smooth_enabled&&g->map_valid;
    int dma=g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active;
    /* Only a completed asynchronous raster may replace the playfield on a
     * private VDP copy during DMA. Legacy/exact paths retain their guards. */
    int private_view=interp&&cache&&cache->valid&&cache->r220_independent&&
        cache->pose.x==interp->x&&cache->pose.y==interp->y&&
        cache->pose.angle==interp->angle&&cache->pose.vertical==interp->vertical&&
        (!trace_actors||cache->actor_valid)&&zt_r220_source_snapshot(g);
    int inventory=0;
#ifdef ZT_R311_CANDIDATE
    inventory=!dma&&g->r311_inventory_display>=1&&g->r311_inventory_display<=5&&zt_r164_in_gameplay(g);
#ifdef ZT_R312_CANDIDATE
    inventory=g->r311_inventory_display==3&&zt_r164_in_gameplay(g);
#endif
#endif
    if(((!interp&&!map) || (dma&&!private_view))&&!inventory){if(scenery)*scenery=g->vdp;return owner?(under?zt_r225_vdp_frame_owner(&g->vdp,rgb,owner,palette,under,stride,width,height):transparent?zt_r221_vdp_frame_owner(&g->vdp,rgb,owner,palette,stride,width,height):zt_r211_vdp_frame_owner(&g->vdp,rgb,owner,palette,stride,width,height)):zt_native_menu_vdp_frame(&g->vdp, rgb, stride, width, height);}
    {
        /* R494: the caller's independent displayed snapshot is already
         * writable scratch storage. Avoid a second allocation and full VDP
         * copy when it is supplied. Keep the legacy temporary for callers
         * without a snapshot (or explicitly aliasing the live VDP). */
        int reuse=scenery && scenery!=&g->vdp;
        ZTNativeMenuVDP *v = reuse?scenery:(ZTNativeMenuVDP *)malloc(sizeof *v);
        uint8_t raster[10240];
        int r;
        if(!v) return -1;
        *v = g->vdp;
        /* Only replace the view while the original is showing it: the
         * VBlank DMA source/destination is $FF3926 -> VRAM $0020. */
        if(interp && g->head_valid >= 2 && zt_r164_in_gameplay(g) &&
           (zt_r208_view_matches(g)||(cache&&cache->r220_independent&&zt_r220_source_snapshot(g)))){
            if(cache && cache->valid && (!trace_actors || cache->actor_valid) && (cache->r220_late || (cache->head_tick==(cache->r220_independent?zt_r220_source_key(g):zt_r208_view_key(g)) &&
               cache->texture_key==(cache->r220_independent?zt_r220_texture_key(g):zt_r209_visual_texture_key(g)))) &&
               cache->pose.x==interp->x && cache->pose.y==interp->y &&
               cache->pose.angle==interp->angle &&
               cache->pose.vertical==interp->vertical){
                memcpy(v->vram+0x20u,cache->raster,sizeof cache->raster);
                cache->used=1;cache->scratch_status=1;
            }else{
                uint64_t key=zt_r208_view_key(g),start=zt_r213_monotonic_ns();
                if(deadline && (start>=deadline || (cache && cache->failed_tick==key && g->vblanks<cache->retry_vblank))){
                    if(cache){cache->scratch_budget_skips++;cache->scratch_status=start>=deadline?-1:-4;}
                }else{
                    /* The trace writes directly into the cache; a failed
                     * attempt MUST invalidate old raster/trace provenance. */
                    if(cache){cache->valid=cache->actor_valid=0;cache->scratch_attempts++;cache->scratch_fault_pc=cache->scratch_fault_info=0;cache->scratch_steps=0;}
                    int result=r213_render_view_trace(g,interp,raster,
                                cache && trace_actors?cache->actor:NULL,
                                cache && trace_actors?&cache->walls:NULL,deadline,0,cache);
                    if(cache){
                        uint64_t duration=zt_r213_monotonic_ns()-start;
                        cache->scratch_status=result?result==-3?-3:-2:2;
                        cache->scratch_ns+=duration;
                        if(duration>cache->scratch_max_ns)cache->scratch_max_ns=duration;
                        if(result){cache->scratch_failures++;if(result==-3)cache->scratch_timeouts++;
                            cache->failed_tick=key;cache->retry_vblank=g->vblanks+4u;}
                    }
                    if(!result){
                        memcpy(v->vram+0x20u,raster,sizeof raster);
                        if(cache){
                            cache->head_tick=key;cache->texture_key=zt_r209_visual_texture_key(g);
                            cache->pose=*interp;memcpy(cache->raster,raster,sizeof raster);
                            cache->valid=1;cache->used=1;cache->actor_valid=!!trace_actors;
                            cache->retry_vblank=0;
                        }
                    }
                }
            }
        }
        if(map&&!dma&&zt_r209_map_apply(g,v))zt_r210_map_marker_apply(g,v);
#ifdef ZT_R311_CANDIDATE
        if(inventory){
            if(!zt_r304_hud_highlight(v,g->r311_inventory_display-1u)){
#ifdef ZT_R312_CANDIDATE
                (void)zt_r312_hud_tiles(v,g->cpu.rom,g->cpu.rom_len,g->r312_inventory_kind,g->r312_inventory_amount);
#endif
            }
        }
#endif
        r = owner?(under?zt_r225_vdp_frame_owner(v,rgb,owner,palette,under,stride,width,height):transparent?zt_r221_vdp_frame_owner(v,rgb,owner,palette,stride,width,height):zt_r211_vdp_frame_owner(v,rgb,owner,palette,stride,width,height)):zt_native_menu_vdp_frame(v, rgb, stride, width, height);
        if(!reuse){
            if(scenery)*scenery=*v;
            free(v);
        }
        return r;
    }
}

int zt_r213_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette,uint64_t deadline){
    return r221_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,owner,palette,deadline,0,NULL,NULL);
}
int zt_r221_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette){
    return r221_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,owner,palette,1u,1,NULL,NULL);
}

int zt_r225_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette,uint8_t *under){
    return r221_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,owner,palette,1u,1,under,NULL);
}

int zt_r212_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette){
    return zt_r213_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,owner,palette,0);
}
int zt_r205_present_cached(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors){
    return zt_r212_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,NULL,NULL);
}

int zt_r166_present_cached(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height){
    return zt_r205_present_cached(g,interp,cache,rgb,stride,width,height,0);
}

int zt_r158_present(const ZTR158Game *g,const ZTR158Pose *interp,
                    uint32_t *rgb,size_t stride,unsigned width,unsigned height){
    return zt_r166_present_cached(g,interp,NULL,rgb,stride,width,height);
}

/* R215: bounded asynchronous scratch renderer. Only immutable ROM data is
 * shared with gameplay; all mutable renderer inputs are private copies. */
typedef struct {
    uint64_t scene,texture,generation,issued;
    unsigned trace,smooth,level;
    ZTR158Pose pose;
} R215Key;
struct ZTR215Worker {
    pthread_t thread;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int stop,busy,ready,delivered,failed;
    ZTR158Game *input;
    ZTR166ViewCache *result;
    R215Key job,accepted,failed_key;
    uint64_t retry_vblank;
};
static int r215_scene_equal(const R215Key *a,const R215Key *b){
    return a->scene==b->scene&&a->texture==b->texture&&a->generation==b->generation&&
        a->trace==b->trace&&a->smooth==b->smooth&&a->level==b->level;
}
/* Late frames are complete raster results, not patches on a new scene.
 * Only keep a short presentation history within the same game/option context. */
static int r220_scene_usable(const R215Key *now,const R215Key *done,int late){
    if(!late)return r215_scene_equal(now,done);
    /* Same native scene does not imply the same camera: many interpolated
     * poses may be requested before the next original pass. Exact stationary
     * results can persist; changed poses obey the same bounded history. */
    if(r215_scene_equal(now,done)&&now->pose.x==done->pose.x&&now->pose.y==done->pose.y&&
       now->pose.angle==done->pose.angle&&now->pose.vertical==done->pose.vertical)return 1;
    if(now->generation!=done->generation || now->trace!=done->trace ||
       now->smooth!=done->smooth || now->level!=done->level || now->scene<done->scene ||
       now->issued<done->issued || now->issued-done->issued>6u)return 0;
    ZTR158Pose unused;
    return !zt_r158_pose_lerp(&done->pose,&now->pose,0.5,&unused);
}
static int r215_key_equal(const R215Key *a,const R215Key *b){
    return r215_scene_equal(a,b)&&a->pose.x==b->pose.x&&a->pose.y==b->pose.y&&
        a->pose.angle==b->pose.angle&&a->pose.vertical==b->pose.vertical;
}
static void r215_copy_input(ZTR158Game *dst,const ZTR158Game *g,const ZTR208RenderSnapshot *s){
    dst->cpu.rom=g->cpu.rom;dst->cpu.rom_len=g->cpu.rom_len;
    dst->capture_render=g->capture_render;dst->render_slot=0;
    dst->render_snapshot[0].valid=0;
    if(s)dst->render_snapshot[0]=*s;
    else memcpy(dst->head_ram,g->head_ram,sizeof dst->head_ram);
    memcpy(dst->vdp.vram+0x20u,s?s->raster:g->vdp.vram+0x20u,10240u);
    dst->head_valid=g->head_valid;dst->ticks=g->ticks;dst->vblanks=g->vblanks;
    dst->head_seen_vblank=g->head_seen_vblank;
    dst->smooth_enabled=g->smooth_enabled;dst->cadence_armed=g->cadence_armed;
    dst->texture_failed=g->texture_failed;dst->texture_busy=g->texture_busy;
    dst->cadence_generation=g->cadence_generation;dst->cadence_level=g->cadence_level;
    dst->ram[0x28fcu]=g->ram[0x28fcu];dst->texture_next=g->texture_next;
    dst->texture_ticks=g->texture_ticks;
}
static void *r215_worker_main(void *arg){
    ZTR215Worker *w=arg;
    pthread_mutex_lock(&w->lock);
    while(!w->stop){
        while(!w->busy&&!w->stop)pthread_cond_wait(&w->cond,&w->lock);
        if(w->stop)break;
        R215Key key=w->job;
        pthread_mutex_unlock(&w->lock);
        ZTR166ViewCache *c=w->result;
        memset(c,0,sizeof *c);c->scratch_attempts=1;
        uint64_t start=zt_r213_monotonic_ns();
        uint64_t cpu_start=r262_thread_ns();
        uint64_t budget=key.trace?UINT64_C(50000000):UINT64_C(25000000);
        int rc=r213_render_view_trace(w->input,&key.pose,c->raster,
                key.trace?c->actor:NULL,key.trace?&c->walls:NULL,
                start+(cpu_start?UINT64_C(100000000):budget),
                cpu_start?cpu_start+budget:0,c);
        c->scratch_ns=c->scratch_max_ns=zt_r213_monotonic_ns()-start;
        c->scratch_status=rc?(rc==-3?-3:-2):2;
        c->scratch_failures=!!rc;c->scratch_timeouts=rc==-3;
        c->valid=!rc;c->actor_valid=!rc&&key.trace;
        c->head_tick=key.scene;c->texture_key=key.texture;c->pose=key.pose;c->r220_origin=key.issued;
        pthread_mutex_lock(&w->lock);
        w->ready=1;w->busy=0;
    }
    pthread_mutex_unlock(&w->lock);return NULL;
}
ZTR215Worker *zt_r215_worker_create(void){
    ZTR215Worker *w=calloc(1,sizeof *w);if(!w)return NULL;
    w->input=calloc(1,sizeof *w->input);w->result=calloc(1,sizeof *w->result);
    if(!w->input||!w->result)goto fail;
    if(pthread_mutex_init(&w->lock,NULL))goto fail;
    if(pthread_cond_init(&w->cond,NULL)){pthread_mutex_destroy(&w->lock);goto fail;}
    if(ZT_WORKER_CREATE(&w->thread,NULL,r215_worker_main,w,ZT_CRASH_RENDER)){
        pthread_cond_destroy(&w->cond);pthread_mutex_destroy(&w->lock);goto fail;
    }
    return w;
fail:
    free(w->input);free(w->result);free(w);return NULL;
}
void zt_r215_worker_destroy(ZTR215Worker *w){
    if(!w)return;
    pthread_mutex_lock(&w->lock);w->stop=1;pthread_cond_signal(&w->cond);pthread_mutex_unlock(&w->lock);
    pthread_join(w->thread,NULL);pthread_cond_destroy(&w->cond);pthread_mutex_destroy(&w->lock);
    free(w->input);free(w->result);free(w);
}
/* GUI only, while gameplay is parked. At most one outstanding job, no
 * queue, no wait. Reuse an accepted pose only within the same scene key. */
static int r220_worker_poll(ZTR215Worker *w,const ZTR158Game *g,const ZTR158Pose *pose,
                       int trace,ZTR166ViewCache *c,int late){
    if(c){c->r220_late=0;c->r220_independent=0;}
    if(!w||!g||!pose||!c||g->head_valid<2||!zt_r164_in_gameplay(g))return 0;
    const ZTR208RenderSnapshot *s=late?zt_r220_source_snapshot(g):zt_r208_displayed_snapshot(g);
    if(late&&g->capture_render){if(!s)return 0;}
    else if(!zt_r208_view_matches(g))return 0;
    R215Key key={s?s->serial:zt_r208_view_key(g),r209_texture_steps(g,s),g->cadence_generation,g->vblanks,
                !!trace,g->smooth_enabled,g->ram[0x28fcu],*pose};
    if(!pthread_mutex_trylock(&w->lock)){
        if(w->ready){
            ZTR166ViewCache *r=w->result;
            uint64_t attempts=c->scratch_attempts+r->scratch_attempts,failures=c->scratch_failures+r->scratch_failures;
            uint64_t timeouts=c->scratch_timeouts+r->scratch_timeouts,ns=c->scratch_ns+r->scratch_ns;
            uint64_t max=c->scratch_max_ns>r->scratch_max_ns?c->scratch_max_ns:r->scratch_max_ns;
            uint64_t skips=c->scratch_budget_skips;
            if(r220_scene_usable(&key,&w->job,late)){
                if(r->valid){*c=*r;w->accepted=w->job;w->delivered=1;w->failed=0;}
                else{w->failed=1;w->failed_key=w->job;w->retry_vblank=g->vblanks+4u;
                     c->scratch_fault_pc=r->scratch_fault_pc;c->scratch_fault_info=r->scratch_fault_info;c->scratch_steps=r->scratch_steps;}
            }
            c->scratch_attempts=attempts;c->scratch_failures=failures;c->scratch_timeouts=timeouts;
            c->scratch_ns=ns;c->scratch_max_ns=max;c->scratch_budget_skips=skips;w->ready=0;
        }
        if(!w->busy&&!(w->delivered&&c->valid&&r215_key_equal(&key,&w->accepted))&&
           !(w->failed&&r215_scene_equal(&key,&w->failed_key)&&g->vblanks<w->retry_vblank)){
            r215_copy_input(w->input,g,s);w->job=key;w->busy=1;pthread_cond_signal(&w->cond);
        }
        pthread_mutex_unlock(&w->lock);
    }
    int usable=w->delivered&&c->valid&&r220_scene_usable(&key,&w->accepted,late);
    if(usable){
        /* An exactly revalidated stationary pose is current, not aged.
         * Start the bounded handoff interval at its last exact match so
         * beginning to move need not discard the last completed frame. */
        if(late&&r215_key_equal(&key,&w->accepted)){
            w->accepted.issued=key.issued;c->r220_origin=key.issued;
        }
        c->r220_late=!r215_scene_equal(&key,&w->accepted);c->r220_independent=late&&s!=NULL;
    }
    return usable;
}
int zt_r215_worker_poll(ZTR215Worker *w,const ZTR158Game *g,const ZTR158Pose *pose,
                       int trace,ZTR166ViewCache *c){return r220_worker_poll(w,g,pose,trace,c,0);}
int zt_r220_worker_poll(ZTR215Worker *w,const ZTR158Game *g,const ZTR158Pose *pose,
                       int trace,ZTR166ViewCache *c){return r220_worker_poll(w,g,pose,trace,c,1);}

int zt_r286_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,unsigned width,unsigned height,int trace_actors,uint16_t *owner,uint8_t *palette,uint8_t *under,ZTNativeMenuVDP *scenery){
    return r221_present_owned(g,interp,cache,rgb,stride,width,height,trace_actors,owner,palette,1u,1,under,scenery);
}
