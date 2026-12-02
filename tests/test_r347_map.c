#include "native_automap_zoom_r347.h"
#include <assert.h>
#include <stdio.h>
static uint8_t ram[65536],rom[0xeb5a];
static ZTNativeMenuVDP v;
static uint32_t frame[320*224],out[ZT_R347_MAP_MAX*ZT_R347_MAP_MAX];
static void w(uint8_t *p,unsigned a,unsigned n){p[a]=(uint8_t)(n>>8);p[a+1]=(uint8_t)n;}
static void l(uint8_t *p,unsigned a,unsigned n){w(p,a,n>>16);w(p,a+2,n);}
static void setup(unsigned retail){
    memset(&v,0,sizeof v);memset(ram,0,sizeof ram);memset(rom,0,sizeof rom);
    v.reg[1]=0x40;v.reg[2]=retail?0x38:0x30;v.reg[4]=retail?6:7;v.reg[12]=1;v.reg[16]=1;
    l(ram,0x1024,0xff7000);
    for(unsigned i=0;i<16;i++)w(v.cram,(48+i)*2,(i&7u)*2u|((i*3u)&7u)*32u|((i*5u)&7u)*512u);
    for(unsigned i=0;i<32;i++){
        ram[0x7bc6+i]=(uint8_t)i;rom[0xe23eu+i]=(uint8_t)i;
        for(unsigned j=0;j<32;j++)v.vram[(0x347u+i)*32u+j]=(uint8_t)((i*7u+j*13u)^0x93u);
    }
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)ram[0x7000+y*32+x]=(uint8_t)((x*13u+y*11u+x*y)%32u);
}
static void render(unsigned px,unsigned py,int z){
    unsigned ox=r342_clamp((int)px-5,22),oy=r342_clamp((int)py-5,22),cells=zt_r347_cells(z),side=cells*8u;
    unsigned x0=r342_clamp((int)ox-(int)((cells-10)/2),32-cells),y0=r342_clamp((int)oy-(int)((cells-10)/2),32-cells);
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v.vram,0xc89a+y*128+x*2,r342_tile(ram,rom,0x7000,ox+x,oy+y));
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<80;x++)frame[(136+y)*320+104+x]=r342_texel(&v,r342_tile(ram,rom,0x7000,ox+x/8,oy+y/8),x%8,y%8);
    /* Arbitrary composed pixel, e.g. a native marker. */
    frame[140*320+107]=0xff123456u;
    memset(out,0x55,sizeof out);
    assert(zt_r347_automap(ram,rom,sizeof rom,&v,frame,320,px,py,z,out));
    for(unsigned y=0;y<side;y++)for(unsigned x=0;x<side;x++){
        unsigned mx=x0+x/8,my=y0+y/8;
        uint32_t expected=r343_in_native(mx,my,ox,oy)?frame[(136+(my-oy)*8+y%8)*320+104+(mx-ox)*8+x%8]:r342_texel(&v,r342_tile(ram,rom,0x7000,mx,my),x%8,y%8);
        assert(out[y*side+x]==expected);
    }
    for(unsigned i=side*side;i<ZT_R347_MAP_MAX*ZT_R347_MAP_MAX;i++)assert(out[i]==0x55555555u);
}
int main(void){
    int z=0;assert(zt_r347_zoom_step(z,1,0)==0);
    for(int i=1;i<=4;i++){z=zt_r347_zoom_step(z,0,1);assert(z==-i&&zt_r347_cells(z)==10u+5u*(unsigned)i);}
    z=zt_r347_zoom_step(z,0,1);assert(z==-5&&zt_r347_cells(z)==32);
    assert(zt_r347_zoom_step(z,0,1)==-5&&zt_r347_zoom_step(z,1,1)==-5);
    for(int i=4;i>=0;i--){z=zt_r347_zoom_step(z,1,0);assert(z==-i);}
    for(unsigned retail=0;retail<2;retail++){
        setup(retail);
        for(z=-1;z>=-5;z--)for(unsigned y=0;y<32;y+=3)for(unsigned x=0;x<32;x+=3)render(x,y,z);
    }
    puts("PASS 1210 full-resolution maps: every source texel and native composite matched; all five outward zooms, map edges and both VDP layouts");
    setup(1);render(16,16,-4);
    assert(!zt_r347_automap(ram,rom,sizeof rom,&v,frame,320,16,16,0,out));
    assert(!zt_r347_automap(ram,rom,sizeof rom,&v,frame,320,16,16,1,out));
    assert(!zt_r347_automap(ram,rom,sizeof rom,&v,frame,320,16,16,-6,out));
    /* Full-resolution opaque marker (including black), outside and clipped at native/map edge. */
    memset(out,0,sizeof out);w(v.cram,98,0);w(v.cram,100,0x00ee);memset(v.vram+0x354*32,0x12,32);
    r347_marker(&v,0xe354,4,6,80,80,240,out);
    assert(out[6*240+4]==0xff000000u&&out[6*240+5]==r342_color(&v,50));
    r347_marker(&v,0xe354,78,80,80,80,240,out);assert(out[80*240+78]&&out[80*240+79]&&!out[80*240+80]);
    r347_marker(&v,0xe354,239,239,80,80,240,out);assert(out[239*240+239]==0xff000000u);
    /* Preserve actor visibility and native marker transparency on all spans. */
    w(rom,0xeb4a,0xe34f);w(ram,0x24e8,1);l(ram,0x24ea,0xff11e8);w(ram,0x11e8+4,16);w(ram,0x11e8+32,128);w(ram,0x11e8+34,128);
    for(unsigned cells=15;cells<=30;cells+=5){memset(out,0,sizeof out);r347_extended_markers(ram,rom,sizeof rom,&v,0x7000,5,5,0,0,cells,out);assert(out[2*cells*8+2]==0xff000000u);}
    /* Exact box average, not maximum; no interpolation on enlargement. */
    const uint32_t checker[]={0xff000000,0xffffff00,0xffffff00,0xff000000};
    assert(zt_r347_map_pixel(checker,2,0,0,1,1)==0xff808000u);
    for(unsigned y=0;y<6;y++)for(unsigned x=0;x<6;x++)assert(zt_r347_map_pixel(checker,2,x,y,6,6)==checker[y/3*2+x/3]);
    for(unsigned side=120;side<=240;side+=40)for(unsigned d=1;d<=401;d+=5){
        for(unsigned p=0;p<d;p++){ZTR347MapSpan a=r347_span(p,d,side);unsigned sum=0;assert(a.last<side&&a.first<=a.last);for(unsigned i=a.first;i<=a.last;i++)sum+=r347_weight(a,i);assert(sum==a.hi-a.lo);}
    }
    puts("PASS original marker texels, clipping, actor eligibility, area filtering and exact integer enlargement");
    const unsigned hz[]={60,120,144,240};
    for(z=-1;z>=-5;z--)for(unsigned h=0;h<4;h++){
        ZTR345MapClock c={0};unsigned samples=0;
        for(unsigned i=0;i<hz[h];i++){uint64_t vb=(uint64_t)i*60/hz[h];ZTR346MapPlan plan=zt_r347_zoom_plan(&c,1,&v,vb,3,z);if(plan==ZT_R346_MAP_SAMPLE){samples++;zt_r345_zoom_commit(&c,vb,3,z,1);}else assert(plan==ZT_R346_MAP_REUSE);}
        assert(samples==30);v.dma_fill_active=1;assert(zt_r347_zoom_plan(&c,1,&v,59,3,z)==ZT_R346_MAP_HIDDEN);v.dma_fill_active=0;assert(zt_r347_zoom_plan(&c,1,&v,59,3,z)==ZT_R346_MAP_SAMPLE);
    }
    puts("PASS all five expanded zooms at 30 Hz; simulated 60/120/144/240 Hz presentation and cache invalidation");
}
