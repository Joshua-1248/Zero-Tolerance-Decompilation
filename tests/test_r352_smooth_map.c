#include "native_automap_smooth_r352.h"
#include "native_enhancements_r160.h"
#include <assert.h>
#include <stdio.h>
static uint8_t ram[65536],rom[0xeb5a];
static ZTNativeMenuVDP v;
static uint32_t world[256*256],screen[400*400];
static ZTR352Markers markers;
static void w(uint8_t *p,unsigned a,unsigned n){p[a]=(uint8_t)(n>>8);p[a+1]=(uint8_t)n;}
static void l(uint8_t *p,unsigned a,unsigned n){w(p,a,n>>16);w(p,a+2,n);}
static void row(void *ctx,unsigned y,const uint32_t *pixels,unsigned width){(void)ctx;memcpy(screen+y*width,pixels,width*4u);}
static void setup(void){
    v.reg[1]=0x40;v.reg[2]=0x38;v.reg[4]=6;v.reg[12]=1;v.reg[16]=1;
    l(ram,0x1024,0xff7000);w(ram,0x0dec,16*256+73);w(ram,0x0dee,16*256+193);
    for(unsigned i=0;i<16;i++)w(v.cram,(48+i)*2,(i&7u)*2u|((i*3u)&7u)*32u|((i*5u)&7u)*512u);
    for(unsigned i=0;i<32;i++){
        ram[0x7bc6+i]=(uint8_t)i;rom[0xe23eu+i]=(uint8_t)i;
        for(unsigned j=0;j<32;j++)v.vram[(0x347u+i)*32u+j]=(uint8_t)((i*7u+j*13u)^0x93u);
    }
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)ram[0x7000+y*32+x]=(uint8_t)((x*13u+y*11u+x*y)%32u);
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v.vram,0xc89a+y*128+x*2,r342_tile(ram,rom,0x7000,11+x,11+y));
    w(rom,0xeb4a,0xe350);memset(v.vram+0x350*32,0x12,32);
}
int main(void){
    setup();assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));assert(markers.count==1);
    for(unsigned y=0;y<256;y++)for(unsigned x=0;x<256;x++)assert(world[y*256+x]==r342_texel(&v,r342_tile(ram,rom,0x7000,x/8,y/8),x%8,y%8));
    assert(markers.marker[0].dx==-64&&markers.marker[0].dy==-64);assert(markers.marker[0].texels[0]==r342_color(&v,49));
    ram[0x0eb7]=1;w(ram,0xe00,64);w(ram,0xe02,(unsigned)-64);assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));assert(markers.count==4&&markers.marker[1].dx==-32&&markers.marker[1].dy==-96);ram[0x0eb7]=0;
    assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));
    /* Visibility: use a separate source tile for an eligible actor. */
    w(ram,0x24e8,1);l(ram,0x24ea,0xff11e8);w(ram,0x11e8+4,16);w(ram,0x11e8+32,128);w(ram,0x11e8+34,128);
    memset(v.vram+0x355*32,0x11,32);
    assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));assert(world[2*256+2]==r342_color(&v,49));
    w(ram,0x11e8+4,0);assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));assert(world[2*256+2]==r342_texel(&v,r342_tile(ram,rom,0x7000,0,0),2,2));
    w(ram,0x24e8,0);l(ram,0x24ea,0);
    assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));
    ZTR352Follow f={0};r352_follow_sample(&f,(ZTR352Point){4096,4096},10,0);r352_follow_sample(&f,(ZTR352Point){4160,4032},12,1);
    assert(r352_follow_at(&f,12,0).x==4096);assert(r352_follow_at(&f,12,.5).x==4112);assert(r352_follow_at(&f,13,0).y==4064);assert(r352_follow_at(&f,14,0).x==4160);
    r352_follow_sample(&f,(ZTR352Point){6000,500},14,1);assert(r352_follow_at(&f,14,0).x==6000);
    r352_follow_sample(&f,(ZTR352Point){6001,501},16,0);assert(r352_follow_at(&f,16,0).x==6001);
    for(unsigned c=10;c<=30;c+=5){
        assert(r352_origin(0,c)==0&&r352_origin(8191,c)==(32-c)*256);
        for(unsigned pos=0;pos<8192;pos++){unsigned a=r352_origin(pos,c);assert(a+c*256<=8192);if(pos&&a>0&&a<(32-c)*256)assert(a-r352_origin(pos-1,c)==1);}
        for(unsigned d=1;d<=401;d+=7)for(unsigned origin=0;origin<=(32-c)*256;origin+=31)for(unsigned p=0;p<d;p++){
            ZTR347MapSpan a=r352_span(p,d,c,origin);assert(a.first<=a.last&&a.last<256);unsigned sum=0;for(unsigned i=a.first;i<=a.last;i++)sum+=r347_weight(a,i);assert(sum==a.hi-a.lo);
        }
        ZTR352Markers empty={0};ZTR352Point center={4096,4096};
        assert(r352_rows(world,&empty,center,c,c*8,c*8,row,NULL));unsigned o=r352_origin(center.x,c)/32;
        for(unsigned y=0;y<c*8;y++)for(unsigned x=0;x<c*8;x++)assert(screen[y*c*8+x]==world[(o+y)*256+o+x]);
        /* Moving by one original texel shifts the background by one source pixel. */
        uint32_t reference=screen[c*8+2];center.x+=32;assert(r352_rows(world,&empty,center,c,c*8,c*8,row,NULL));assert(screen[c*8+1]==reference);
        /* Player stays at the same screen coordinate while the map scrolls. */
        assert(r352_rows(world,&markers,center,c,320,320,row,NULL));uint32_t mark=screen[160*320+160];
        center.x+=17;center.y-=23;assert(r352_rows(world,&markers,center,c,320,320,row,NULL));assert(screen[160*320+160]==mark&&mark==r342_color(&v,49));
        assert(r352_rows(world,&markers,(ZTR352Point){8191,8191},c,37,31,row,NULL));
        assert(r352_rows(world,&markers,(ZTR352Point){0,0},c,37,31,row,NULL));
        const unsigned hz[]={60,120,144,240};
        for(unsigned j=0;j<4;j++){ZTR345MapClock clock={0};unsigned samples=0;for(unsigned i=0;i<hz[j];i++){uint64_t vb=(uint64_t)i*60/hz[j];ZTR346MapPlan plan=r352_plan(&clock,1,&v,vb,1,-(int)((c-10)/5));if(plan==ZT_R346_MAP_SAMPLE){samples++;zt_r345_zoom_commit(&clock,vb,1,-(int)((c-10)/5),1);}else assert(plan==ZT_R346_MAP_REUSE);}assert(samples==30);v.dma_fill_active=1;assert(r352_plan(&clock,1,&v,59,1,0)==ZT_R346_MAP_HIDDEN);v.dma_fill_active=0;assert(r352_plan(&clock,1,&v,59,1,0)==ZT_R346_MAP_SAMPLE);}
    }
    ZTR160Enhancements e;zt_r160_enhancements_defaults(&e);assert(!e.smooth_automap);e.smooth_automap=1;assert(!zt_r160_enhancements_save(&e,"/tmp/zt_r352_test_config.cfg"));zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,"/tmp/zt_r352_test_config.cfg")&&e.smooth_automap);remove("/tmp/zt_r352_test_config.cfg");
    puts("PASS all five smooth zooms, 65,536 original world texels, heading and player glyphs, sub-tile motion, edge clamping, interpolation and teleport reset, fractional spans, 30 Hz cadence, config persistence");
    return 0;
}
