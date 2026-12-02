#include "zt_mp_boot.h"
#include <stdio.h>
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static int roster(const ZTR158Game*g){
    if(g->irq_pc>=0xc63f4&&g->irq_pc<0xc650c)return 1;
    unsigned sp=g->cpu.a[7]&65535u;
    for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)word(g->ram,a)<<16|word(g->ram,a+2);if(v>=0xc63f4&&v<0xc650c)return 1;}
    return 0;
}
static int step(ZTR158Game*g,unsigned pad){return zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault;}
int zt_mp_boot_match(ZTR158Game*g,const uint8_t*rom,size_t n,unsigned map,unsigned ch){
    if(!g||!rom||n!=2097152||map>=48||ch>=5||zt_r164_game_init_boot(g,rom,(uint32_t)n))return 0;
    g->skip_intro_parts=1;g->r311_inventory_requested=0;
    if(zt_r158_game_start(g)!=ZT_R158_AT_VBLANK)goto fail;
    for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)if(!step(g,0))goto fail;
    if(zt_r165_game_intro_stage(g)!=5)goto fail;
    for(unsigned i=0;i<2600&&!roster(g);i++)if(!step(g,i%68<8?128:0))goto fail;
    if(!roster(g))goto fail;
    for(unsigned i=0;i<30;i++)if(!step(g,0))goto fail;
    for(unsigned j=0;j<ch;j++){for(unsigned i=0;i<8;i++)if(!step(g,1))goto fail;for(unsigned i=0;i<45;i++)if(!step(g,0))goto fail;}
    if(word(g->ram,0x1030)!=ch)goto fail;
    g->ram[0x28fc]=(uint8_t)map;
    for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++)if(!step(g,i%68<8?128:0))goto fail;
    if(!zt_r164_in_gameplay(g))goto fail;
    for(unsigned i=0;i<90;i++)if(!step(g,0))goto fail;
    if(!g->head_valid||g->head_ram[0x28fc]!=map||word(g->head_ram,0x1030)!=ch||g->head_ram[0x1029]>=16)goto fail;
    return 1;
fail:
    fprintf(stderr,"Native match initialization rejected map=%u character=%u pc=%x fault=%x info=%x actual map=%u head=%u\n",map,ch,g->cpu.last_pc,g->cpu.fault_pc,g->cpu.fault_info,g->ram[0x28fc],g->head_valid);
    zt_r158_game_stop(g);return 0;
}

/* The worker is disposable, never the live multiplayer source. Use
 * the original gameplay head and SP inventory hooks on its own thread.
 * No generated/original game routine is changed. */
#include "zt_mp_transition.h"
#include "../../inventory_re12/zt_inventory_hooks_r308.h"
#include <string.h>
extern int zt_r325_bank_install(ZTCpu *,const struct zt_r305_hooks *) __attribute__((weak));
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu *) __attribute__((weak));
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
typedef struct {
    const uint8_t *member; struct zt_native_bank bank;
    unsigned target,expanded,injected,captured,failed,available,death_mode,current;
} RegionInput;
static void region_head(ZTR158Game *g){
    RegionInput *s=g->hook_user;if(!s||s->failed)return;
    if(s->injected){
        if(g->ram[0x28fc]!=s->target)return;
        unsigned ch=word(g->ram,0x1030);
        if(s->death_mode&&(ch>=5||ch==s->current||!(s->available&(1u<<ch))))return;
        if(s->expanded){const struct zt_r305_hooks *h=zt_r311_current(&g->cpu);if(!h||h->suspended||h->retired||h->depth||h->exports!=1||h->restores!=1||(s->death_mode&&(h->deaths!=1||h->successor!=ch))){s->failed=1;return;}s->bank=h->bank;if(zt_native_sync(&s->bank,g->ram,65536)){s->failed=1;return;}}
        s->captured=1;return;
    }
    uint8_t *r=g->ram;const uint8_t *member=s->member;
    /* Only the original serializer's inputs. Do not transplant the MP
     * stack, actor pool or VDP command queue into a native worker. */
    memcpy(r+0x1036,member+0x1036,20);memcpy(r+0x28ec,member+0x28ec,5);
    put(r,0xde4,word(member,0xde4));put(r,0xde6,word(member,0xde4));
    unsigned count=0;for(unsigned i=0;i<5;i++){r[0x104a+i]=(uint8_t)i;count+=word(r,0x1036+4*i)!=0;r[0x1052+i]=0;put(r,0x105e + 2*i,0xffff);}
    r[0x104f]=(uint8_t)count;
    if(s->expanded){
        /* Prevent unrelated staging-only equipment depletion before the
         * native tail. $13D6 will initialize equipment from receipts,
         * exactly as SP does on entry, before $F2A scripted grants. */
        s->bank.active_mask=0;
        if(zt_native_publish(&s->bank,r,65536,g->cpu.rom,g->cpu.rom_len)){s->failed=1;return;}
        struct zt_r305_hooks hooks={.bank=s->bank,.direction=1};
        if(zt_r325_bank_install(&g->cpu,&hooks)){s->failed=1;return;}
    }
    r[0x1050]=g->cpu.rom[0x11c1c+word(r,0x1036+4*r[0x104a])];r[0x1051]=255;put(r,0x1058,32);put(r,0x105a,0);put(r,0x1034,0);
    if(s->death_mode){
        unsigned current=word(r,0x1030);
        for(unsigned i=0;i<5;i++)r[0x28ec+i]=(uint8_t)(i==current||((s->available>>i)&1u));
        /* The original restart scans the current floor's marker $77.
         * Stage the committed shared grid, not the fresh boot's floor. */
        memcpy(r+0x7bc6,member+0x7bc6,0x110+16*1024);
        memcpy(r+0x272a,member+0x272a,0x27cc-0x272a);
        unsigned floor=member[0x1029],grid=0x7cd6+1024*floor;
        put(r,0x1028,floor);put(r,0x1024,0xff);put(r,0x1026,grid);
        put(r,0xdec,word(member,0xdec));put(r,0xdee,word(member,0xdee));
        unsigned tile=grid+(word(r,0xdee)>>8)*32+(word(r,0xdec)>>8);
        put(r,0xe12,0xff);put(r,0xe14,tile);put(r,0xe16,0xff);put(r,0xe18,tile);
        put(r,0xde4,0);put(r,0xde6,0);put(r,0x2722,0);
    }else put(r,0x2722,1);
    put(r,0x2724,0);s->injected=1;
}
#include <stdlib.h>
/* Persistent private native region loader, parked between host VBlanks. */
struct ZtMpRegionSequence { RegionInput input; ZtMpCampaignRegionPlan plan; ZTR158Game *game; uint8_t member[65536]; unsigned fields,ready,region,ch; };
ZtMpRegionSequence *zt_mp_boot_region_begin(ZTR158Game*g,const uint8_t*member,const struct zt_native_bank*bank){
    if(!g||!member||!g->thread_started||g->state!=ZT_R158_AT_VBLANK||g->cpu.fault||!g->head_valid||!g->cpu.rom||g->cpu.rom_len!=2097152||g->r311_inventory_requested||g->tick_hook||g->hook_user)return NULL;
    unsigned region=word(member,0x271c),ch=word(member,0x1030);
    if(region>=2||ch>=5||member[0x28fc]/16!=region||g->head_ram[0x28fc]!=member[0x28fc]||g->ram[0x28fc]!=member[0x28fc]||word(g->ram,0x1030)!=ch||word(g->ram,0x6dc)||word(member,0x6dc)||word(member,0xde2)||!word(member,0xde4)||word(member,0xde4)>100)return NULL;
    ZtMpCampaignRegionPlan plan;if(!zt_mp_campaign_region_plan(member,g->cpu.rom,g->cpu.rom_len,&plan)||!plan.loader_valid)return NULL;
    ZtMpRegionSequence*s=calloc(1,sizeof *s);if(!s)return NULL;
    s->game=g;s->plan=plan;s->region=region;s->ch=ch;memcpy(s->member,member,sizeof s->member);
    s->input=(RegionInput){.member=s->member,.target=plan.loader_bytes[11],.expanded=!!bank};
    if(bank){if(!zt_r325_bank_install||!zt_r311_current){free(s);return NULL;}s->input.bank=*bank;if(zt_native_sync(&s->input.bank,member,65536)){free(s);return NULL;}}
    g->hook_user=&s->input;g->tick_hook=region_head;return s;
}
void zt_mp_boot_region_free(ZtMpRegionSequence*s){if(s){s->game->tick_hook=NULL;s->game->hook_user=NULL;free(s);}}
unsigned zt_mp_boot_region_fields(const ZtMpRegionSequence*s){return s?s->fields:0;}
int zt_mp_boot_region_field(ZtMpRegionSequence*s,unsigned pad,struct zt_native_bank*out){
    if(!s||!!out!=s->input.expanded||s->ready)return 0;
    ZTR158Game*g=s->game;RegionInput*in=&s->input;
    if(!step(g,in->injected&&!in->captured?pad&128u:0)||in->failed)return 0;
    s->fields++;
    if(!in->captured||g->head_ram[0x28fc]!=s->plan.loader_bytes[11]||!zt_r209_map_layout(&g->vdp)||g->vdp.fifo_count||g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active)return 1;
        if(word(g->head_ram,0x271c)!=s->plan.next_region||word(g->head_ram,0x1030)!=s->ch||word(g->head_ram,0xde4)!=s->plan.loader_bytes[10]||memcmp(g->head_ram+0x28f1,s->plan.loader_bytes,12)){
            fprintf(stderr,"MP native region staging mismatch region=%u character=%u health=%u expected=%u loader=%d\n",s->region,s->ch,word(g->head_ram,0xde4),s->plan.loader_bytes[10],memcmp(g->head_ram+0x28f1,s->plan.loader_bytes,12));return 0;
        }
    if(out)*out=in->bank;
    s->ready=1;return 2;
}
int zt_mp_boot_advance(ZTR158Game*g,const uint8_t*member,const struct zt_native_bank*bank,struct zt_native_bank*out,unsigned *fields){
    if(!fields||!!bank!=!!out)return 0;
    ZtMpRegionSequence*s=zt_mp_boot_region_begin(g,member,bank);if(!s)return 0;
    int ok=0;
    for(unsigned i=0;i<2400;i++){
        int rc=zt_mp_boot_region_field(s,i%60>=40&&i%60<48?128:0,out);
        if(!rc)break;
        if(rc==2){*fields=s->fields;ok=1;break;}
    }
    if(!ok)fprintf(stderr,"MP native region worker failed pc=%x info=%x injected=%u captured=%u failed=%u\n",g->cpu.fault_pc,g->cpu.fault_info,s->input.injected,s->input.captured,s->input.failed);
    zt_mp_boot_region_free(s);return ok;
}

/* Prepare only the original final-region tail. Subsequent VBlanks are
 * driven by the host; never automatically acknowledge the ending. */
int zt_mp_boot_finish_start(ZTR158Game *g,const uint8_t *member,const struct zt_native_bank *bank){
    if(!g||!member||!g->thread_started||g->state!=ZT_R158_AT_VBLANK||g->cpu.fault||!g->head_valid||g->r311_inventory_requested||g->tick_hook||g->hook_user)return 0;
    unsigned ch=word(member,0x1030);
    if(ch>=5||word(member,0x271c)!=2||member[0x28fc]/16!=2||g->head_ram[0x28fc]!=member[0x28fc]||g->ram[0x28fc]!=member[0x28fc]||word(g->ram,0x1030)!=ch||word(g->ram,0x6dc)||word(member,0x6dc)||word(member,0xde2)||!word(member,0xde4)||word(member,0xde4)>100)return 0;
    ZtMpCampaignRegionPlan plan;if(!zt_mp_campaign_region_plan(member,g->cpu.rom,g->cpu.rom_len,&plan)||plan.loader_valid||plan.entry_pc!=0x976)return 0;
    RegionInput input={.member=member,.target=255,.expanded=!!bank};
    if(bank){if(!zt_r325_bank_install||!zt_r311_current)return 0;input.bank=*bank;if(zt_native_sync(&input.bank,member,65536))return 0;}
    g->hook_user=&input;g->tick_hook=region_head;int ok=0;
    for(unsigned i=0;i<120;i++){if(!step(g,0)||input.failed)break;if(input.injected){ok=1;break;}}
    g->tick_hook=NULL;g->hook_user=NULL;return ok;
}

/* R497: all-dead team defeat uses the native last-survivor branch.
 * Roster exhaustion here is a host policy, not actual succession. */
static void defeat_head(ZTR158Game *g){
    unsigned *injected=g->hook_user;
    if(*injected)return;
    memset(g->ram+0x28ec,0,5);
    put(g->ram,0xde4,0);put(g->ram,0xde6,0);
    put(g->ram,0x2722,0);put(g->ram,0x2724,0);
    *injected=1;
}
int zt_mp_boot_defeat_start(ZTR158Game *g){
    if(!g||!g->thread_started||g->state!=ZT_R158_AT_VBLANK||g->cpu.fault||!g->head_valid||g->tick_hook||g->hook_user)return 0;
    unsigned injected=0;
    g->hook_user=&injected;g->tick_hook=defeat_head;
    for(unsigned i=0;i<120&&!injected;i++)if(!step(g,0))break;
    g->tick_hook=NULL;g->hook_user=NULL;
    return injected&&!g->cpu.fault;
}

/* R498: native succession staging. This state lives until the parked
 * worker reaches the first new gameplay head; the host can display the
 * actual roster and supply the deceased participant's input. */
#include <stdlib.h>
struct ZtMpSuccession {RegionInput input; ZTR158Game *game; uint8_t member[65536]; unsigned fields,ready;};
ZtMpSuccession *zt_mp_boot_successor_begin(ZTR158Game *g,const uint8_t *member,const struct zt_native_bank *bank,unsigned available){
    if(!g||!member||!g->thread_started||g->state!=ZT_R158_AT_VBLANK||g->cpu.fault||!g->head_valid||g->r311_inventory_requested||g->tick_hook||g->hook_user)return NULL;
    unsigned current=word(member,0x1030),map=member[0x28fc];
    if(current>=5||(available&~31u)||(available&(1u<<current))||map>=48||member[0x1029]>=16||word(member,0xdec)>=8192||word(member,0xdee)>=8192||g->head_ram[0x28fc]!=map||g->ram[0x28fc]!=map||word(g->ram,0x1030)!=current||word(member,0x271c)!=map/16||word(g->ram,0x6dc)||word(member,0x6dc)||(word(member,0xde4)>0&&word(member,0xde4)<32768))return NULL;
    ZtMpSuccession *s=calloc(1,sizeof *s);if(!s)return NULL;
    s->game=g;memcpy(s->member,member,sizeof s->member);
    s->input=(RegionInput){.member=s->member,.target=map,.expanded=!!bank,.available=available,.death_mode=1,.current=current};
    if(bank){if(!zt_r325_bank_install||!zt_r311_current){free(s);return NULL;}s->input.bank=*bank;if(zt_native_sync(&s->input.bank,member,65536)){free(s);return NULL;}}
    g->hook_user=&s->input;g->tick_hook=region_head;return s;
}
void zt_mp_boot_successor_free(ZtMpSuccession *s){if(s){s->game->tick_hook=NULL;s->game->hook_user=NULL;free(s);}}
int zt_mp_boot_successor_roster(const ZtMpSuccession *s){return s&&s->input.injected&&!s->input.captured&&roster(s->game);}
unsigned zt_mp_boot_successor_fields(const ZtMpSuccession *s){return s?s->fields:0;}
int zt_mp_boot_successor_field(ZtMpSuccession *s,unsigned pad,struct zt_native_bank *out){
    if(!s||!!out!=s->input.expanded||s->ready)return 0;
    ZTR158Game*g=s->game;RegionInput *in=&s->input;
    /* Allow native menu input only after the death exporter. Never inject
     * gameplay controls into the staging worker's dying player. */
    if(in->available&&!zt_mp_boot_successor_roster(s))pad=0;
    if(!step(g,pad&131u)||in->failed)return 0;
    s->fields++;
    /* No reserves: follow the original death/game-over branch to title.
     * This is a private terminal outcome, not a new character. */
    if(!in->available){unsigned sp=g->cpu.a[7]&65535u;
        if(g->ram[0x28fc]==0&&sp<=65532u&&word(g->ram,sp)==1&&word(g->ram,sp+2)==0xd14a&&g->vblanks-g->head_seen_vblank>=90){s->ready=1;return 3;}
        return 1;
    }
    if(!in->captured||!zt_r209_map_layout(&g->vdp)||g->vdp.fifo_count||g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active)return 1;
    unsigned ch=word(g->head_ram,0x1030);
    if(ch>=5||!(in->available&(1u<<ch))||word(g->head_ram,0xde4)!=100||word(g->head_ram,0xde2)||g->head_ram[0x28fc]!=in->target)return 0;
    for(unsigned i=0;i<5;i++)if(g->head_ram[0x28ec+i]!=((in->available>>i)&1u))return 0;
    if(out)*out=in->bank;
    s->ready=1;return 2;
}
int zt_mp_boot_successor(ZTR158Game *g,const uint8_t *member,const struct zt_native_bank *bank,struct zt_native_bank *out,unsigned available,unsigned successor,unsigned *fields){
    if(!fields||!!bank!=!!out||successor>=5||!(available&(1u<<successor)))return 0;
    ZtMpSuccession *s=zt_mp_boot_successor_begin(g,member,bank,available);if(!s)return 0;
    unsigned roster_fields=0;int ok=0;
    for(unsigned i=0;i<3600;i++){
        unsigned pad=0;
        if(zt_mp_boot_successor_roster(s)){
            unsigned phase=roster_fields++%60;
            if(phase>=30&&phase<38)pad=word(g->ram,0x1030)==successor?128:1;
        }
        int rc=zt_mp_boot_successor_field(s,pad,out);if(!rc)break;
        if(rc==2){if(word(g->head_ram,0x1030)==successor){*fields=s->fields;ok=1;}break;}
    }
    if(!ok)fprintf(stderr,"MP native successor staging failed next=%u pc=%x fault=%x info=%x injected=%u captured=%u failed=%u roster_fields=%u\n",successor,g->cpu.last_pc,g->cpu.fault_pc,g->cpu.fault_info,s->input.injected,s->input.captured,s->input.failed,roster_fields);
    zt_mp_boot_successor_free(s);return ok;
}
