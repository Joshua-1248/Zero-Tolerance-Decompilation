#include "native_game_r158.h"
#include "native_present_r158.h"
#include "native_dedither_flash_r491.h"
#include "../new/multiplayer/zt_mp_boot.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game g;
static ZTNativeMenuVDP displayed,neutral_vdp;
static uint8_t rom[2097152],mask[320*224],oracle_mask[320*224],palette[320*224],under[320*224];
static uint16_t owners[320*224],layers[320*224],legacy_layers[320*224];
static uint32_t live[320*224],oracle_rgb[320*224],neutral[320*224],oldmap[320*224],newmap[320*224];
static void legacy(const ZTNativeMenuVDP *v,const uint32_t *rgb,int gameplay){
    assert(!zt_r298_dither_layers(v,legacy_layers));
    if(gameplay)zt_r474_card_text_guard(rgb,legacy_layers);
    zt_r298_dither_map(rgb,legacy_layers,320,224,oldmap);
}
int main(int argc,char **argv){
    assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
    const unsigned levels[]={0,16,32,16,16,16,16},chars[]={0,0,0,1,2,3,4};
    unsigned bad_total=0,checks=0;
    for(unsigned j=0;j<sizeof levels/sizeof *levels;j++){
        assert(zt_mp_boot_match(&g,rom,sizeof rom,levels[j],chars[j]));
        const unsigned colors[]={0,2,6,14,0xeee};
        for(unsigned k=0;k<sizeof colors/sizeof *colors;k++){
            unsigned c=colors[k];g.vdp.cram[0x7e]=(uint8_t)(c>>8);g.vdp.cram[0x7f]=(uint8_t)c;
            assert(!zt_r286_present_owned(&g,NULL,NULL,live,320,320,224,0,owners,palette,under,&displayed));
            assert(!zt_r491_dither_layers(&displayed,layers,mask));
            assert(!zt_r489_vdp_frame_owner(&displayed,oracle_rgb,owners,palette,under,oracle_mask,320,320,224));
            assert(!memcmp(live,oracle_rgb,sizeof live)&&!memcmp(mask,oracle_mask,sizeof mask));
            neutral_vdp=displayed;neutral_vdp.cram[0x7e]=neutral_vdp.cram[0x7f]=0;
            assert(!zt_native_menu_vdp_frame(&neutral_vdp,neutral,320,320,224));
            unsigned vx,vy;assert(!zt_r209_find_view(&displayed,owners,&vx,&vy));
            legacy(&displayed,live,1);size_t count=zt_r491_game_dither_map(&displayed,live,owners,1,layers,newmap);
            unsigned affected=0,bad=0,retained=0;
            for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
                if(x>=vx&&x<vx+256&&y>=vy&&y<vy+80)continue;
                unsigned i=y*320+x;
                assert((live[i]!=neutral[i])==(c!=0&&mask[i]!=0));
                if(c&&mask[i]){affected++;bad+=oldmap[i]!=0;assert(!newmap[i]);}
                else retained+=newmap[i]!=0;
            }
            if(!c)assert(!memcmp(oldmap,newmap,sizeof oldmap));
            else assert(affected&&retained&&count);
            legacy(&displayed,live,0);zt_r491_game_dither_map(&displayed,live,NULL,0,layers,newmap);assert(!memcmp(oldmap,newmap,sizeof oldmap));
            printf("level=%u char=%u CRAM=%03x coverage=%u old incorrect=%u retained=%u\n",levels[j],chars[j],c,affected,bad,retained);fflush(stdout);
            bad_total+=bad;checks++;
        }
        zt_r158_game_stop(&g);
    }
    assert(bad_total);printf("PASS %u native SP snapshots, %u legacy incorrect pixel mappings, exact index oracle, neutral and menu parity\n",checks,bad_total);return 0;
}
