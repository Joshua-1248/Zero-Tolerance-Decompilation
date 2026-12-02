#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace t;
static uint8_t rom[2097152],cram[128],raster[10240],protect[10240],palette[320*224],under[320*224];
static uint32_t original[320*224],base[768*240],out[768*240];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u<<16)|((i>>4)*255u/7u<<8);}
static void setup(unsigned first,unsigned end,unsigned pair){
    memset(&t,0,sizeof t);memset(rom,0,sizeof rom);memset(raster,0,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);memset(original,0,sizeof original);
    for(unsigned i=0;i<64;i++){cram[2*i+1]=(i&7u)*2u+(i>>4)*32u;}
    memset(rom+0x12ef26u,pair,512);
    for(unsigned c=first;c<end;c++){
        ZTR206WallColumn *p=&t.column[c];p->valid=p->shade_observed=1;p->segment=7;p->height256=80u*256u;p->u256=0;
        for(unsigned i=0;i<256;i++)p->shade[i]=(uint8_t)i;
        for(unsigned y=0;y<80;y++){
            unsigned o=off(c,y);t.wall[o]=1;raster[o]=(uint8_t)pair;
            for(unsigned l=0;l<2;l++){
                unsigned src=(40u+y)*320u+32u+2u*c+l,ci=l?pair&15u:pair>>4;
                owner[src]=(uint16_t)o;palette[src]=(uint8_t)ci;original[src]=color(ci);
            }
        }
    }
}
static void draw(int enhanced,uint32_t *dst){
    ZTR176WindowStats st;
#ifdef R269_PARENT
    (void)enhanced;
    assert(!zt_r225_wall_overlay_at(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,40,dst,768u*240u,768,&st));
#else
    assert(!(enhanced?zt_r269_wall_overlay_at:zt_r225_wall_overlay_at)(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,40,dst,768u*240u,768,&st));
#endif
}
static void unchanged(void){draw(0,base);draw(1,out);assert(!memcmp(base,out,sizeof out));}
int main(int argc,char **argv){
    if(argc==2&&!strcmp(argv[1],"--baseline")){
        /* Independent baseline comparison across varying source patterns,
         * dimensions, ownership holes and shade tables. */
        for(unsigned scene=0;scene<24;scene++){
            setup(0,128,0x26);
            for(unsigned c=0;c<128;c++){
                t.column[c].segment=1u+c/(1u+scene%7u);
                t.column[c].u256=(uint16_t)((c/(2u+scene%5u))%16u*256u);
                t.column[c].height256=(32u+((c+scene)%49u))*256u;
                t.column[c].height_step=256;
                if((c+scene)%11u==0)t.column[c].shade[0x26]=0x20;
                for(unsigned y=0;y<80;y++){
                    if((c*17u+y*3u+scene)%19u==0)protect[off(c,y)]=1;
                    if((c+y+scene)%31u==0)owner[(40u+y)*320u+32u+c*2u]=UINT16_MAX;
                }
            }
            for(unsigned i=0;i<512;i++)rom[0x12ef26u+i]=(uint8_t)((i*13u+scene)%255u);
            draw(0,base);assert(fwrite(base,sizeof *base,768u*240u,stdout)==768u*240u);
        }
        return 0;
    }
    setup(8,12,0x26);draw(0,base);draw(1,out);
    for(unsigned x=48;x<72;x++){
        /* Native center witnesses in old sampler; full run in new. */
        if(x%3u==1u)assert(base[121u*768u+x]==color(((x-48u)/3u&1u)?6:2));
        assert(out[121u*768u+x]==color(x<60?2:6));
    }
    /* Every unowned cell remains zero and all corrected colors original. */
    unsigned changed=0;for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned i=y*768+x;
        if(x<48||x>=72)assert(!out[i]);
        if(out[i]!=base[i]){assert(out[i]==color(2)||out[i]==color(6));changed++;}
    }assert(changed);
    /* Two equal-looking pairs from distinct segments must not be joined. */
    setup(8,10,0x26);t.column[9].segment=8;unchanged();
    setup(8,10,0x26);t.column[9].shade[255]=0;unchanged();
    setup(8,10,0x26);t.column[9].shade_observed=0;unchanged();
    setup(8,10,0x26);t.column[9].u256=256;unchanged();
    setup(8,10,0x26);t.column[9].height256=64u*256u; t.column[8].height_step=-16*256;
    /* At row 0 one column is outside the wall; no speculative correction. */
    draw(0,base);draw(1,out);assert(!memcmp(base,out,768u*3u*sizeof *out));
    setup(8,10,0x26);for(unsigned y=0;y<80;y++)protect[off(9,y)]=1;unchanged();
    setup(8,10,0x26);for(unsigned y=0;y<80;y++)t.sample[off(9,y)].id=1;unchanged();
    setup(8,10,0x26);for(unsigned y=0;y<80;y++)t.transparent[off(9,y)].id=1;unchanged();
    setup(8,10,0x26);for(unsigned y=0;y<80;y++)owner[(40u+y)*320u+32u+19u]=UINT16_MAX;unchanged();
    setup(8,10,0x26);for(unsigned y=0;y<80;y++){unsigned p=(40u+y)*320u+32u+18u;palette[p]=18;original[p]=color(18);palette[p+1]=22;original[p+1]=color(22);}unchanged();
    setup(8,10,0x26);memset(rom+0x12ef26u,0x36,512);unchanged();
    setup(8,10,0x20);unchanged();setup(8,10,0x22);unchanged();
    /* Finer vertical texture samples are not redistributed when they
     * differ from the verified native row, even when RGB is identical. */
    setup(8,12,0x26);
    for(unsigned c=8;c<12;c++)t.column[c].height256=32u*256u;
    draw(0,base);draw(1,out);
    /* Row 40 center maps to source row 33, first host sample to 32.
     * Same packed RGB is not enough to authorize changing that sample. */
    assert(!memcmp(base+120u*768u,out+120u*768u,768u*sizeof *out));
    assert(out[121u*768u+52u]!=base[121u*768u+52u]);
    /* Full-width run exercises sentinel 128 and both viewport endpoints. */
    setup(0,128,0x26);draw(1,out);for(unsigned x=0;x<768;x++)assert(out[121u*768u+x]==color(x<384?2:6));
    printf("PASS R269 verified opaque wall pairs; %u changed samples, boundaries, shade/source, ownership, transparency and full-width run\n",changed);
    return 0;
}
