/* Actual unchanged full generated actor scaler, with synthetic ROM data tables.
 * No retail assets or game logic changes. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00EDA0(ZTCpu *c);
static uint8_t rom[2097152],raster[10240],actor[10240],protect[10240],cram[128];
static ZTR206WallTrace trace;
static uint32_t raw[320*224];static uint16_t owner[320*224];
static int mode;
static unsigned off(unsigned x,unsigned y){return 80u*(x&~3u)+(x&3u)+4u*y;}
static void word(uint8_t *r,unsigned at,unsigned v){r[at]=(uint8_t)(v>>8);r[at+1]=(uint8_t)v;}
static void lng(uint8_t *r,unsigned at,unsigned v){word(r,at,v>>16);word(r,at+2,v);}
int zt_r164_in_gameplay(const ZTR158Game *g){return g&&g->head_valid>=2;}
/* Link-only stubs: these hooks are not reached by isolated EDA0. */
void zt_r160_apply_motion(ZTCpu *c){(void)c;abort();}
void zt_r164_loop_head(ZTCpu *c){(void)c;abort();}
void zt_r165_clear_hit_knockback(ZTCpu *c){(void)c;abort();}
void zt_r165_restore_health_after_hit(ZTCpu *c){(void)c;abort();}
void zt_r165_skip_damage_when_invincible(ZTCpu *c){(void)c;abort();}
#ifdef R243_ADAPTED_FIXTURE
/* Unreachable host adapter callbacks: this fixture calls only EDA0. */
void zt_r208_render_begin(ZTCpu *c){(void)c;abort();}
void zt_r208_render_end(ZTCpu *c){(void)c;abort();}
int zt_r208_skip_actor(ZTCpu *c){(void)c;abort();}
void zt_r208_actor_call(ZTCpu *c,void (*f)(ZTCpu *),uint32_t r){(void)c;(void)f;(void)r;abort();}
void zt_r208_texture_call(ZTCpu *c,void (*f)(ZTCpu *),uint32_t r){(void)c;(void)f;(void)r;abort();}
int zt_r245_noclip_move(ZTCpu *c){(void)c;abort();}
void zt_r231_boot_intro_call(ZTCpu *c,void (*f)(ZTCpu *),uint32_t r){(void)c;(void)f;(void)r;abort();}
#endif
static void draw(ZTCpu *c,int x,int y,unsigned w,unsigned h,unsigned art,unsigned depth,int flip){
    c->d[0]=h;c->d[1]=(uint32_t)x;c->d[2]=(uint32_t)y;c->d[4]=w;c->a[1]=art;
    WR16(c,0xff1094u,depth);WR32(c,0xff1096u,0xed50u);WR16(c,0xff1088u,(unsigned)flip);
    PUSH32(c,0x16d4u);f_00EDA0(c);
}
void zt_r158_game_00B9A6(ZTCpu *c){
    for(unsigned i=0;i<10240u;i++)WR8(c,0xff3926u+i,0x44u);
    WR16(c,0xff6126u+2u*52u,200);
    draw(c,50,12,16,8,0x30000,100,0);
    if(c->fault)return;
    if(mode==1||mode==4||mode==5){draw(c,51,12,16,8,0x30200,300,1);
        if(mode>=4&&!c->fault)draw(c,51,12,16,8,mode==4?0x30200:0x30000,300,1);
        return;}
    if(mode==2){draw(c,70,-8,16,96,0x30000,400,0);return;}
    if(mode==3){draw(c,-2,-2,8,8,0x30000,400,0);return;}
}
static uint32_t color(unsigned i){unsigned w=(unsigned)cram[i*2u]*256u+cram[i*2u+1u];return 0xff000000u|(((w>>1)&7u)*255u/7u)<<16|(((w>>5)&7u)*255u/7u)<<8|(((w>>9)&7u)*255u/7u);}
int main(void){
    ZTR158Game *g=calloc(1,sizeof(*g));assert(g);ZTR158Pose pose={0};
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    lng(rom,0xed50u,0x21000);lng(rom,0xf6e8u+8*4u,0x20000);
    lng(rom,0xf142u+8*4u,0xf676u);
    lng(rom,0xf142u+6*4u,0xf6e6u-6u*14u);
    for(unsigned i=0;i<8;i++)word(rom,0x104d6u+8u*32u+2u*i,64);
    for(unsigned i=0;i<8;i++)rom[0x20000u+i]=(uint8_t)(4u*i);
    for(unsigned i=0;i<256;i++){rom[0x21000u+i]=(uint8_t)i;rom[0x21c00u+i]=(uint8_t)((i<<4)|(i>>4));}
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++){
        unsigned n=(x+y)%6u+1u;rom[0x30000u+x*32u+y]=(uint8_t)((n<<4)|((n%6u)+1u));
        rom[0x30200u+x*32u+y]=(x==14u||x==13u)?0:(uint8_t)(0x70u+n);
    }
    for(unsigned i=0;i<64;i++)word(cram,i*2u,((i&7u)<<1)|(((i>>3)&7u)<<5));
    int r=zt_r206_render_view_trace(g,&pose,raster,actor,&trace);
    printf("ordinary actor result=%d actors=%u stores=%u\n",r,trace.actor_count,trace.actor_stores);
    assert(!r&&trace.actor_count==1&&trace.actor_stores==120);
    assert(trace.actors[0].art==0x30000u&&trace.actors[0].w==16&&trace.actors[0].h==8&&trace.actors[0].depth==100);
    unsigned count=0;
    for(unsigned x=50;x<66;x++)for(unsigned y=0;y<80;y++){
        unsigned at=off(x,y);const ZTR207ActorSample *s=&trace.sample[at];
        if(x==52u)assert(!s->id&&!actor[at]);
        if(s->id){assert(actor[at]&&s->id==1&&s->source/32u==x-50u&&s->value==raster[at]);assert(s->under_valid&&s->under==0x44u);count++;}
    }
    assert(count==120);
    /* R246: a real skipped zero read is an anchor, not an actor write. */
    unsigned hole=off(50,13),hs=trace.sample[hole].source;
    assert(trace.sample[hole].id==1&&hs<512u);
    uint8_t oldart=rom[0x30000u+hs];rom[0x30000u+hs]=0;
    assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    assert(!trace.sample[hole].id&&!actor[hole]&&raster[hole]==0x44u);
    assert(trace.transparent[hole].id==1&&trace.transparent[hole].source==hs&&
           trace.transparent[hole].shade==0x21000u&&trace.transparent[hole].value==0x44u);
    for(unsigned y=0;y<80;y++)assert(!trace.transparent[off(52,y)].id);
    rom[0x30000u+hs]=oldart;
    assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    assert(trace.actor_stores==120&&!trace.transparent[hole].id);
    puts("PASS R246 actual zero-source skip captured without raster write; depth-rejected column excluded");
    static ZTR207ActorSample earlier_samples[10240];
    memcpy(earlier_samples,trace.sample,sizeof earlier_samples);
    uint8_t earlier[10240], earlier_actor[10240];
    memcpy(earlier,raster,sizeof earlier);memcpy(earlier_actor,actor,sizeof earlier_actor);
    mode=1;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    assert(trace.actor_count==2&&trace.actors[1].flip&&trace.actors[1].depth==300);
    unsigned near=0,far=0,overlap=0,skipped_overlap=0;
    for(unsigned i=0;i<10240;i++){
        const ZTR207ActorSample *s=&trace.sample[i];
        if(s->id==1){far++;
            if(trace.transparent[i].id){const ZTR207ActorSample *z=&trace.transparent[i];
                assert(z->id==2&&z->value==earlier[i]&&raster[i]==earlier[i]&&actor[i]);
                assert(!rom[trace.actors[z->id-1u].art+z->source]);skipped_overlap++;
            }
        }
        if(s->id==2){near++;if(earlier_actor[i]){assert(s->under_valid==2u&&s->under==earlier[i]);
            const ZTR207ActorSample *p=&trace.prior[i],*e=&earlier_samples[i];
            assert(p->id==e->id&&p->source==e->source&&p->shade==e->shade&&p->value==e->value&&p->under==e->under&&p->under_valid==e->under_valid);overlap++;}else assert(s->under_valid==1u);assert(s->shade==0x21c00u&&s->value==raster[i]);}
    }
    printf("R244 verified previous actor source metadata bytes=%u; overlap far=%u near=%u\n",overlap,far,near);assert(far&&near&&overlap);
    printf("PASS R247 skipped front actor over %u verified earlier opaque bytes\n",skipped_overlap);assert(skipped_overlap>0);
    mode=4;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    assert(trace.actor_count==3);unsigned two_skips=0;
    for(unsigned i=0;i<10240;i++)if(trace.transparent_prior[i].id){
        const ZTR207ActorSample *p=&trace.transparent_prior[i],*z=&trace.transparent[i];
        assert(p->id==2&&z->id==3&&p->value==z->value&&z->value==raster[i]);
        assert(!rom[trace.actors[p->id-1u].art+p->source]);two_skips++;
    }
    assert(two_skips);printf("PASS R249 original scaler retained %u double-skipped bytes\n",two_skips);
    mode=5;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    unsigned deep_count=0;
    for(unsigned i=0;i<10240;i++)if(trace.sample[i].id==3){
        assert(!trace.transparent_prior[i].id&&!trace.transparent[i].id);
        const ZTR207ActorSample *p=&trace.prior[i],*d=&trace.prior_deep[i];
        if(p->id==2&&p->under_valid==2u){
            assert(d->id==1&&d->value==p->under&&d->source==earlier_samples[i].source&&d->value==earlier_samples[i].value);
            deep_count++;
        }else assert(!d->id);
    }
    assert(deep_count);printf("PASS R259 original scaler retained %u third opaque records\n",deep_count);
    mode=1;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    memset(owner,0xff,sizeof owner);
    unsigned protected_off=0;
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned at=off(x/2u,y);if(!trace.sample[at].id)continue;
        unsigned src=(53u+y)*320u+32u+x;
        owner[src]=(uint16_t)at;raw[src]=color((x&1u)?raster[at]&15u:raster[at]>>4);
        if(!protected_off)protected_off=at;
    }
    protect[protected_off]=3; /* live raster mismatch */
    unsigned foreign=0;
    for(unsigned i=0;i<320u*224u;i++)if(owner[i]<10240u&&owner[i]!=protected_off){foreign=i;break;}
    assert(foreign);owner[foreign]=UINT16_MAX; /* same-color VDP foreground */
    unsigned x0,y0,w,h,changed;assert(!zt_r205_window_rect(913,639,&x0,&y0,&w,&h));
    uint32_t *out=calloc((size_t)w*h,4);assert(out);
    assert(!zt_r207_actor_overlay(&trace,raster,rom,sizeof rom,cram,raw,owner,protect,913,639,out,(size_t)w*h,w,&changed));
    printf("independent actor changed samples=%u\n",changed);assert(changed>100);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned ox=(x+x0)*320/913-32,oy=(y+y0)*224/639-53,at=off(ox/2u,oy);
        unsigned src=(53+oy)*320+32+ox;
        if(!trace.sample[at].id||at==protected_off||owner[src]!=at)assert(!out[(size_t)y*w+x]);
    }
    /* R211: exact palette selection with duplicate RGB across banks. */
    static uint8_t palette[320*224];memset(palette,0xff,sizeof palette);
    for(unsigned i=0;i<320u*224u;i++)if(owner[i]<10240u){
        unsigned old=((i%320u-32u)&1u)?raster[owner[i]]&15u:raster[owner[i]]>>4;
        palette[i]=(uint8_t)(16u+old);
    }
    /* Duplicate bank 0 in banks 1 and 2; bank 1 must yield the same samples. */
    memcpy(cram+32,cram,32);memcpy(cram+64,cram,32);
    memset(out,0,(size_t)w*h*4);
    assert(!zt_r211_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,913,639,32,53,out,(size_t)w*h,w,&changed));
    assert(changed>100);printf("PASS R211 exact actor palette (%u changed)\n",changed);
    free(out);
    mode=2;r=zt_r206_render_view_trace(g,&pose,raster,actor,&trace);
#ifdef R207_REDUCED
    assert(r==-2);free(g);puts("PASS R207 baseline reproduction: reduced view dispatcher faults on original large actor");return 0;
#endif
    assert(!r);
    printf("large actor stores=%u actors=%u\n",trace.actor_stores,trace.actor_count);
    assert(trace.actor_count==2&&trace.actors[1].h==96);
    unsigned large=0;
    for(unsigned i=0;i<10240;i++)if(trace.sample[i].id==2){large++;assert(trace.sample[i].value==raster[i]);}
    assert(large>1000);
    uint8_t plain[10240];assert(!zt_r158_render_view_scratch(g,&pose,plain));assert(!memcmp(plain,raster,sizeof plain));
    mode=3;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    unsigned small=0;
    for(unsigned x=0;x<128;x++)for(unsigned y=0;y<80;y++){
        const ZTR207ActorSample *s=&trace.sample[off(x,y)];
        if(s->id!=2)continue;
        assert(x<6u&&y<=6u&&s->source/32u==4u+2u*x&&s->value==raster[off(x,y)]);small++;
    }
    printf("small clipped actor stores=%u\n",small);assert(small==36);
    for(unsigned i=0;i<10240;i++)assert(!g->head_ram[0x3926u+i]);
    free(g);puts("PASS R207 original EDA0 normal/large actors, wall depth rejection, mirrored overlap and independent host sampling");return 0;
}
