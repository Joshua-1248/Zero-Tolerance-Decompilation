#include "../new/multiplayer/zt_mp_hud.h"
#include "native_quicksave_r320.h"
#include "../inventory_re12/zt_inventory_hud_r304.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152], a[65536],b[65536],world[65536],saved_a[65536],saved_b[65536],saved_world[65536];
static ZTNativeMenuVDP va,vb,again,original;
static uint32_t pa[320*224],pb[320*224],pc[320*224],combined[640*224];
static unsigned word(const uint8_t*r,unsigned o){return r[o]*256u+r[o+1];}
static void put(uint8_t*r,unsigned o,unsigned v){r[o]=(uint8_t)(v>>8);r[o+1]=(uint8_t)v;}
static void verify_map(const ZTNativeMenuVDP*v,const uint8_t*r){
    unsigned x=r[0xdec],y=r[0xdee],grid=0x7cd6+1024*r[0x1029];x=x<5?5:x>27?27:x;y=y<5?5:y>27?27:y;
    for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)assert(word(v->vram,0xc89a+128*j+2*i)==0xe347u+rom[0xe23e + world[0x7bc6+world[grid+(y-5+j)*32+x-5+i]]]);
}
static void verify_health(const ZTNativeMenuVDP*v,unsigned hp){
    unsigned addr=(word(original.vram,0xc4ca)&0x7ffu)*32u;
    unsigned pct=hp?hp-1:0;unsigned mask=pct>80?0x77777777:pct>60?0x76767676:pct>40?0x66666666:pct>20?0x65656565:0x55555555;
    unsigned rot=(mask>>4)|(mask<<28);
    for(unsigned p=0;p<2;p++)for(unsigned j=0;j<8;j++){
        unsigned src=0x16e618+32*(p?pct%10:pct/10)+j*4;
        unsigned val=((word(rom,src)<<16)|word(rom,src+2))|(j&1?rot:mask);
        assert(word(v->vram,addr+32*p+4*j)==(val>>16));assert(word(v->vram,addr+32*p+4*j+2)==(val&65535));
    }
}
static void verify_inventory(const ZTNativeMenuVDP*v,const uint8_t*r){
    for(unsigned i=0;i<5;i++){
        unsigned k=word(r,0x1036+4*i),amt=word(r,0x1038+4*i);const uint8_t*p=v->vram+0x9600+512*i;
        if(!k){for(unsigned n=0;n<512;n++)assert(!p[n]);continue;}
        unsigned off=(word(rom,0x10ac8+4*(k-1))<<16)|word(rom,0x10aca+4*(k-1));assert(!memcmp(p,rom+off,104)&&!memcmp(p+128,rom+off+128,384));
        unsigned q=(((uint16_t)(amt-1)>>8)+1)&127,u=q%10,t=q/10;
        for(unsigned j=0;j<6;j++){assert(word(p,104+4*j)==(q<10?0:word(rom,0x15a06e + (t/2)*24+(t&1)*2+4*j)));assert(word(p,106+4*j)==word(rom,0x15a06e + (u/2)*24+(u&1)*2+4*j));}
    }
}
int main(int argc,char**argv){
    assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);
    ZTR158Game *boot=calloc(1,sizeof *boot),*g=calloc(1,sizeof *g);assert(boot&&g&&!zt_r164_game_init_boot(boot,rom,sizeof rom));assert(zt_r158_game_start(boot)==ZT_R158_AT_VBLANK);assert(!zt_r325_prepare(boot,g,argv[2]));assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);zt_r158_game_stop(boot);free(boot);
    for(unsigned i=0;i<120;i++)assert(zt_r158_game_vblank(g,0,0)==ZT_R158_AT_VBLANK);
    assert(g->head_valid);memcpy(world,g->head_ram,65536);memcpy(a,world,65536);memcpy(b,world,65536);original=g->vdp;
    ZtMpCombatWorld w={.ram=world};ZtMpCombatMember ma={a,NULL,1},mb={b,NULL,1};ZtMpFrame frames[2]={0};
    put(a,0xde4,100);put(b,0xde4,17);put(a,0x1036,8);put(b,0x1036,14);put(a,0x1038,0x1000);put(b,0x1038,0x200);put(b,0xdec,12*256+128);put(b,0xdee,17*256+128);put(b,0xe04,(word(a,0xe04)+128)&511);
    memcpy(saved_a,a,65536);memcpy(saved_b,b,65536);memcpy(saved_world,world,65536);
    assert(zt_mp_hud_vdp(g,&w,&ma,0,&va)&&zt_mp_hud_vdp(g,&w,&mb,0,&vb)&&zt_mp_hud_vdp(g,&w,&ma,0,&again));assert(!memcmp(&va,&again,sizeof va));
    verify_map(&va,a);verify_map(&vb,b);verify_health(&va,100);verify_health(&vb,17);verify_inventory(&va,a);verify_inventory(&vb,b);
    for(unsigned hp=0;hp<=100;hp++){put(b,0xde4,hp);assert(zt_mp_hud_vdp(g,&w,&mb,0,&vb));verify_health(&vb,hp);}
    mb.alive=0;assert(zt_mp_hud_vdp(g,&w,&mb,0,&vb));verify_health(&vb,0);mb.alive=1;memcpy(b,saved_b,65536);
    /* Check map/marker across every cell on the current floor. */
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++){put(b,0xdec,x*256+128);put(b,0xdee,y*256+128);assert(zt_mp_hud_vdp(g,&w,&mb,x+y,&vb));verify_map(&vb,b);unsigned sat=(vb.reg[5]&0x7e)*512;unsigned count=0;uint16_t marker[4][3];int n=zt_r210_map_marker(b,rom,sizeof rom,x+y,marker);assert(n==1||n==4);while(count<5&&((word(vb.vram,sat+count*8+4)&0xff00u)==0xe400u))count++;for(int j=0;j<n;j++){unsigned o=sat+(count+(unsigned)j)*8;assert(word(vb.vram,o)==marker[j][0]&&word(vb.vram,o+4)==marker[j][1]&&word(vb.vram,o+6)==marker[j][2]);}}
    memcpy(b,saved_b,65536);
    assert(zt_mp_hud_frame(g,&w,&ma,0,pa,&frames[0])&&zt_mp_hud_frame(g,&w,&mb,0,pb,&frames[1]));assert(memcmp(pa,pb,sizeof pa));assert(zt_mp_hud_frame(g,&w,&ma,0,pc,&frames[0])&&!memcmp(pa,pc,sizeof pa));assert(zt_mp_compose(2,frames,combined,640,224,640));
    for(unsigned y=0;y<224;y++){assert(!memcmp(combined+y*640,pa+y*320,320*4));assert(!memcmp(combined+y*640+320,pb+y*320,320*4));}
    for(int zoom=-1;zoom>=-5;zoom--){assert(zt_mp_hud_frame_zoom(g,&w,&ma,0,zoom,pc,&frames[0]));unsigned changed=0;for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){if(y>=136&&y<216&&x>=104&&x<184)changed+=pa[y*320+x]!=pc[y*320+x];else assert(pa[y*320+x]==pc[y*320+x]);}assert(changed);}
    assert(zt_mp_hud_frame(g,&w,&ma,0,pc,&frames[0])&&!memcmp(pa,pc,sizeof pa));
    assert(!memcmp(a,saved_a,65536)&&!memcmp(b,saved_b,65536)&&!memcmp(world,saved_world,65536)&&!memcmp(g->head_ram,saved_world,65536)&&!memcmp(&original,&g->vdp,sizeof original));
    b[0x104b]=b[0x104a];assert(!zt_mp_hud_vdp(g,&w,&mb,0,&again)&&!memcmp(&again,&va,sizeof va));memcpy(b,saved_b,65536);b[0x1029]=(b[0x1029]+1)%16;assert(!zt_mp_hud_frame(g,&w,&mb,0,pc,&frames[0])&&!memcmp(pa,pc,sizeof pa));
    zt_r158_game_stop(g);free(g);puts("PASS 101 health values + defeated zero, 1024 native map/marker positions, independent inventory art/digits, five additional zooms, deterministic 320x224 frame composition, unchanged source and invalid-state guards");return 0;
}
