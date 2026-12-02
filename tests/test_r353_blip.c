/* Run R352's historical fixture plus cell-boundary and minification checks. */
#define main r352_historical_main
#include "test_r352_smooth_map.c"
#undef main
static uint32_t baseline[256*256];
int main(void){
    assert(!r352_historical_main());
    memset(&v,0,sizeof v);memset(ram,0,sizeof ram);memset(rom,0,sizeof rom);setup();
    assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));
    memcpy(baseline,world,sizeof world);
    /* Valid native plane but unrelated map origin: old stitch fails. */
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v.vram,0xc89a+y*128+x*2,0xe446);
    uint16_t live[100];for(unsigned i=0;i<100;i++)live[i]=0xe446;
    unsigned ox,oy;assert(r349_map_origin(ram,rom,0x7000,11,11,live,&ox,&oy)<95);
    assert(r352_world(ram,ram,rom,sizeof rom,&v,0,world,&markers));
    assert(!memcmp(world,baseline,sizeof world));
    /* Only one opaque texel: old nearest sampling loses it at some offsets. */
    memset(world,0,sizeof world);memset(&markers,0,sizeof markers);markers.count=1;
    markers.marker[0].dx=-64;markers.marker[0].dy=-64;
    const uint32_t ink=0xff123456;markers.marker[0].texels[2*8+2]=ink;
    unsigned cases=0,old_missed=0;
    for(unsigned c=10;c<=32;c=c==30?32:c==32?33:c+5)for(int smooth=0;smooth<=1;smooth++){
        const unsigned dims[]={37,79,157,241};
        for(unsigned d=0;d<4;d++)for(unsigned k=0;k<33;k++){
            unsigned width=dims[d],height=width-3;
            ZTR352Point pos={4096-128+k*8,4096+128-k*8};
            assert(r353_rows(world,&markers,pos,c,width,height,smooth,row,NULL));
            unsigned x0=r353_origin(pos.x,c,smooth),y0=r353_origin(pos.y,c,smooth),extent=c*256;
            unsigned found=0,old=0;
            for(unsigned y=0;y<height;y++)for(unsigned x=0;x<width;x++){
                int rx=(int)(x0+((2*x+1)*extent)/(2*width))-(int)pos.x;
                int ry=(int)(y0+((2*y+1)*extent)/(2*height))-(int)pos.y;
                old+=r352_marker_pixel(&markers,rx,ry,0)==ink;
                if(screen[y*width+x]!=ink)continue;
                found++;
                /* The output pixel footprint must overlap the world blip. */
                assert((uint64_t)(x+1)*extent>(uint64_t)(pos.x-x0)*width);
                assert((uint64_t)x*extent<(uint64_t)(pos.x-x0+32)*width);
                assert((uint64_t)(y+1)*extent>(uint64_t)(pos.y-y0)*height);
                assert((uint64_t)y*extent<(uint64_t)(pos.y-y0+32)*height);
            }
            assert(found);old_missed+=!old;cases++;
        }
    }
    assert(old_missed);
    printf("PASS %u cell-crossing renders, both modes, six zooms, four scales; old nearest lost blip in %u cases; stale plane does not change world\n",cases,old_missed);
    return 0;
}
