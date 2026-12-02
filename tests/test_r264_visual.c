/* Compare actual X11 image writes against independently packed values. */
/* To reproduce the old failure, compile with -DR264_BASELINE_ONLY
 * and -DR264_GUI_SOURCE='"/absolute/path/to/R263/src/gui_x11.c"'. */
#ifndef R264_GUI_SOURCE
#define R264_GUI_SOURCE "../src/gui_x11.c"
#endif
#include R264_GUI_SOURCE
#include <assert.h>
static unsigned long reference(uint32_t c,unsigned type){
    unsigned r=(c>>16)&255u,g=(c>>8)&255u,b=c&255u;
    switch(type){
        case 0:return ((r*31u+127u)/255u<<11)|((g*63u+127u)/255u<<5)|(b*31u+127u)/255u;
        case 1:return ((r*31u+127u)/255u<<10)|((g*31u+127u)/255u<<5)|(b*31u+127u)/255u;
        case 2:return (b<<16)|(g<<8)|r;
        case 3:return ((r*1023u+127u)/255u<<20)|((g*1023u+127u)/255u<<10)|(b*1023u+127u)/255u;
        default:return c&0xffffffu;
    }
}
int main(void){
    const unsigned masks[][5]={{0xf800,0x7e0,0x1f,16,16},{0x7c00,0x3e0,0x1f,15,16},{0xff,0xff00,0xff0000,24,32},{0x3ff00000,0xffc00,0x3ff,30,32},{0xff0000,0xff00,0xff,24,32}};
    enum{W=17,H=13,STRIDE=80};uint32_t pixels[6*5];
    for(unsigned i=0;i<30;i++)pixels[i]=0xff000000u|((i*1234567u)&0xffffffu);
    pixels[0]=0;pixels[1]=0xffff0000;pixels[2]=0xff00ff00;pixels[3]=0xff0000ff;pixels[4]=0xffffffff;
    for(unsigned type=0;type<5;type++)for(unsigned byte=0;byte<2;byte++){
        unsigned char a[H*STRIDE],b[H*STRIDE];memset(a,0x55,sizeof a);memcpy(b,a,sizeof a);
        XImage d={.width=W,.height=H,.format=ZPixmap,.data=(char*)a,.depth=(int)masks[type][3],.bits_per_pixel=(int)masks[type][4],.bytes_per_line=STRIDE,.bitmap_unit=32,.bitmap_pad=32,.red_mask=masks[type][0],.green_mask=masks[type][1],.blue_mask=masks[type][2],.byte_order=byte?MSBFirst:LSBFirst,.bitmap_bit_order=byte?MSBFirst:LSBFirst};
        assert(XInitImage(&d));XImage ref=d;ref.data=(char*)b;
        uint32_t rgb[30];for(unsigned i=0;i<30;i++)rgb[i]=pixels[i]&0xffffffu;
        r263_copy_complete_view(&d,rgb,3,2,6,5);
        for(unsigned y=0;y<5;y++)for(unsigned x=0;x<6;x++){
            unsigned long expect=reference(pixels[y*6+x],type);
            XPutPixel(&ref,x+3,y+2,expect);
            assert(XGetPixel(&d,x+3,y+2)==expect);
        }
        assert(!memcmp(a,b,sizeof a));
#ifndef R264_BASELINE_ONLY
        memset(a,0x55,sizeof a);memset(b,0x55,sizeof b);
        r264_copy_scaled2(&d,pixels,6,5);
        for(unsigned y=0;y<10;y++)for(unsigned x=0;x<12;x++){
            unsigned long expect=reference(pixels[(y/2)*6+x/2],type);
            XPutPixel(&ref,x,y,expect);assert(XGetPixel(&d,x,y)==expect);
        }
        assert(!memcmp(a,b,sizeof a));
        for(unsigned c=0;c<256;c++){
            uint32_t rgb=0xff000000u|(c<<16)|((255u-c)<<8)|((c*67u)&255u);
            assert(r264_rgb_pixel(rgb,d.red_mask,d.green_mask,d.blue_mask)==reference(rgb,type));
        }
#endif
    }
    puts("PASS R264: 5 visual layouts x 2 byte orders, exact viewport/base/menu color conversion, untouched padding");
    return 0;
}
