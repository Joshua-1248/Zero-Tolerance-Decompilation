/* Full-output differential fixture: compile this unchanged against R267 and R268. */
#define main r267_fixture_main
#include "test_r267_sprite_pairs.c"
#undef main
#include <inttypes.h>
static uint32_t rng=0x27b23a15u;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static uint64_t hash=UINT64_C(14695981039346656037);
static FILE *dump;
static void hash_frame(void){if(dump)assert(fwrite(out,sizeof *out,sizeof out/sizeof *out,dump)==sizeof out/sizeof *out);for(size_t i=0;i<sizeof out/sizeof *out;i++){hash^=out[i];hash*=UINT64_C(1099511628211);}}
static void populate(unsigned flip,unsigned pattern){
    setup(flip,0x26);memset(t.sample,0,sizeof t.sample);memset(raster,0,sizeof raster);memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(original,0,sizeof original);
    t.actor_stores=0;t.actor_count=2;t.actors[0]=(ZTR207Actor){0x1000,0,0,128,32,100,flip};t.actors[1]=t.actors[0];t.actors[1].art=0x1400;
    for(unsigned i=0;i<512;i++){rom[0x1000+i]=(uint8_t)((pattern==0)?0x26:((i&1u)?0x37:0x26));rom[0x1400+i]=rom[0x1000+i];}
    for(unsigned y=0;y<32;y++)for(unsigned c=0;c<128;c++){
        unsigned o=off(c,y),id=1,source=(flip?11u:4u)*32u+y;
        if(pattern==1){id=1u+(c/19u)%2u;source=(flip?15u-(c/9u)%16u:(c/9u)%16u)*32u+y;}
        if(pattern>=2){unsigned group=c/(pattern+2u);id=1u+(group+y)%2u;source=(group%16u)*32u+y;}
        unsigned value=rom[t.actors[id-1].art+source];
        raster[o]=(uint8_t)value;protect[o]=1;t.actor_stores++;
        t.sample[o]=(ZTR207ActorSample){0x2000,(uint16_t)id,(uint16_t)source,(uint8_t)value,0,0};
        if(pattern>=2&&next()%17u==0)protect[o]=3;
        if(pattern>=2&&next()%29u==0)raster[o]^=1u;
        for(unsigned l=0;l<2;l++){unsigned p=(53+y)*320u+32+2*c+l,ci=l?raster[o]&15u:raster[o]>>4;owner[p]=(pattern>=2&&next()%23u==0)?UINT16_MAX:(uint16_t)o;palette[p]=(uint8_t)ci;original[p]=color(ci);}
    }
}
int main(int argc,char **argv){
    if(argc==2){dump=fopen(argv[1],"wb");assert(dump);}
    for(unsigned flip=0;flip<2;flip++)for(unsigned pattern=0;pattern<12;pattern++){
        populate(flip,pattern);
        draw(0);hash_frame();draw(1);hash_frame();
        if(!pattern)for(unsigned y=0;y<96;y++)for(unsigned x=0;x<768;x++)assert(out[y*768u+x]==color(x<384?2:6));
    }
    if(dump)assert(!fclose(dump));
    printf("R268 differential: 48 frames / %zu pixels, hash %016" PRIx64 "\n",48u*sizeof out/sizeof *out,hash);return 0;
}
