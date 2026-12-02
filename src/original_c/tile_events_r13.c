#include "tile_events_r13.h"

/* C signed numbers represent WORD values precisely; no implementation-
 * defined unsigned->signed conversions or signed right shifts. */
static int32_t word(int32_t x) {
    uint32_t v=(uint32_t)x&65535u;
    return v>=32768u?(int32_t)v-65536:(int32_t)v;
}
static int32_t arithmetic_shift(int32_t x,unsigned n) {
    int32_t v=word(x), div=(int32_t)(1u<<n);
    return v>=0?v/div:-((-v+div-1)/div);
}
static int32_t set_low_byte(int32_t x,uint8_t low) {
    uint16_t value=(uint16_t)((uint16_t)word(x)&0xFF00u);
    return word((int32_t)((uint16_t)(value|low)));
}

int zt_tile_event_select_r13(const ZTMapCollisionR11 *map,int32_t x,
                             int32_t y,ZTTileEventSelectionR13 *out) {
    int32_t index;
    uint8_t tile,property,id;
    if(!map||!map->grid||!map->property||!out) return ZT_TILE_INVALID;
    /* 00A1DA..00A1EA: X >> 8; (Y & 0xFF00) >> 3; ADD.W. */
    index=arithmetic_shift(x,8) +
          arithmetic_shift((int32_t)((uint16_t)word(y)&0xFF00u),3);
    if(index<0||(size_t)index>=map->grid_length)return ZT_TILE_INVALID;
    tile=map->grid[index];
    property=map->property[tile];
    id=zt_tile_event_codes_r13[property];
    if(id>12u)return ZT_TILE_INVALID;
    out->cell_index=index;
    out->tile_id=tile;
    out->property=property;
    out->event_id=id;
    out->handler_pc=id?zt_tile_event_handlers_r13[id-1u]:0u;
    return 0;
}

static void damp_vertical(ZTTileEventStateR13 *s) {
    /* 00A3DE and the four A456..A4C5 handlers use ASR.W memory by
     * one bit, not an 8-bit shift. */
    s->vertical_motion=arithmetic_shift(s->vertical_motion,1);
    s->scripted_motion=0;
    s->motion_acceleration=0;
}

int zt_tile_event_apply_r13(ZTTileEventStateR13 *s,
                            const ZTTileEventSelectionR13 *e) {
    uint8_t low;
    int32_t magnitude;
    int clamped=0;
    if(!s||!e)return ZT_TILE_INVALID;
    if(e->event_id==0u)return ZT_TILE_NONE;
    if(e->event_id>12u || e->handler_pc!=zt_tile_event_handlers_r13[e->event_id-1u])
        return ZT_TILE_INVALID;
    switch(e->event_id) {
    case 1: /* 00A3DE..00A3EB */
        damp_vertical(s);
        break;
    case 3: /* 00A3EC..00A455 */
        /* NEG.W wraps at -32768, and the comparison in the 68000 uses
         * unsigned BCS on the 16-bit result. */
        magnitude=word(s->boundary_gate);
        if(magnitude<0)magnitude=word(-magnitude);
        if((uint16_t)magnitude < 24u)break;
        low=(uint8_t)(uint16_t)word(s->x);
        if(low<0x20u){s->x=set_low_byte(s->x,0x20u);clamped=1;}
        else if(low>0xDFu){s->x=set_low_byte(s->x,0xDFu);clamped=1;}
        low=(uint8_t)(uint16_t)word(s->y);
        if(low<0x20u){s->y=set_low_byte(s->y,0x20u);clamped=1;}
        else if(low>0xDFu){s->y=set_low_byte(s->y,0xDFu);clamped=1;}
        if(clamped){
            s->forward_current=0;
            s->lateral_current=0;
            s->residual_x=0;
            s->residual_y=0;
        }
        break;
    case 5: case 6: case 7: case 8: /* 00A456..00A4C5 */
        damp_vertical(s);
        if(e->event_id==5u||e->event_id==6u){
            low=(uint8_t)(uint16_t)word(s->y);
            if((e->event_id==5u && (low&0x80u)==0u)||
               (e->event_id==6u && (low&0x80u)!=0u))
                s->y=set_low_byte(s->y,0x80u);
        } else {
            low=(uint8_t)(uint16_t)word(s->x);
            if((e->event_id==7u && (low&0x80u)==0u)||
               (e->event_id==8u && (low&0x80u)!=0u))
                s->x=set_low_byte(s->x,0x80u);
        }
        break;
    default: /* 2, 4, 9, 10, 11, 12: complex original handlers */
        return ZT_TILE_NEEDS_UNTRANSLATED_HANDLER;
    }
    return ZT_TILE_APPLIED;
}

int zt_tile_event_dispatch_r13(ZTTileEventStateR13 *s,
                               const ZTMapCollisionR11 *map,
                               ZTTileEventSelectionR13 *selected) {
    ZTTileEventSelectionR13 local;
    int r;
    if(!s)return ZT_TILE_INVALID;
    r=zt_tile_event_select_r13(map,s->x,s->y,&local);
    if(r!=0)return r;
    if(selected)*selected=local;
    return zt_tile_event_apply_r13(s,&local);
}
