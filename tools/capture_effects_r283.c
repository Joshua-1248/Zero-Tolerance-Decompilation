#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game g; static unsigned char rom[2097152];
static int step(int b){int st=zt_r158_game_vblank(&g,b,0);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);return st;}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1; unsigned sp=g.cpu.a[7]&65535; for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=((uint32_t)g.ram[a]<<24)|((uint32_t)g.ram[a+1]<<16)|((uint32_t)g.ram[a+2]<<8)|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static unsigned seen[4096], count;
static ZTR206WallTrace trace;
static uint8_t raster[10240],actors[10240];
static uint32_t rgb[320*224];
static uint16_t owner[320*224];
static uint8_t palette[320*224],under[320*224],cram[128];
static unsigned long long matched,changes,draws,changed_scenes;
static ZTR281Pack plain,pack;static uint32_t out[768*240],corrected[768*240];
static int test_pack;




static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static void audit281(unsigned weapon,size_t n){
    memcpy(cram,g.vdp.cram,sizeof cram);
    if(zt_r225_vdp_frame_owner(&g.vdp,rgb,owner,palette,under,320,320,224))return;
    unsigned vx,vy;
    if(zt_r209_find_view(&g.vdp,owner,&vx,&vy))return;
    matched++;
    if(test_pack){
      for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++)out[y*768u+x]=rgb[(vy+y/3u)*320u+vx+x/3u]&0xffffffu;
      memcpy(corrected,out,sizeof out);
      assert(!zt_r281_draw(&plain,&trace,raster,actors,rom,sizeof rom,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768));assert(!memcmp(out,corrected,sizeof out));
      unsigned d=zt_r281_draw(&pack,&trace,raster,actors,rom,sizeof rom,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768),changed=0;
      for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++)if(out[y*768u+x]!=corrected[y*768u+x]){
        unsigned o=off(x/6u,y/3u),src=(vy+y/3u)*320u+vx+x/3u;
        assert(trace.sample[o].id&&trace.sample[o].id<=trace.actor_count&&!(actors[o]&2u)&&!trace.transparent[o].id&&owner[src]==o&&palette[src]<64u&&(palette[src]&15u));
        unsigned art=trace.actors[trace.sample[o].id-1].art;int found=0;
        for(unsigned i=0;i<pack.count;i++)if(pack.entries[i].id==art){found=1;break;}assert(found);changed++;
      }
      assert(changed<=d);draws+=d;changes+=changed;changed_scenes+=!!changed;
    }
    
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;
        const ZTR207ActorSample *s=&trace.sample[o];
        if(!s->id||s->id>trace.actor_count||owner[src]!=o||palette[src]>=64||!(palette[src]&15))continue;
        const ZTR207Actor *a=&trace.actors[s->id-1];
        unsigned key=a->art; unsigned k=0;while(k<count&&seen[k]!=key)k++;
        if(k<count||count>=4096)continue;
        seen[count++]=key;
        printf("ART %06x shade=%06x bank=%u flip=%u geom=%d,%d,%d,%d cram=",key,s->shade,palette[src]>>4,a->flip,a->x,a->y,a->w,a->h);
        for(unsigned i=0;i<128;i++)printf("%02x",cram[i]);
        printf(" state=%u frame=%zu\n",weapon,n);
    }
    (void)n;

}
static unsigned exact, skipped;static uint64_t last;
static void world(unsigned c,unsigned n){
 const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&g);
 if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))return;
 last=s->serial;ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
 uint8_t before[65536];memcpy(before,g.ram,sizeof before);
 assert(!zt_r206_render_view_trace(&g,&p,raster,actors,&trace));
 assert(!memcmp(before,g.ram,sizeof before));assert(!memcmp(raster,s->raster,sizeof raster));exact++;
 if(zt_r208_view_matches(&g))audit281(c,n);else skipped++;
}
int main(int argc,char **argv){
 assert(argc==2||argc==4);if(argc==4){test_pack=1;assert(!zt_r281_load(&plain,argv[2])&&!plain.count);assert(!zt_r281_load(&pack,argv[3])&&pack.count);}FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 const unsigned states[]={0,2,4,7,8,10,11,12,13,14};
 for(unsigned k=0;k<sizeof states/sizeof states[0];k++){
  unsigned c=states[k];assert(rom[0x11c1c+c]==c);
  assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
  for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);
  for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);
  for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);
  assert(!zt_r165_game_set_options(&g,1,1,1,1,1));
  /* Diagnostic inventory provisioning while parked. Original renderer and weapon selection execute normally. */
  unsigned slot=g.ram[0x104a];assert(slot<5);g.ram[0x1036+slot*4]=0;g.ram[0x1037+slot*4]=c?c:1;g.ram[0x1038+slot*4]=rom[0x11240+c*2];g.ram[0x1039+slot*4]=rom[0x11241+c*2];g.ram[0x1051]=rom[0x11c1c+c];
  for(int i=0;i<90;i++)step(0);assert(g.ram[0x1050]==c);assert(!zt_r208_game_options(&g,0,1));last=0;exact=skipped=count=0;matched=changes=draws=changed_scenes=0;
  int n=0;for(;n<200&&g.ram[0x1050]==c;n++){world(c,n);step((n>=10&&n<110)||n==140||n==175?16:0);}
  fprintf(stderr,"state %02u: %d parked frames, final active=%u exact=%u VDP_audits=%llu skipped=%u writes=%llu changed=%llu changed_scenes=%llu\n",c,n,g.ram[0x1050],exact,matched,skipped,draws,changes,changed_scenes);
  zt_r158_game_stop(&g);
 }zt_r281_free(&plain);zt_r281_free(&pack);return 0;
}
