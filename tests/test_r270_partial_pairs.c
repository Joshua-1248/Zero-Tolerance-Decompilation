#define main r267_fixture_main
#include "test_r267_sprite_pairs.c"
#undef main
static void partial_setup(unsigned flip,unsigned v){
    setup(flip,v);
    for(unsigned c=8;c<12;c++){
        unsigned o=off(c,10);t.sample[o].under_valid=1;
        for(unsigned l=0;l<2;l++){
            unsigned p=63*320u+32+2*c+l,ci=l?v&15u:v>>4;
            under[p]=3;
            if(!ci){owner[p]=ZT_R221_BACKGROUND_OWNER|o;palette[p]=3;original[p]=color(3);}
        }
    }
}
static void draw270(void){unsigned changed=0;memset(out,0,sizeof out);
    assert(!zt_r270_actor_overlay_at(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));
}
static void verify(unsigned v){
    for(unsigned i=0;i<24;i++){
        unsigned old=(i/3u&1u)?v&15u:v>>4,now=i<12?v>>4:v&15u;
        assert(at(48+i)==(now?color(now):old?color(3):0));
    }
}
int main(void){
    for(unsigned flip=0;flip<2;flip++)for(unsigned v=0x02;v<=0x20;v+=0x1e){
        partial_setup(flip,v);draw270();verify(v);
        draw(1);uint32_t base[24];for(unsigned i=0;i<24;i++)base[i]=at(48+i);
        /* No provenance: new path must fall back to old. */
        for(unsigned c=8;c<12;c++)t.sample[off(c,10)].under_valid=0;
        draw(1);for(unsigned i=0;i<24;i++)base[i]=at(48+i);
        draw270();for(unsigned i=0;i<24;i++)assert(at(48+i)==base[i]);
        partial_setup(flip,v);for(unsigned c=8;c<12;c++)t.wall[off(c,10)]=1;
        draw(1);for(unsigned i=0;i<24;i++)base[i]=at(48+i);
        draw270();for(unsigned i=0;i<24;i++)assert(at(48+i)==base[i]);
        partial_setup(flip,v);for(unsigned c=8;c<12;c++)owner[63*320u+32+2*c+(!(v>>4)?0u:1u)]=UINT16_MAX;
        draw(1);for(unsigned i=0;i<24;i++)base[i]=at(48+i);
        draw270();for(unsigned i=0;i<24;i++)assert(at(48+i)==base[i]);
    }
    puts("PASS R270 partial pair relocation, both lane orders and flips, verified lower layer, foreign ownership and wall fallback");return 0;
}
