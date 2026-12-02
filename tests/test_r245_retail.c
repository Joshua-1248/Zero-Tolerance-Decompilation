/* Diagnostic campaign-slot sweep: during parked original character selection
 * set the original level selector at FF28FC, then run unmodified original level
 * initialization and gameplay. This is not a password or campaign traversal test. */
#include "native_game_r158.h"
#include "native_present_r158.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];
static ZTR158Game g;
static unsigned selector, selected;
static void select_parked(void){
    unsigned sp=g.cpu.a[7]&65535u;
    for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2){
        if(g.ram[p]==0&&g.ram[p+1]==0&&g.ram[p+2]==0x0e&&g.ram[p+3]==0x10){g.ram[0x28fc]=(uint8_t)selector;selected=1;return;}
    }
}
static void run(int enabled){
    selected=0;
    assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;
    zt_r161_frame_set(&g.stability,1);
    int st=zt_r158_game_start(&g);
    for(unsigned i=0;i<1800&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&g)!=5;i++)st=zt_r158_game_vblank(&g,0,0);
    assert(zt_r165_game_intro_stage(&g)==5);
    assert(g.frame_interval_cycles==ZT_R158_NTSC_FRAME_CYCLES);
    
    for(unsigned i=0;i<40&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);i++){
        for(unsigned j=0;j<8&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);j++){select_parked();st=zt_r158_game_vblank(&g,0x80,0);}
        for(unsigned j=0;j<60&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);j++){select_parked();st=zt_r158_game_vblank(&g,0,0);}
    }
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&g));
    printf("selector=%02x actual=%02x selected=%u\n",selector,g.ram[0x28fc],selected);fflush(stdout);
    assert(selected&&g.ram[0x28fc]==selector);
    unsigned grid=RD32(&g.cpu,0xff1024),lev=RD16(&g.cpu,0xff1028);
    printf("floor=%u target=%u count=%u\n",lev,RD16(&g.cpu,0xff272a),RD16(&g.cpu,0xff272e));
    unsigned mapcount=0;for(unsigned i=0;i<1024;i++){unsigned prop=g.ram[0x7bc6+g.ram[(grid&65535)+i]];if((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b))mapcount++;}
    assert(!zt_r245_request_kill(&g));for(unsigned i=0;i<20&&g.r245_kill_pending;i++){st=zt_r158_game_vblank(&g,0,0);assert(st==ZT_R158_AT_VBLANK);}
    printf("status=%u active=%u dormant=%u\n",g.r245_kill_status,g.r245_kill_active,g.r245_kill_dormant);assert(g.r245_kill_status==1&&g.r245_kill_dormant==mapcount);
    for(unsigned i=0;i<360;i++){st=zt_r158_game_vblank(&g,0,0);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
    printf("remaining=%u clear=%u target=%u\n",RD16(&g.cpu,0xff272e),RD16(&g.cpu,0xff272c),RD16(&g.cpu,0xff272a));
    for(unsigned i=0;i<1024;i++){unsigned prop=g.ram[0x7bc6+g.ram[(grid&65535)+i]];assert(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b)));}
    for(unsigned a=RD32(&g.cpu,0xff24ea);a;a=RD32(&g.cpu,a))assert(RD8(&g.cpu,a+50)!=lev||(RD16(&g.cpu,a+4)&0x14)!=0x14);
    if(selector==0x10){
        unsigned xx=0,yy=0;for(unsigned y=2;y<29&&!xx;y++)for(unsigned x=2;x<28&&!xx;x++){
            unsigned p=g.ram[0x7bc6+g.ram[(grid&65535)+y*32+x]],q=g.ram[0x7bc6+g.ram[(grid&65535)+y*32+x+1]];
            if(p==0&&rom[0xe23e + q]==1){xx=x;yy=y;}
        }
        assert(xx);unsigned angle=0;for(;angle<512;angle++)if((int16_t)RD16(&g.cpu,0x8124+angle*4)==256&&RD16(&g.cpu,0x8126+angle*4)==0)break;
        assert(angle<512);printf("wall test x=%u y=%u angle=%u enabled=%d\n",xx,yy,angle,enabled);
        assert(!zt_r245_set_noclip(&g,enabled));
        WR16(&g.cpu,0xff0dec,xx*256+128);WR16(&g.cpu,0xff0dee,yy*256+128);WR16(&g.cpu,0xff0e04,angle);WR16(&g.cpu,0xff0e00,256);WR16(&g.cpu,0xff0e02,0);WR16(&g.cpu,0xff0df0,0);WR16(&g.cpu,0xff0df2,0);
        unsigned maxx=0;for(unsigned i=0;i<48;i++){st=zt_r158_game_vblank(&g,1,0);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);unsigned x=RD16(&g.cpu,0xff0dec);if(x>maxx)maxx=x;}
        printf("wall crossing max_x=%u wall_x=%u final_y=%u\n",maxx,(xx+1)*256,RD16(&g.cpu,0xff0dee));
        assert(enabled?maxx>=(xx+1)*256:maxx<(xx+1)*256);
    }
    puts("PASS R245 retail current-floor enemy removal and movement");
    zt_r158_game_stop(&g);
}
int main(int argc,char **argv){
    if(argc!=4)return 2;
    FILE*f=fopen(argv[1],"rb");if(!f)return 2;
    size_t n=fread(rom,1,sizeof rom,f);int extra=fgetc(f);fclose(f);assert(extra==EOF&&zt_test_is_exact_retail_rom(rom,n));
    selector=(unsigned)strtoul(argv[2],NULL,16);run(atoi(argv[3]));return 0;
}
