#include "native_host_menu_adapter.h"
#include "../src/multiplayer/zt_mp_mode.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static unsigned char *read_rom(const char *p,size_t *n){
    assert(p);FILE *f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long len=ftell(f);assert(len>0);rewind(f);*n=(size_t)len;
    unsigned char *rom=malloc(*n);assert(rom&&fread(rom,1,*n,f)==*n);fclose(f);return rom;
}
int main(int argc,char **argv){
    assert(argc==2);
    assert(zt_host_original_key(XK_z)==(1u<<ZT_PAD_A));assert(zt_host_original_key(XK_c)==(1u<<ZT_PAD_B));assert(zt_host_original_key(XK_x)==(1u<<ZT_PAD_C));
    assert(zt_host_original_key(XK_Z)==64&&zt_host_original_key(XK_C)==16&&zt_host_original_key(XK_X)==32);
    assert(zt_host_original_key(XK_Up)==1&&zt_host_original_key(XK_Down)==2&&zt_host_original_key(XK_Left)==4&&zt_host_original_key(XK_Right)==8&&zt_host_original_key(XK_Return)==128&&zt_host_original_key(XK_F12)==0);
    const char *paths[]={getenv("ZT_RETAIL_ROM"),getenv("BZT_JUNE_ROM"),argv[1]};
    ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;
    for(unsigned i=0;i<3;i++){
        size_t n;unsigned char *rom=read_rom(paths[i],&n);assert(zt_mp_mode_supports_rom(rom,n)==(i==0));
        if(i)assert(!zt_mp_mode_start(rom,n,&setup,0,0,100,1));
        else {rom[0]^=1;assert(!zt_mp_mode_supports_rom(rom,n));assert(!zt_mp_mode_start(rom,n,&setup,0,0,100,1));}
        free(rom);
    }
    assert(!zt_mp_mode_supports_rom(NULL,0));puts("PASS shared Genesis keyboard bits; retail ROM accepted; mutated retail, June and July rejected before retail match initialization");return 0;
}
