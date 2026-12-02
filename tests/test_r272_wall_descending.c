#define main r269_fixture_main
#include "test_r269_wall_pairs.c"
#undef main
static void draw272(int newpath,uint32_t *dst){
    ZTR176WindowStats st;
    assert(!(newpath?zt_r272_wall_overlay_at:zt_r271_wall_overlay_at)(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,40,dst,768u*240u,768,&st));
}
int main(void){
    /* Descending source ramp 5.75,5.25,4.75,4.25,3.75,3.25.
     * Distinct source pairs make sawtooth reversals observable. */
    setup(8,14,0x26);
    for(unsigned c=8;c<14;c++){
        t.column[c].u256=(uint16_t)(1472u-(c-8u)*128u);
        t.column[c].u_step=-128;
        unsigned pair=c<10?0x56:c<12?0x34:0x12;
        memset(rom+0x12ef26u+(t.column[c].u256/256u)*32u,pair,32);
        for(unsigned y=0;y<80;y++){
            unsigned o=off(c,y),src=(40u+y)*320u+32u+2u*c;
            raster[o]=(uint8_t)pair;palette[src]=pair>>4;palette[src+1]=pair&15u;
            original[src]=color(pair>>4);original[src+1]=color(pair&15u);
        }
    }
    draw272(0,base);draw272(1,out);
    unsigned before=0,after=0,changed=0;
    for(unsigned x=48;x<84;x++){
        unsigned i=121u*768u+x;
        unsigned expected=6u-(x-48u)/6u;
        assert(out[i]==color(expected));
        changed+=out[i]!=base[i];
        if(x>48){before+=base[i]!=base[i-1];after+=out[i]!=out[i-1];}
    }
    assert(changed&&after==5);
    /* Occluded packed cell remains protected, neighbors use same ramp. */
    for(unsigned y=0;y<80;y++)protect[off(10,y)]=1;
    draw272(1,out);
    for(unsigned x=60;x<66;x++)assert(!out[121u*768u+x]);
    for(unsigned x=48;x<84;x++)if(x<60||x>=66)assert(out[121u*768u+x]==color(6u-(x-48u)/6u));
    /* Zero progression and segment discontinuity
     * cannot activate continuous reconstruction. */
    setup(8,14,0x26);draw272(0,base);draw272(1,out);assert(!memcmp(base,out,sizeof out));
    setup(8,10,0x26);t.column[8].u256=128;t.column[9].u256=0;t.column[8].u_step=t.column[9].u_step=-128;t.column[9].segment=8;
    draw272(0,base);draw272(1,out);assert(!memcmp(base,out,sizeof out));
    /* Forward ramp with a clipped first pair: R271 evenly splits its
     * three visible columns, while R272 uses the captured fractional phase. */
    setup(8,14,0x26);
    for(unsigned c=8;c<14;c++){
        t.column[c].u256=(uint16_t)(64u+(c-8u)*64u);t.column[c].u_step=64;
        unsigned pair=c<11?0x26:0x37;
        memset(rom+0x12ef26u+(t.column[c].u256/256u)*32u,pair,32);
        for(unsigned y=0;y<80;y++){
            unsigned o=off(c,y),src=(40u+y)*320u+32u+2u*c;
            raster[o]=(uint8_t)pair;palette[src]=pair>>4;palette[src+1]=pair&15u;
            original[src]=color(pair>>4);original[src+1]=color(pair&15u);
        }
    }
    draw272(0,base);draw272(1,out);
    unsigned phase_changes=0;
    for(unsigned x=48;x<84;x++){
        unsigned i=121u*768u+x;
        double u=.5+((x-48u+.5)/6.0-.5)*.5;
        unsigned texel=(unsigned)u;
        const unsigned expected[]={2,6,3,7};
        assert(texel<4&&out[i]==color(expected[texel]));
        phase_changes+=out[i]!=base[i];
    }
    assert(phase_changes);
    printf("PASS R272 forward clipped phase: %u samples corrected\n",phase_changes);
    printf("PASS R272 descending ramp: %u changed center-row samples; transitions %u/%u; occlusion and fallback verified\n",changed,before,after);
    return 0;
}
