/* R184: Mega Drive Mode-5 Interlace Mode 2 8x16 tile and sprite fetches.
 * Reference: Genesis Plus GX render_bg_m5_im2 / parse_satb_m5_im2.
 * The ordinary (non-IM2) renderer is covered by R166-R183 regression tests. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *ram, unsigned at, unsigned word) {
    ram[at & 65535u] = (uint8_t)(word >> 8u);
    ram[(at+1u)&65535u] = (uint8_t)word;
}
static void solid_im2_row(ZTNativeMenuVDP *v, unsigned tile, unsigned row,
                          unsigned color) {
    memset(&v->vram[(tile*64u + row*4u) & 65535u],
           (int)((color<<4u)|color), 4u);
}
static void init(ZTNativeMenuVDP *v, int h40, int shadow) {
    zt_native_menu_vdp_reset(v);
    v->reg[1] = 0x44u;
    v->reg[2] = 0x30u; /* Plane A at C000 */
    v->reg[4] = 0x07u; /* Plane B at E000 */
    v->reg[5] = 0x20u; /* SAT at 4000 */
    v->reg[13] = 0x3fu; /* HScroll at FC00 */
    v->reg[12] = (uint8_t)(0x06u | (h40?1u:0u) | (shadow?8u:0u));
    v->reg[16] = 0u;
    /* Colors: 1=red, 2=green, 3=blue, 4=white. */
    put16(v->cram, 2u, 0x000eu);
    put16(v->cram, 4u, 0x00e0u);
    put16(v->cram, 6u, 0x0e00u);
    put16(v->cram, 8u, 0x0eeeu);
    put16(v->vram, 0xc000u, 1u);
    put16(v->vram, 0xc000u + 32u*2u, 2u); /* second 16-line cell */
    solid_im2_row(v, 1u, 0u, 1u);
    solid_im2_row(v, 1u, 1u, 2u);
    solid_im2_row(v, 1u, 2u, 3u);
    solid_im2_row(v, 1u, 15u, 4u);
    solid_im2_row(v, 2u, 0u, 2u);
    solid_im2_row(v, 2u, 1u, 1u);
    solid_im2_row(v, 3u, 0u, 4u);
    solid_im2_row(v, 3u, 1u, 3u);
    solid_im2_row(v, 3u, 15u, 2u);
}
static uint32_t color(unsigned n, int shadow) {
    static const uint32_t full[]={0,0xffff0000u,0xff00ff00u,0xff0000ffu,0xffffffffu};
    static const uint32_t dim[]={0,0xff7f0000u,0xff007f00u,0xff00007fu,0xff7f7f7fu};
    return shadow ? dim[n] : full[n];
}
static uint32_t read_pixel(ZTNativeMenuVDP *v, unsigned x, unsigned y) {
    uint32_t f[8u*20u];
    assert(zt_native_menu_vdp_frame(v,f,8u,8u,20u)==0);
    return f[y*8u+x];
}
static void assert_pixel(ZTNativeMenuVDP *v, unsigned x, unsigned y,
                         unsigned expected, int sh) {
    uint32_t actual=read_pixel(v,x,y), want=color(expected,sh);
    if(actual!=want) {
        fprintf(stderr,"IM2 pixel (%u,%u) field=%u: got %08x want %08x\n",
                x,y,v->odd_field,actual,want);
        abort();
    }
}
static void test_plane(int h40,int sh) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v)); assert(v);
    init(v,h40,sh);
    assert_pixel(v,0u,0u,1u,sh); /* field 0: first scanline of 8x16 tile */
    assert_pixel(v,0u,1u,3u,sh); /* physical row 2 */
    assert_pixel(v,0u,8u,2u,sh); /* second 16-line tile cell */
    v->odd_field=1u;
    assert_pixel(v,0u,0u,2u,sh); /* field 1 samples physical row 1 */
    assert_pixel(v,0u,7u,4u,sh); /* field 1 row 15 */
    assert_pixel(v,0u,8u,1u,sh); /* second name-table cell row 1 */
    v->odd_field=0u;
    /* Vertical scroll is added in physical 8x16-pattern lines, not doubled
     * a second time as would happen with normal 8x8 sampling. */
    put16(v->vsram,0u,1u);
    assert_pixel(v,0u,0u,2u,sh);
    put16(v->vsram,0u,0u);
    /* The vertical flip bit flips all sixteen physical scanlines. */
    put16(v->vram,0xc000u,0x1001u);
    assert_pixel(v,0u,0u,4u,sh);
    free(v);
}
static void test_window(int h40,int sh) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v)); assert(v);
    init(v,h40,sh);
    v->reg[3]=0x20u; /* Window at 8000 (H32 and H40) */
    v->reg[17]=0x80u; /* Horizontal window: to the right of column 0 */
    put16(v->vram,0x8000u,2u);
    assert_pixel(v,0u,0u,2u,sh);
    v->odd_field=1u;
    assert_pixel(v,0u,0u,1u,sh);
    free(v);
}
static void test_sprite(int h40,int sh) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v)); assert(v);
    init(v,h40,sh);
    /* 10-bit Y=256 places first physical line at zero in Mode 2. */
    put16(v->vram,0x4000u,0x0100u);
    v->vram[0x4002u]=0u; v->vram[0x4003u]=0u;
    put16(v->vram,0x4004u,0x8003u); /* high priority 16-line sprite pattern */
    put16(v->vram,0x4006u,128u); /* physical X=0 */
    assert_pixel(v,0u,0u,4u,0); /* ordinary sprite is normal intensity */
    v->odd_field=1u;
    assert_pixel(v,0u,0u,3u,0);
    v->odd_field=0u;
    v->sprite_next_line=0u;
    zt_native_menu_vdp_scan_sprites(v,1u);
    assert(v->sprite_collision==0u);
    free(v);
}
int main(void) {
    for(int h40=0;h40<=1;h40++) for(int shadow=0;shadow<=1;shadow++) {
        test_plane(h40,shadow);
        test_window(h40,shadow);
        test_sprite(h40,shadow);
    }
    puts("PASS R184 interlace mode 2 8x16 tiles, odd/even fields, scroll, window, sprites, H32/H40, shadow");
    return 0;
}
