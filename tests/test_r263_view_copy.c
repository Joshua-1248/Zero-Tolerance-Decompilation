/* Reconstructed R263 copy fixture; original fixture was not recovered. */
#include "../src/gui_x11.c"
#include <assert.h>
int main(void){
    enum { W=17,H=13,STRIDE=80,CW=7,CH=5 };
    uint32_t rgb[CW*CH];
    for(unsigned i=0;i<CW*CH;i++)rgb[i]=(i*1234567u)&0xffffffu;
    for(unsigned order=0;order<2;order++){
        unsigned char a[H*STRIDE],b[H*STRIDE];memset(a,0x55,sizeof a);memcpy(b,a,sizeof a);
        XImage d={.width=W,.height=H,.format=ZPixmap,.data=(char*)a,.depth=24,.bits_per_pixel=32,.bytes_per_line=STRIDE,.bitmap_unit=32,.bitmap_pad=32,.red_mask=0xff0000,.green_mask=0xff00,.blue_mask=0xff,.byte_order=order?MSBFirst:LSBFirst,.bitmap_bit_order=order?MSBFirst:LSBFirst};
        assert(XInitImage(&d));XImage ref=d;ref.data=(char*)b;
        r263_copy_complete_view(&d,rgb,3,2,CW,CH);
        for(unsigned y=0;y<CH;y++)for(unsigned x=0;x<CW;x++)XPutPixel(&ref,x+3,y+2,rgb[y*CW+x]);
        assert(!memcmp(a,b,sizeof a));
    }
    puts("PASS reconstructed R263: complete RGB copy, both byte orders, black, padded rows and untouched borders");return 0;
}
