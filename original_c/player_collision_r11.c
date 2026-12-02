#include "player_collision_r11.h"

/* Explicit 68000 WORD wrap, arithmetic shift and NEG.W semantics. */
static int32_t w16(int32_t v) {
    const uint32_t b=(uint32_t)v & 65535u;
    return b >= 32768u ? (int32_t)b-65536 : (int32_t)b;
}
static int32_t asrw(int32_t v, unsigned n) {
    const int32_t x=w16(v), scale=(int32_t)(1u << n);
    return x>=0 ? x/scale : -((-x+scale-1)/scale);
}
static int32_t asrl(int32_t v, unsigned n) {
    const int64_t scale=(int64_t)1<<n;
    return v>=0 ? (int32_t)((int64_t)v/scale) : (int32_t)(-((-(int64_t)v+scale-1)/scale));
}
static int32_t addw(int32_t a,int32_t b){return w16(a+b);}
static int32_t muls_shift8(int32_t a,int32_t b) {
    return asrl(w16(a)*w16(b),8);
}
/* Original NEG.W;ASR.W #2;NEG.W for nonnegative values, plain ASR
 * for negative values; both intentionally wrap in WORD arithmetic. */
static int32_t decay_quarter(int32_t velocity) {
    const int32_t v=w16(velocity);
    return v<0 ? asrw(v,2) : w16(-asrw(w16(-v),2));
}

uint8_t zt_collision_shape_r11(const uint8_t shape_table[256],uint8_t code) {
    return shape_table[code];
}
void zt_collision_four_shapes_r11(const uint8_t shape_table[256],
                                  const uint8_t properties[4],
                                  uint8_t shapes[4]) {
    /* Capture source bytes first: unlike M68000 register operands, native
     * buffers may alias or partially overlap. */
    const uint8_t a=properties[0],b=properties[1],c=properties[2],d=properties[3];
    shapes[0]=zt_collision_shape_r11(shape_table,a);
    shapes[1]=zt_collision_shape_r11(shape_table,b);
    shapes[2]=zt_collision_shape_r11(shape_table,c);
    shapes[3]=zt_collision_shape_r11(shape_table,d);
}

int zt_map_probe_r11(void *context,int32_t x,int32_t y,uint8_t *out_shape) {
    const ZTMapCollisionR11 *m=(const ZTMapCollisionR11 *)context;
    int32_t tile_x,tile_y,index;
    uint8_t prop,shape;
    if(!m||!m->grid||!m->property||!m->shape||!out_shape)return -1;
    /* E1B6..E1BE: X >> 8, (Y & FF00) >> 3, summed into A1. */
    tile_x=asrw(x,8);
    tile_y=asrw((int32_t)((uint16_t)w16(y)&0xFF00u),3);
    index=tile_x+tile_y;
    if(index<0||(size_t)index>=m->grid_length)return -1;
    prop=m->property[m->grid[index]];
    if(prop==0) { *out_shape=0; return 0; }
    /* E1CC/E238 maps the property code through this exact ROM table. */
    shape=zt_collision_shape_r11(m->shape,prop);
    if(shape==0||shape>=6) { *out_shape=0; return 0; }
    if(shape==1) { *out_shape=1; return 0; }
    {
        const uint8_t xf=(uint8_t)(uint16_t)w16(x);
        const uint8_t yf=(uint8_t)(uint16_t)w16(y);
        const uint8_t y_complement=(uint8_t)(yf ^ 0xFFu);
        int free_cell=0;
        switch(shape) {
            case 2:free_cell=xf<yf;break;             /* BCS E212 */
            case 3:free_cell=xf<y_complement;break;   /* BCS E212 */
            case 4:free_cell=xf>yf;break;             /* BHI E212 */
            case 5:free_cell=xf>y_complement;break;   /* BHI E212 */
            default:return -1;
        }
        *out_shape=free_cell?0:shape;
    }
    return 0;
}

static int attempt(ZTCollisionProbeR11 callback,void *ctx,
                   const ZTPlayerDisplacementR11 *s,
                   int32_t dx,int32_t dy,uint8_t *shape) {
    /* 68000 MOVE.W and ADD.W wrap before tile queries. */
    return callback(ctx,addw(s->x,dx),addw(s->y,dy),shape);
}

ZTMoveOutcomeR11 zt_player_displacement_r11(ZTPlayerDisplacementR11 *s,
                                            ZTCollisionProbeR11 probe,
                                            void *ctx) {
    int32_t d0,d1,d2,d5,d6;
    uint8_t hit=0;
    if(!s)return ZT_R11_INVALID;
    d0=w16(s->forward_current);
    if(d0==0) {
        /* DD20..DD2E: the zero-forward path tests residual WORDs via OR.W.
         * Preserve the source's D0 value for the subsequent DD46 path. */
        d0=w16(w16(s->residual_x) | w16(s->residual_y));
        if(d0==0) {
            d0=w16(s->lateral_current);
            if(d0==0)return ZT_R11_SKIPPED;
            d1=muls_shift8(w16(-w16(s->direction_y)),d0);
            d2=muls_shift8(s->direction_x,d0);
            goto apply;
        }
    }
    /* DD46..DD6D: residual velocity decays toward zero in quarter steps. */
    s->residual_x=addw(s->residual_x,-decay_quarter(s->residual_x));
    s->residual_y=addw(s->residual_y,-decay_quarter(s->residual_y));
    d1=muls_shift8(s->direction_x,d0);
    d2=muls_shift8(s->direction_y,d0);
    d0=w16(s->lateral_current);
    if(d0!=0) {
        d1+=muls_shift8(w16(-w16(s->direction_y)),d0);
        d2+=muls_shift8(s->direction_x,d0);
    }
apply:
    d1=addw(d1,s->residual_x);
    d2=addw(d2,s->residual_y);
    if(!probe)return ZT_R11_INVALID;
    if(attempt(probe,ctx,s,d1,d2,&hit)!=0)return ZT_R11_INVALID;
    if(hit==0) {
        s->x=addw(s->x,d1);
        s->y=addw(s->y,d2);
        return ZT_R11_CONTINUE;
    }
    if(hit==1) {
        /* DE12..DE3D: solid wall -> X-only, then Y-only fallback. */
        if(attempt(probe,ctx,s,d1,0,&hit)!=0)return ZT_R11_INVALID;
        if(hit==0) {
            s->x=addw(s->x,d1);
            return ZT_R11_CONTINUE;
        }
        if(attempt(probe,ctx,s,0,d2,&hit)!=0)return ZT_R11_INVALID;
        if(hit!=0)return ZT_R11_SKIPPED;
        s->y=addw(s->y,d2);
        return ZT_R11_CONTINUE;
    }
    /* DDCA..DE11: diagonal wall -> try perpendicular partial step, then
     * remainder. This is not the same as ordinary axis-only wall-sliding. */
    d6=asrw(addw(d2,-d1),1);
    d5=w16(-d6);
    if(attempt(probe,ctx,s,d5,d6,&hit)!=0)return ZT_R11_INVALID;
    if(hit==0) {
        s->x=addw(s->x,d5);
        s->y=addw(s->y,d6);
        return ZT_R11_CONTINUE;
    }
    d1=addw(d1,-d5);
    d2=addw(d2,-d6);
    if(attempt(probe,ctx,s,d1,d2,&hit)!=0)return ZT_R11_INVALID;
    if(hit!=0)return ZT_R11_SKIPPED;
    s->x=addw(s->x,d1);
    s->y=addw(s->y,d2);
    return ZT_R11_CONTINUE;
}
