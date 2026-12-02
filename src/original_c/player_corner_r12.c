#include "player_corner_r12.h"

/* R12: readable C derived from retail 0x00DE3E..0x00E1AD.
 * This routine works on the fractional bytes of the 8.8 player position.
 * Its four branches depend on the SIGN of each fractional byte as seen by
 * TST.B (0..127 vs 128..255), not the signed 16-bit world position.
 */
static int32_t word_signed(int32_t value) {
    const uint32_t w=(uint32_t)value&0xffffu;
    return w<0x8000u?(int32_t)w:(int32_t)w-65536;
}
static int32_t arshift_word(int32_t value,unsigned bits) {
    const int32_t v=word_signed(value),factor=(int32_t)(1u<<bits);
    return v>=0?v/factor:-((-v+factor-1)/factor);
}
static uint8_t b8(int32_t x) {return (uint8_t)((uint32_t)x&255u);}
static int32_t with_frac(int32_t position,uint8_t fraction) {
    return word_signed(((uint32_t)position&0xff00u)|fraction);
}
static int matches3(uint8_t shape,uint8_t a,uint8_t b,uint8_t c) {
    return shape==a || shape==b || shape==c;
}
static int matches4(uint8_t shape,uint8_t a,uint8_t b,uint8_t c,uint8_t d) {
    return shape==a || shape==b || shape==c || shape==d;
}
/* Read four PROPERTY->SHAPE values. Reads all four before any correction;
 * in the ROM, the source tile is indexed through A1 with offsets. */
static int neighbors(const ZTMapCollisionR11 *map,int32_t base,
                     const int offsets[4],uint8_t shapes[4]) {
    unsigned i;
    if(!map||!map->grid||!map->property||!map->shape)return -1;
    for(i=0;i<4;i++) {
        const int32_t at=base+offsets[i];
        if(at<0||(size_t)at>=map->grid_length)return -1;
        shapes[i]=map->shape[map->property[map->grid[at]]];
    }
    return 0;
}
int zt_player_corner_adjust_r12(ZTPlayerDisplacementR11 *player,
                                const ZTMapCollisionR11 *map) {
    uint8_t fx,fy,edge_x,edge_y,centre,corner,k;
    int32_t x,y,base;
    int offsets[4];
    uint8_t shapes[4];
    if(!player||!map)return -1;
    x=word_signed(player->x);
    y=word_signed(player->y);
    fx=b8(x); fy=b8(y);
    /* DE3E..DE52: tile index (signed X >>8) + (Y & FF00) >>3. */
    base=arshift_word(x,8)+arshift_word((int32_t)((uint32_t)y&0xff00u),3);
    /* D4 = horizontal neighbor, D5 = vertical neighbor,
     * D6 = centre, D3 = diagonal neighbor after E216 ROM LUT. */
    offsets[0]=fx>=0x80u?1:-1;
    offsets[1]=fy>=0x80u?32:-32;
    offsets[2]=0;
    offsets[3]=offsets[0]+offsets[1];
    if(neighbors(map,base,offsets,shapes)!=0)return -1;
    edge_x=shapes[0];edge_y=shapes[1];centre=shapes[2];corner=shapes[3];

    if(fx>=0x80u && fy>=0x80u) {
        /* DE6A..DF39: bottom-right corner. */
        if(fx>=0xe0u && matches3(edge_x,1,4,5))fx=0xdf;
        if(fy>=0xe0u && matches3(edge_y,1,2,5))fy=0xdf;
        if(fx>=0xe0u && fy>=0xe0u && matches4(corner,1,2,4,5)) {
            fx=0xdf;fy=0xdf;
        }
        if(centre==2) {
            k=b8((int)fy-0x2d);
            if(fx>k)fx=k;
        } else if(centre==4) {
            k=b8((int)fx-0x2d);
            if(fy>k)fy=k;
        } else if(centre==5) {
            k=b8(0x2d-(int)fy);
            if(fx<k)fx=k;
        }
    } else if(fx>=0x80u) {
        /* DF3A..E009: top-right corner. */
        if(fx>=0xe0u && matches3(edge_x,1,4,5))fx=0xdf;
        if(fy<0x1fu && matches3(edge_y,1,3,4))fy=0x20;
        if(fx>=0xe0u && fy<0x1fu && matches4(corner,1,3,4,5)) {
            fx=0xdf;fy=0x20;
        }
        if(centre==3) {
            k=b8(0xd3-(int)fy);
            if(fx>k)fx=k;
        } else if(centre==5) {
            k=b8(0x2d-(int)fx);
            if(fy<k)fy=k;
        } else if(centre==4) {
            k=b8(0x2d+(int)fy);
            if(fx<k)fx=k;
        }
    } else if(fy>=0x80u) {
        /* E00A..E0D9: bottom-left corner. */
        if(fx<0x1fu && matches3(edge_x,1,2,3))fx=0x20;
        if(fy>=0xe0u && matches3(edge_y,1,2,5))fy=0xdf;
        if(fx<0x1fu && fy>=0xe0u && matches4(corner,1,2,3,5)) {
            fx=0x20;fy=0xdf;
        }
        if(centre==3) {
            k=b8(0xd3-(int)fx);
            if(fy>k)fy=k;
        } else if(centre==5) {
            k=b8(0x2d-(int)fy);
            if(fx<k)fx=k;
        } else if(centre==2) {
            k=b8((int)fy-0x2d);
            if(fx>k)fx=k;
        }
    } else {
        /* E0DA..E1A5: top-left corner. */
        if(fx<0x1fu && matches3(edge_x,1,2,3))fx=0x20;
        if(fy<0x1fu && matches3(edge_y,1,3,4))fy=0x20;
        if(fx<0x1fu && fy<0x1fu && matches4(corner,1,2,3,4)) {
            fx=0x20;fy=0x20;
        }
        if(centre==2) {
            k=b8((int)fx+0x2d);
            if(fy<k)fy=k;
        } else if(centre==4) {
            k=b8((int)fy+0x2d);
            if(fx<k)fx=k;
        } else if(centre==3) {
            k=b8(0xd3-(int)fx);
            if(fy>k)fy=k;
        }
    }
    /* E1A6..E1AD MOVE.B writes affect only the low byte of each WORD. */
    player->x=with_frac(x,fx);
    player->y=with_frac(y,fy);
    return 0;
}
