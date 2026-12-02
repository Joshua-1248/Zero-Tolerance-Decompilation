/* Reuse the exact R247 retail route and audit, comparing all output pixels
 * with an independently compiled R259 compositor. No ROM data exported. */
#define zt_r227_actor_overlay_at compare_actor_overlay
#define main campaign_main
#include "test_r247_campaign_sprites.c"
#undef main
#undef zt_r227_actor_overlay_at
extern int zt_r227_actor_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,unsigned *);
extern int r259_ref_zt_r227_actor_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,unsigned *);
static uint32_t baseline[768*240];
static unsigned long long calls,diff;
int compare_actor_overlay(const ZTR206WallTrace *tr,const uint8_t r[10240],const uint8_t *rom_data,size_t len,const uint8_t cr[128],const uint32_t original[320*224],const uint16_t own[320*224],const uint8_t pro[10240],const uint8_t *pal,const uint8_t *un,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *dst,size_t cap,unsigned stride,unsigned *changed){
    assert(cap<=sizeof baseline/sizeof baseline[0]);
    memcpy(baseline,dst,cap*sizeof *dst);
    unsigned old_changed=0;
    assert(!r259_ref_zt_r227_actor_overlay_at(tr,r,rom_data,len,cr,original,own,pro,pal,un,fw,fh,vx,vy,baseline,cap,stride,&old_changed));
    int rc=zt_r227_actor_overlay_at(tr,r,rom_data,len,cr,original,own,pro,pal,un,fw,fh,vx,vy,dst,cap,stride,changed);
    assert(!rc);
    calls++;
    for(size_t i=0;i<cap;i++)if(baseline[i]!=dst[i])diff++;
    return rc;
}
int main(int argc,char **argv){int rc=campaign_main(argc,argv);printf("R260 A/B slot=%02x compared_overlays=%llu differing_pixels=%llu\n",selector,calls,diff);return rc;}
