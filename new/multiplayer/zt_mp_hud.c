#include "zt_mp_hud.h"
#include "zt_mp_gameplay.h"
#include "vdp_command_queue_r40.h"
#include "../../inventory_re12/zt_inventory_hud_r304.h"
#include "../../src/native_automap_smooth_r352.h"
#include "../../src/native_level_status_r153.h"
#include "../../src/native_dedither_world_r298.h"
#include "../../src/native_world_hd_r281.h"
#include "../../src/native_destripe_r265.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
extern void f_00D98E(ZTCpu *), f_0108D6(ZTCpu *);
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static uint32_t rd(ZTCpu*c,uint32_t a,unsigned n){
    if(a==0xc00000u&&n==2)return zt_native_menu_vdp_data_read(c->user);
    FAULT(c,c->last_pc,a);return 0;
}
static void wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
    if(n!=2){FAULT(c,c->last_pc,a);return;}
    if(a==0xc00004u||a==0xc00006u)zt_native_menu_vdp_control(c->user,(uint16_t)v);
    else if(a==0xc00000u||a==0xc00002u)zt_native_menu_vdp_data_write(c->user,(uint16_t)v);
    else FAULT(c,c->last_pc,a);
}
/* Native frame tail $16F2..$1722. The private render RAM has its own
 * SAT and DMA queue; never enqueue on a live participant or shared world. */
static uint16_t sat_read16(void *ctx,uint32_t a){return (uint16_t)word(ctx,a&65535u);}
static uint32_t sat_read32(void *ctx,uint32_t a){return (uint32_t)sat_read16(ctx,a)<<16|sat_read16(ctx,a+2);}
static void sat_write16(void *ctx,uint32_t a,uint16_t v){put(ctx,a&65535u,v);}
static void sat_write32(void *ctx,uint32_t a,uint32_t v){lng(ctx,a&65535u,v);}
int zt_mp_sat_finish(uint8_t *ram,unsigned count){
    if(!ram||count>80||sat_read32(ram,0xff003e)!=0xff0044u+8*count)return 0;
    unsigned q=sat_read32(ram,0xff0036);
    if(q<0xff0544u||q>0xff7feeu||(q&1u))return 0;
    if(count)ram[0x44+8*count-5]=0;
    else{memset(ram+0x44,0,8);count=1;}
    ZTBus bus={.context=ram,.read16=sat_read16,.read32=sat_read32,.write16=sat_write16,.write32=sat_write32};
    if(zt_vdp_command_enqueue_r40(&bus,(uint16_t)(count*4),0xff0044u,0xb800u))return 0;
    sat_write32(ram,q+14,0xffffffffu);
    return 1;
}
/* Native gameplay uses H40 SAT at $B800. Apply the exact queued transfer
 * using the shared untimed VDP DMA model; retain the legacy direct upload
 * for non-native synthetic/diagnostic layouts. This is not VBlank timing. */
int zt_mp_sat_transfer(ZTNativeMenuVDP *v,const uint8_t *sat,unsigned count){
    if(!v||count>80||(count&&!sat))return 0;
    unsigned base=(v->reg[5]&0x7eu)*512u,n=count?count:1;
    if(base>65536u-640u)return 0;
    if(base!=0xb800u||!(v->reg[12]&1u)){
        if(count)memmove(v->vram+base,sat,8*count);else memset(v->vram+base,0,8);
        v->vram[base+8*n-5]=0;v->sat_cache_live=0;return 1;
    }
    if(v->fifo_timed||v->fifo_count||v->dma_68k_active||v->dma_fill_active||v->dma_copy_active)return 0;
    uint8_t *ram=calloc(1,65536);if(!ram)return 0;
    lng(ram,0x36,0xff0544u);lng(ram,0x3e,0xff0044u+8*count);
    if(count)memcpy(ram+0x44,sat,count*8);
    if(!zt_mp_sat_finish(ram,count)){free(ram);return 0;}
    unsigned old=v->reg[1];v->pending=0;
    zt_native_menu_vdp_control(v,0x8174u);
    for(unsigned i=0;i<7;i++)zt_native_menu_vdp_control(v,(uint16_t)word(ram,0x544+2*i));
    int ok=v->dma_68k_pending&&!zt_native_menu_vdp_dma_68k(v,sat_read16,ram);
    zt_native_menu_vdp_write32(v,0xc00004u,0x00000020u);
    zt_native_menu_vdp_control(v,(uint16_t)(0x8100u|old));
    free(ram);return ok;
}
/* The native $B910 floor selection sets the grid and three floor-sign
 * metatextures before $1D46 selects the environment. Reuse the recovered
 * R153 translation on private render RAM; never change shared texture RAM. */
static uint8_t floor_read8(void *r,uint32_t a){return ((uint8_t*)r)[a&65535u];}
static void floor_write16(void *r,uint32_t a,uint16_t v){put(r,a&65535u,v);}
static void floor_write32(void *r,uint32_t a,uint32_t v){lng(r,a&65535u,v);}
static void environment_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
    if(n==4&&a==0xc00004u){wr(c,a,v>>16,2);wr(c,a,v&65535u,2);}else wr(c,a,v,n);
}
int zt_mp_view_environment(uint8_t*r,const uint8_t*rom,size_t len,ZTNativeMenuVDP*v,unsigned floor,int pitch){
    if(!r||!rom||len!=2097152||!v||floor>=16||!module_dispatch)return 0;
    uint8_t env;
    ZTBus bus={.context=r,.read8=floor_read8,.write16=floor_write16,.write32=floor_write32};
    if(zt_native_level_digits_b910_r153(rom,len,&bus,(uint16_t)floor,&env))return 0;
    if(env>4)env=0;
    put(r,2,0);put(r,0xe1a,(unsigned)pitch);
    /* Force the original environment setup to run even when a template
     * happens to carry the same selector with different equipment state. */
    put(r,0xeb2,65535);
    ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=100000;c.user=v;c.io_read=rd;c.io_write=environment_write;c.d[0]=env;
    module_dispatch(&c,0x1d46,0);
    return !c.fault&&c.a[7]==0xffef04&&word(r,0xeb2)==env;
}
static int valid(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m){
    if(!g||!w||!w->ram||!m||!m->ram||g->state!=ZT_R158_AT_VBLANK||!g->head_valid||!g->cpu.rom||g->cpu.rom_len!=2097152)return 0;
    const uint8_t*r=m->ram;unsigned l=r[0x28fc],f=r[0x1029];
    if(l>=48||f>=16||l!=w->ram[0x28fc]||l!=g->head_ram[0x28fc]||word(r,0x1030)!=word(g->head_ram,0x1030)||word(r,0xdec)>=8192||word(r,0xdee)>=8192||word(r,0xe04)>=512)return 0;
    const ZTNativeMenuVDP*v=&g->vdp;
    if(!zt_r209_map_layout(v)||v->reg[15]!=2||v->dma_68k_active||v->dma_fill_active||v->dma_copy_active||v->fifo_count||(v->reg[12]&15u)!=1u)return 0;
    unsigned seen=0;for(unsigned i=0;i<5;i++){unsigned a=r[0x104a+i];if(a>=5||(seen&(1u<<a))||word(r,0x1036+4*i)>14)return 0;seen|=1u<<a;}
    return 1;
}
/* The native map stage runs with the displaced camera heading still live.
 * Reconstruct that same vector from the interpolated visual pose, not the
 * current committed player's direction. Never change the gameplay RAM. */
static void map_visual_pose(uint8_t *r,const uint8_t *rom,const ZTR158Pose *pose){
    put(r,0xdec,pose->x);put(r,0xdee,pose->y);put(r,0xe04,pose->angle);
    put(r,0xe00,word(rom,0x8124+4u*pose->angle));put(r,0xe02,word(rom,0x8126+4u*pose->angle));
}
static int hud_vdp_tick(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,const ZtMpWeaponEvent*e,ZTNativeMenuVDP*out,const ZTR158Pose*visual){
    if(!out||!valid(g,w,m))return 0;
    ZTNativeMenuVDP *v=malloc(sizeof *v);uint8_t *r=malloc(65536);if(!v||!r){free(v);free(r);return 0;}
    *v=g->vdp;memcpy(r,m->ram,65536);v->fifo_timed=0;v->pending=0;v->read_pending=v->read_valid=0;
    memcpy(r+0x7bc6,w->ram+0x7bc6,0x110+16*1024);lng(r,0x1024,0xff7cd6u+1024u*r[0x1029]);put(r,0xeb6,phase);
    if(visual)map_visual_pose(r,g->cpu.rom,visual);
    unsigned ok=0;uint16_t k[5],q[5],map[100],marker[4][3];for(unsigned i=0;i<5;i++){k[i]=(uint16_t)word(r,0x1036+4*i);q[i]=(uint16_t)word(r,0x1038+4*i);}
    if(zt_r312_hud_tiles(v,g->cpu.rom,g->cpu.rom_len,k,q)||zt_r304_hud_highlight(v,2)||zt_r209_map_tiles(r,g->cpu.rom,g->cpu.rom_len,map))goto done;
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)put(v->vram,0xc89a+128*y+2*x,map[y*10+x]);
    int markers=zt_r210_map_marker(r,g->cpu.rom,g->cpu.rom_len,phase,marker);if(markers!=1&&markers!=4)goto done;
    put(r,0x0002,0);if(!m->alive)put(r,0xde4,0);
    ZTCpu c={0};c.ram=r;c.rom=g->cpu.rom;c.rom_len=g->cpu.rom_len;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=20000;c.user=v;c.io_read=rd;c.io_write=wr;
    f_00D98E(&c);if(c.fault||c.a[7]!=0xfff000)goto done;
    /* The private VDP starts from the saved template each frame. Draw the
     * authoritative shared count with the original $1E00E tile routine. */
    if(module_dispatch){
        unsigned remaining=word(w->ram,0x272e);if(remaining>99)goto done;
        c.a[7]=0xffeffc;c.d[6]=remaining;c.io_write=environment_write;
        module_dispatch(&c,0x1e00e,0);c.io_write=wr;
        if(c.fault||c.a[7]!=0xfff000)goto done;
    }
    /* Use the native descriptors from the committed tick. Before the first
     * tick (or in the standalone HUD diagnostic), preview on private RAM. */
    unsigned count,base=(v->reg[5]&0x7eu)*512u;
    if(e&&e->inventory_valid){
        if(e->inventory_count>5)goto done;
        count=e->inventory_count;memcpy(r+0xe000,e->inventory_sat,count*8);
    }else{
        put(r,0x42,1);c.a[7]=0xffeffc;c.a[2]=0xffe000;f_0108D6(&c);
        if(c.fault||c.a[7]!=0xfff000||c.a[2]<0xffe000||c.a[2]>0xffe028||(c.a[2]-0xffe000)%8)goto done;
        count=(c.a[2]-0xffe000)/8;
    }
    /* Drop the saved player's stale sprite chain. Add only verified native
     * inventory and player-marker descriptors; no fabricated weapon art. */
    if(base>65536u-80u*8u)goto done;
    uint8_t sat[80*8]={0};
    /* Original $E816 marker stage precedes $ECE2. Rebase SAT links. */
    for(int i=0;i<markers;i++){unsigned a=8*(unsigned)i;put(sat,a,marker[i][0]);put(sat,a+4,marker[i][1]);put(sat,a+6,marker[i][2]);}
    memcpy(sat+8*(unsigned)markers,r+0xe000,count*8);
    count+=(unsigned)markers;
    if(e&&e->boundary_valid){memcpy(sat+8*count,e->boundary_sat,32);count+=4;}
    for(unsigned i=0;i<count;i++)sat[8*i+3]=(uint8_t)(i+1);
    if(!zt_mp_sat_transfer(v,sat,count))goto done;
    *out=*v;ok=1;
done:free(r);free(v);return (int)ok;
}
int zt_mp_hud_vdp(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,ZTNativeMenuVDP*out){
    return hud_vdp_tick(g,w,m,phase,NULL,out,NULL);
}
int zt_mp_hud_weapon_apply(ZTNativeMenuVDP*v,const uint8_t*rom,size_t len,const ZtMpWeaponEvent*e){
    if(!v||!rom||len!=2097152||!e||e->sprite_count>8||e->tail_count>48)return 0;
    unsigned total=e->sprite_count+e->tail_count;
    if(!total)return 1;
    unsigned src=0;
    if(e->sprite_count){
        unsigned k=e->sprite_kind;if(k>14||rom[0x11c1c+k]!=k)return 0;
        unsigned o=0x11c98+4*k;src=word(rom,o)*65536u+word(rom,o+2);
        if(k==0){src=e->sprite_source;if(src!=0x16c038&&src!=0x16c2b8)return 0;}
        if(src>len-672)return 0;
    }
    unsigned base=(v->reg[5]&0x7e)*512u,last=0;
    if(base>65536u-640u)return 0;
    for(;last<80;last++){unsigned link=v->vram[base+8*last+3]&127u;if(!link)break;if(link!=last+1)return 0;}
    if(last+1+total>80)return 0;
    unsigned active_art=0;
    for(unsigned i=0;i<total;i++){
        const uint8_t*s=i<e->sprite_count?e->sprite_sat[i]:e->tail_sat[i-e->sprite_count];
        unsigned tile=word(s,4)&0x7ffu,sz=s[2]&15u,tiles=(1+(sz>>2))*(1+(sz&3));
        /* The native laser-aimed gun emits an additional one-tile
         * $A354..$A358 aim dot from the existing HUD tile bank. The original
         * $1266E..$12682 caps the depth index at 4. This is not part of the
         * $A000 weapon DMA. Preserve the exact SAT attribute and tile art. */
        unsigned laser_dot=i<e->sprite_count&&e->sprite_kind==10&&word(s,4)>=0xa354u&&word(s,4)<=0xa358u&&sz==0;
        if(i<e->sprite_count?(!laser_dot&&(tile<0x500||tile+tiles>0x515)):(tile<0x515||tile+tiles>0x573))return 0;
        if(i>=e->sprite_count&&tile+tiles>0x545)active_art=1;
    }
    if(e->sprite_count)memcpy(v->vram+0xa000,rom+src,672);
    /* Original $2BD8..$2BF2 uploads 48 tiles for the ordinary tail. */
    if(e->tail_count){
        memcpy(v->vram+0xa2a0,rom+0x16da58,1536);
        /* Native $26BA/$26CE: 368 longwords at VRAM $A8A0. */
        if(active_art)memcpy(v->vram+0xa8a0,rom+0x16e058,1472);
    }
    uint8_t sat[80*8];memcpy(sat,v->vram+base,8*(last+1));
    for(unsigned i=0;i<total;i++){
        const uint8_t*s=i<e->sprite_count?e->sprite_sat[i]:e->tail_sat[i-e->sprite_count];
        unsigned n=last+1+i;sat[8*(n-1)+3]=(uint8_t)n;memcpy(sat+8*n,s,8);sat[8*n+3]=(uint8_t)(n+1);
    }
    return zt_mp_sat_transfer(v,sat,last+1+total);
}
/* Retail link packet 12 ($1C410 -> $1C74A) describes a remote actor.
 * Project onto a private render pool only; no gameplay or hit ownership. */
static int signedw(unsigned v){return v&32768u?(int)v-65536:(int)v;}
static unsigned remote_art(const uint8_t*r){
    int stance=signedw(word(r,0xe1a));unsigned firing=word(r,0x105a),weapon=r[0x1050];
    if(word(r,0x1170)==1||word(r,0x1170)==65535)return 137;
    if(word(r,0xde2))return 32;
    if(zt_mp_native_distance(word(r,0xdf0),word(r,0xdf2))>10)return 42;
    if(stance< -4)return stance>=-12?46:firing==2?48:47;
    if(weapon)return firing==2?45:31;
    return firing&&firing<4?37:31;
}
int zt_mp_link_render_peers(uint8_t *ram,const ZtMpCombatMember *subject,const ZtMpCombatMember *const roster[36],uint64_t members){
    if(!ram||!subject||!subject->ram||!roster||members>>36)return 0;
    ZtMpActorLife life={0};if(!zt_mp_pool_refresh(ram,&life))return 0;
    const uint8_t*v=subject->ram;unsigned floor=v[0x1029];
    for(unsigned i=0;i<36;i++)if(members&(UINT64_C(1)<<i)){
        const ZtMpCombatMember*m=roster[i];if(!m||!m->ram)return 0;
        const uint8_t*r=m->ram;if(m==subject||!m->alive||r[0x28fc]!=v[0x28fc]||r[0x1029]!=floor)continue;
        if(word(r,0xdec)>=8192||word(r,0xdee)>=8192)return 0;
        if(life.snapshot.count==64)break; /* native renderer has a bounded pool */
        unsigned slot;uint64_t gen;if(zt_mp_pool_allocate(ram,&life,&slot,&gen)!=1)return 0;
        uint8_t*a=ram+0x11e8+76*slot;int height=signedw(word(r,0xe1a));unsigned flags=251;
        if(height>4)flags=243;else if(height< -1){height=height>=0?height/8:-((-height+7)/8);flags=59;}
        if(height>=0)height/=2;
        height-=signedw(word(r,0x116e))+32;
        unsigned hb=(unsigned)height&255u;
        put(a,4,flags|33);put(a,32,word(r,0xdec));put(a,34,word(r,0xdee));put(a,36,hb&128u?hb|0xff00u:hb);
        put(a,38,word(r,0xdec));put(a,40,word(r,0xdee));put(a,42,word(r,0xe00));put(a,44,word(r,0xe02));
        a[50]=(uint8_t)floor;a[63]=(uint8_t)remote_art(r);a[64]=r[0xe83];
        /* Packet 4 receiver $1C826 installs the linked actor render callback. */
        lng(a,14,0x16b74);
        if(!zt_mp_pool_refresh(ram,&life))return 0;
    }
    return 1;
}
/* Add same-floor co-op peers using the original player glyph tiles,
 * palette and direction-vector offsets. The local marker retains priority. */
int zt_mp_coop_map_markers(ZTR352Markers *markers,const ZTNativeMenuVDP *v,
        const uint8_t *rom,size_t len,const ZtMpCombatMember *subject,
        const ZtMpCombatMember *const roster[36],uint64_t members,
        unsigned phase,ZTR352Point center,unsigned deathmatch){
    if(!markers||!v||!rom||len<0xeb5a||!subject||!subject->ram||members>>36||markers->count>4)return 0;
    if(deathmatch||!roster)return 1;
    uint32_t palette[64];r350_palette(v,palette);
    /* zt_r210_map_marker reads only the pose, direction, radar mode and
     * phase fields. Keep a private pose so teammates use the viewer's map
     * color/mode and the same native direction-marker blink cadence. */
    uint8_t pose[0x1063]={0};
    pose[0x1062]=subject->ram[0x1062];put(pose,0xeb6,phase);
    for(unsigned i=0;i<36;i++)if(members&(UINT64_C(1)<<i)){
        const ZtMpCombatMember *p=roster[i];
        if(!p||!p->ram||p==subject||p->ram==subject->ram||!p->alive||p->ram[0x28fc]!=subject->ram[0x28fc]||p->ram[0x1029]!=subject->ram[0x1029])continue;
        unsigned x=word(p->ram,0xdec),y=word(p->ram,0xdee);
        if(x>=8192||y>=8192)continue;
        put(pose,0xdec,x);put(pose,0xdee,y);put(pose,0xe00,word(p->ram,0xe00));put(pose,0xe02,word(p->ram,0xe02));
        uint16_t group[4][3];int n=zt_r210_map_marker(pose,rom,len,phase,group);
        if((n!=1&&n!=4)||markers->count+(unsigned)n>ZT_R352_MARKER_CAPACITY)return 0;
        for(int j=0;j<n;j++){
            ZTR352Marker *m=&markers->marker[markers->count++];unsigned tile=group[j][1];
            m->dx=(int)x-(int)center.x+((int)group[j][2]-(int)group[0][2]-2)*32;
            m->dy=(int)y-(int)center.y+((int)group[j][0]-(int)group[0][0]-2)*32;
            for(unsigned yy=0;yy<8;yy++)for(unsigned xx=0;xx<8;xx++){
                unsigned b=v->vram[(tile&0x7ffu)*32u+yy*4u+xx/2u],index=(xx&1u)?b&15u:b>>4;
                m->texels[yy*8u+xx]=index?palette[((tile>>9)&48u)+index]:0;
            }
        }
    }
    return 1;
}
static void map_row(void *ctx,unsigned y,const uint32_t *row,unsigned w){memcpy((uint32_t*)ctx+(136+y)*320+104,row,w*sizeof *row);}
int zt_mp_hud_frame_roster_view(const ZTR160Enhancements*opts,const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,int zoom,const ZtMpWeaponEvent*e,const ZtMpCombatMember *const roster[36],uint64_t members,uint32_t pixels[320*224],ZtMpFrame*out,ZtMpRenderView*meta,const ZTR158Pose*visual){
    if(meta)meta->valid=meta->trace_valid=meta->map_valid=meta->hud_flash_valid=0;
    if(!pixels||!out||!valid(g,w,m)||!zt_r347_cells(zoom))return 0;
    ZTR158Game *scratch=calloc(1,sizeof *scratch);uint32_t *rgb=malloc(320*224*sizeof *rgb);int ok=0;
    if(!scratch||!rgb)goto done;
    ZTR158Pose pose;if(visual)pose=*visual;else zt_mp_camera_visual_pose(m->ram,NULL,1.0,&pose);
    if(pose.angle>=512u||pose.x>=8192u||pose.y>=8192u)goto done;
    if(!hud_vdp_tick(g,w,m,phase,e,&scratch->vdp,&pose))goto done;
    if(roster){
        /* Original radio panel: four rows of nine Plane B tiles. */
        for(unsigned i=0;i<36;i++)if((members&(UINT64_C(1)<<i))&&roster[i]==m){
            for(unsigned y=0;y<4;y++)for(unsigned x=0;x<9;x++)put(scratch->vdp.vram,0xca04+128*y+2*x,w->radio_valid[i]?w->radio_tiles[i][y*9+x]:0xe573);
            break;
        }
    }
    if(!meta&&e&&m->alive&&!zt_mp_hud_weapon_apply(&scratch->vdp,g->cpu.rom,g->cpu.rom_len,e))goto done;
    scratch->cpu.rom=g->cpu.rom;scratch->cpu.rom_len=g->cpu.rom_len;scratch->head_valid=1;memcpy(scratch->head_ram,w->ram,65536);
    unsigned grid=0x7cd6u+1024u*m->ram[0x1029];lng(scratch->head_ram,0x1024,0xff0000u+grid);lng(scratch->head_ram,0xe12,0xff0000u+grid+(pose.y>>8)*32+(pose.x>>8));put(scratch->head_ram,0x1028,m->ram[0x1029]);put(scratch->head_ram,0x116e,word(m->ram,0x116e));put(scratch->head_ram,0x1170,0);
    /* The viewer owns equipment/pitch; the world owns floor tables. */
    memcpy(scratch->head_ram+0x105e,m->ram+0x105e,6);memcpy(scratch->head_ram+0x106a,m->ram+0x106a,8);put(scratch->head_ram,0xeb6,phase);
    if(module_dispatch&&!zt_mp_view_environment(scratch->head_ram,g->cpu.rom,g->cpu.rom_len,&scratch->vdp,m->ram[0x1029],pose.vertical))goto done;
    /* Retail VBlank $B54..$B68 writes the participant's flash word to
     * CRAM $7E, not a full-screen alpha overlay. Apply it after the private
     * floor/environment palette is installed and before all compositing. */
    put(scratch->vdp.cram,0x7e,word(m->ram,0x1072));
    if(roster&&!zt_mp_link_render_peers(scratch->head_ram,m,roster,members))goto done;
    if(meta)memcpy(meta->scene_ram,scratch->head_ram,sizeof meta->scene_ram);
    uint8_t raster[10240];
    if(meta&&opts&&(zt_r288_high3d(opts)||opts->remove_vertical_striping)&&!zt_r206_render_view_trace(scratch,&pose,meta->raster,meta->protect,&meta->walls)){
        meta->trace_valid=1;memcpy(raster,meta->raster,sizeof raster);
    }else{
        if(zt_r158_render_view_scratch(scratch,&pose,raster))goto done;
        /* Keep the actual native raster available even with tracing disabled. */
        if(meta)memcpy(meta->raster,raster,sizeof raster);
    }
    memcpy(scratch->vdp.vram+0x20,raster,sizeof raster);
    if(meta){
        /* Capture the underlying complete frame before adding the weapon SAT.
         * A native weapon may extend beyond the 3D rectangle; preserve the
         * underlying HUD pixels in that case. */
        if(opts&&((zt_r288_hd_mask(opts)&ZT_HD_HUD)||opts->remove_checkerboarding)&&(word(scratch->vdp.cram,0x7e)&0xeee)&&
           !(scratch->vdp.reg[12]&8u)&&!(scratch->vdp.reg[12]&6u)){
            if(zt_r489_vdp_frame_owner(&scratch->vdp,rgb,meta->owner,meta->palette,meta->under,meta->hud_flash,320,320,224))goto done;
            meta->hud_flash_valid=1;
        }else if(zt_r225_vdp_frame_owner(&scratch->vdp,rgb,meta->owner,meta->palette,meta->under,320,320,224))goto done;
        if(e&&m->alive&&(e->sprite_count||e->tail_count)){
            unsigned vx,vy;
            if(zt_r209_find_view(&scratch->vdp,meta->owner,&vx,&vy))goto done;
            if(!zt_mp_hud_weapon_apply(&scratch->vdp,g->cpu.rom,g->cpu.rom_len,e))goto done;
            uint32_t *with=malloc(320*224*sizeof *with);uint8_t *layers=malloc(2*320*224);uint16_t *owners=malloc(320*224*sizeof *owners);
            if(!with||!layers||!owners){free(with);free(layers);free(owners);goto done;}
            if(zt_r225_vdp_frame_owner(&scratch->vdp,with,owners,layers,layers+320*224,320,320,224)){free(with);free(layers);free(owners);goto done;}
            for(unsigned y=vy;y<vy+80&&y<224;y++)for(unsigned x=vx;x<vx+256&&x<320;x++){
                unsigned i=y*320+x;rgb[i]=with[i];meta->owner[i]=owners[i];meta->palette[i]=layers[i];meta->under[i]=layers[320*224+i];
            }
            free(with);free(layers);free(owners);
        }
        meta->vdp=scratch->vdp;meta->pose=pose;memcpy(meta->raw,rgb,sizeof meta->raw);
        memset(meta->dither_map,0,sizeof meta->dither_map);
        if(opts&&opts->remove_checkerboarding){uint16_t layers[320*224];
            if(!zt_r298_dither_layers(&meta->vdp,layers)){
                if(meta->hud_flash_valid){
                    /* Flashing CRAM 63 is not ordinary checkerboard ink.
                     * Identify badge lettering in its neutral colors, and
                     * prevent flashed HUD pixels from seeding a midpoint
                     * or being overwritten by one. Leave the 3D raster to
                     * its existing geometry-aware reconstruction. */
                    uint32_t neutral[320*224];unsigned vx=0,vy=0;
                    int view_ok=!zt_r209_find_view(&meta->vdp,meta->owner,&vx,&vy);
                    memcpy(neutral,rgb,sizeof neutral);
                    for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
                        unsigned i=y*320+x;
                        if(meta->hud_flash[i]&&(!view_ok||x<vx||x>=vx+256||y<vy||y>=vy+80)){
                            neutral[i]=0xff000000u;layers[i]=0;
                        }
                    }
                    zt_r474_card_text_guard(neutral,layers);
                }else zt_r474_card_text_guard(rgb,layers);
                zt_r298_dither_map(rgb,layers,320,224,meta->dither_map);
            }
            unsigned x,y;if(meta->trace_valid&&!zt_r209_find_view(&meta->vdp,meta->owner,&x,&y))zt_r298_world_dither_map(&meta->walls,meta->raster,meta->protect,g->cpu.rom,g->cpu.rom_len,meta->vdp.cram,meta->raw,meta->owner,meta->palette,x,y,meta->dither_map,NULL,NULL);
        }
        memcpy(meta->base,rgb,sizeof meta->base);
        if(opts){unsigned x,y;if(!zt_r209_find_view(&meta->vdp,meta->owner,&x,&y)){
            uint8_t guard[256*80]={0};uint32_t *area=rgb+y*320+x;
            if(opts->smooth_gradients&&meta->trace_valid)zt_r301_smooth_background(&meta->walls,meta->raster,meta->protect,meta->vdp.cram,meta->raw,meta->owner,meta->palette,320,224,x,y,area,(224-y)*320-x,320,guard,0);
            if(opts->remove_vertical_striping&&meta->trace_valid){
                zt_r301_actor_filter_guard(&meta->walls,meta->protect,320,224,x,y,guard);
                zt_r473_vdp_filter_guard(meta->owner,320,224,x,y,guard);
                zt_r288_destripe_masked(area,320,256,80,guard);
            }
        }if(opts->remove_checkerboarding)for(unsigned i=0;i<320*224;i++)rgb[i]=zt_r298_dither_sample(rgb[i],meta->raw[i],meta->dither_map[i]);}
    }else if(zt_native_menu_vdp_frame(&scratch->vdp,rgb,320,320,224))goto done;
    /* All automap paths use the authoritative actor list. */
    memcpy(scratch->head_ram+0x11e8,w->ram+0x11e8,0x24ee - 0x11e8);
    if(meta){
        meta->map_cells=zt_r347_cells(zoom);meta->map_smooth=opts&&opts->smooth_automap;
        memcpy(scratch->head_ram+0xdec,m->ram+0xdec,0x20);scratch->head_ram[0x1062]=m->ram[0x1062];map_visual_pose(scratch->head_ram,g->cpu.rom,&pose);put(scratch->head_ram,0xeb6,word(w->ram,0xeb6));
        meta->map_valid=r352_world(scratch->head_ram,scratch->head_ram,g->cpu.rom,g->cpu.rom_len,&scratch->vdp,phase,meta->map_pixels,&meta->map_markers);
        if(meta->map_valid&&!zt_mp_coop_map_markers(&meta->map_markers,&scratch->vdp,g->cpu.rom,g->cpu.rom_len,m,roster,members,phase,(ZTR352Point){pose.x,pose.y},w->deathmatch))goto done;
        if(meta->map_valid&&!r353_rows(meta->map_pixels,&meta->map_markers,(ZTR352Point){pose.x,pose.y},meta->map_cells,80,80,meta->map_smooth,map_row,rgb))goto done;
    }else if((opts&&opts->smooth_automap)||(roster&&!w->deathmatch)){
        uint32_t *map=malloc(256u*256u*sizeof *map);if(!map)goto done;
        memcpy(scratch->head_ram+0xdec,m->ram+0xdec,0x20);scratch->head_ram[0x1062]=m->ram[0x1062];map_visual_pose(scratch->head_ram,g->cpu.rom,&pose);put(scratch->head_ram,0xeb6,phase);
        ZTR352Markers markers;int rendered=r352_world(scratch->head_ram,scratch->head_ram,g->cpu.rom,g->cpu.rom_len,&scratch->vdp,phase,map,&markers);
        if(rendered)rendered=zt_mp_coop_map_markers(&markers,&scratch->vdp,g->cpu.rom,g->cpu.rom_len,m,roster,members,phase,(ZTR352Point){pose.x,pose.y},w->deathmatch);
        if(rendered)rendered=r353_rows(map,&markers,(ZTR352Point){pose.x,pose.y},zt_r347_cells(zoom),80,80,opts&&opts->smooth_automap,map_row,rgb);
        free(map);if(!rendered)goto done;
    }else if(zoom){
        /* Keep the observed pose and radar mode, but use authoritative map
         * cells and actor list. The same R388 renderer supplies full zoom. */
        uint32_t *map=malloc(ZT_R347_MAP_MAX*ZT_R347_MAP_MAX*sizeof *map);if(!map)goto done;
        map_visual_pose(scratch->head_ram,g->cpu.rom,&pose);scratch->head_ram[0x1062]=m->ram[0x1062];put(scratch->head_ram,0xeb6,phase);
        int rendered=zt_r347_automap(scratch->head_ram,g->cpu.rom,g->cpu.rom_len,&scratch->vdp,rgb,320,pose.x>>8,pose.y>>8,zoom,map);
        unsigned side=zt_r347_cells(zoom)*8u;if(rendered)for(unsigned y=0;y<80;y++)for(unsigned x=0;x<80;x++)rgb[(136+y)*320+104+x]=zt_r347_map_pixel(map,side,x,y,80,80);
        free(map);if(!rendered)goto done;
    }
    if(opts&&!meta)zt_r160_enhance_view(opts,rgb,320,320,224);
    memcpy(pixels,rgb,320*224*sizeof *rgb);*out=(ZtMpFrame){pixels,320,224,320};if(meta)meta->valid=1;ok=1;
done:free(scratch);free(rgb);return ok;
}

int zt_mp_hud_frame_weapon(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,int zoom,const ZtMpWeaponEvent*e,uint32_t pixels[320*224],ZtMpFrame*out){return zt_mp_hud_frame_roster(g,w,m,phase,zoom,e,NULL,0,pixels,out);}
int zt_mp_hud_frame_zoom(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,int zoom,uint32_t pixels[320*224],ZtMpFrame*out){return zt_mp_hud_frame_weapon(g,w,m,phase,zoom,NULL,pixels,out);}

int zt_mp_hud_frame(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,uint32_t pixels[320*224],ZtMpFrame*out){return zt_mp_hud_frame_zoom(g,w,m,phase,0,pixels,out);}

int zt_mp_hud_frame_roster(const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,int zoom,const ZtMpWeaponEvent*e,const ZtMpCombatMember *const roster[36],uint64_t members,uint32_t pixels[320*224],ZtMpFrame*out){return zt_mp_hud_frame_roster_options(NULL,g,w,m,phase,zoom,e,roster,members,pixels,out);}

int zt_mp_hud_frame_roster_options(const ZTR160Enhancements*opts,const ZTR158Game*g,const ZtMpCombatWorld*w,const ZtMpCombatMember*m,unsigned phase,int zoom,const ZtMpWeaponEvent*e,const ZtMpCombatMember *const roster[36],uint64_t members,uint32_t pixels[320*224],ZtMpFrame*out){return zt_mp_hud_frame_roster_view(opts,g,w,m,phase,zoom,e,roster,members,pixels,out,NULL,NULL);}

/* The old RGB-only HUD identity checks reject a whole atomic region if a
 * single native flash texel changes. Match its neutral reference while
 * retaining the already composed native flash at those exact positions.
 * The mask was captured before adding clipped weapon sprites. */
typedef struct { const uint8_t *mask; unsigned x,y,w,h; ZTR274HudPixel put; void *ctx; size_t count; } R489HudTarget;
static void r489_hud_pixel(void *opaque,unsigned x,unsigned y,uint32_t rgb){
    R489HudTarget *t=opaque;
    if(x<t->x||y<t->y||x-t->x>=t->w||y-t->y>=t->h)return;
    unsigned nx=(unsigned)((uint64_t)(x-t->x)*320/t->w),ny=(unsigned)((uint64_t)(y-t->y)*224/t->h);
    if(t->mask[ny*320+nx])return;
    t->put(t->ctx,x,y,rgb);t->count++;
}
size_t zt_mp_hud_draw_hd(const ZtMpRenderView *m,const ZTR274Hud *legacy,const ZTR275Hud *whole,const uint8_t *rom,size_t len,unsigned vx,unsigned vy,unsigned x,unsigned y,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
    if(!m||!put||!w||!h)return 0;
    if(!m->hud_flash_valid||((!legacy||!legacy->loaded)&&(!whole||!whole->loaded))){
        size_t n=zt_r274_hud_draw(legacy,m->raw,vx,vy,x,y,w,h,put,ctx);
        return n+zt_r275_hud_draw(whole,rom,len,&m->vdp,m->raw,vx,vy,x,y,w,h,put,ctx);
    }
    uint32_t neutral[320*224];ZTNativeMenuVDP vdp=m->vdp;
    vdp.cram[0x7e]=vdp.cram[0x7f]=0;
    memcpy(neutral,m->raw,sizeof neutral);
    for(unsigned i=0;i<320*224;i++)if(m->hud_flash[i])neutral[i]=0xff000000u;
    R489HudTarget t={m->hud_flash,x,y,w,h,put,ctx,0};
    zt_r274_hud_draw(legacy,neutral,vx,vy,x,y,w,h,r489_hud_pixel,&t);
    zt_r275_hud_draw(whole,rom,len,&vdp,neutral,vx,vy,x,y,w,h,r489_hud_pixel,&t);
    return t.count;
}
