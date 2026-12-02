/* Exact R350 origin search, retained as a differential oracle. */
static inline unsigned r351_reference_origin(const uint8_t *ram,const uint8_t *rom,unsigned base,
        unsigned cx,unsigned cy,const uint16_t live[100],unsigned *ox,unsigned *oy){
    const unsigned left=r342_clamp((int)cx-2,22),top=r342_clamp((int)cy-2,22);
    const unsigned width=r342_clamp((int)cx+2,22)-left+10u;
    const unsigned height=r342_clamp((int)cy+2,22)-top+10u;
    uint16_t decoded[14][14];
    for(unsigned j=0;j<height;j++)for(unsigned i=0;i<width;i++)
        decoded[j][i]=r342_tile(ram,rom,base,left+i,top+j);
    unsigned best=0,dist=UINT32_MAX;
    *ox=cx;*oy=cy;
    for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
        unsigned x=r342_clamp((int)cx+dx,22),y=r342_clamp((int)cy+dy,22),score=0;
        unsigned d=(unsigned)(dx*dx+dy*dy);
        for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)
            score+=decoded[y-top+j][x-left+i]==live[j*10+i];
        if(score>best||(score==best&&d<dist)){best=score;dist=d;*ox=x;*oy=y;}
    }
    return best;
}
