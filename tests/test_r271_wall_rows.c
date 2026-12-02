#define main r269_fixture_main
#include "test_r269_wall_pairs.c"
#undef main
static void draw271(uint32_t *dst){
    ZTR176WindowStats st;
    assert(!zt_r271_wall_overlay_at(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,40,dst,768u*240u,768,&st));
}
int main(void){
    setup(8,12,0x26);
    for(unsigned c=8;c<12;c++)t.column[c].height256=32u*256u;
    draw(1,base);draw271(out);
    unsigned changed=0;
    for(unsigned x=48;x<72;x++){
        assert(out[120u*768u+x]==color(x<60?2:6));
        changed+=base[120u*768u+x]!=out[120u*768u+x];
    }
    assert(changed);
    /* The refined source row can carry different original colors. */
    rom[0x12ef26u+0]=0x37; /* row 32, second 32-row tile */
    /* All texture IDs in setup are zero: update raster to reflect source rows. */
    for(unsigned c=8;c<12;c++)for(unsigned y=0;y<80;y++){
        double h=32,top=24,v=(y+.5-top)*64/h;
        if(v>=0&&v<64&&((unsigned)v%32u)==0){
            raster[off(c,y)]=0x37;
            unsigned src=(40u+y)*320u+32u+2u*c;
            palette[src]=3;palette[src+1]=7;original[src]=color(3);original[src+1]=color(7);
        }
    }
    draw271(out);
    for(unsigned x=48;x<72;x++)assert(out[120u*768u+x]==color(x<60?3:7));
    /* An occluded column cannot split the coordinate range or be touched. */
    setup(8,12,0x26);for(unsigned y=0;y<80;y++)protect[off(9,y)]=1;
    draw271(out);
    for(unsigned x=48;x<72;x++)assert(out[121u*768u+x]==(x>=54&&x<60?0:color(x<60?2:6)));
    /* A different wall segment or shade table still creates a hard boundary. */
    setup(8,10,0x26);t.column[9].segment=8;draw(0,base);draw271(out);assert(!memcmp(base,out,sizeof out));
    setup(8,10,0x26);t.column[9].shade[255]=0;draw(0,base);draw271(out);assert(!memcmp(base,out,sizeof out));
    setup(8,10,0x20);draw(0,base);draw271(out);assert(!memcmp(base,out,sizeof out));
    printf("PASS R271 continuous wall pairs: %u previously striped finer-row pixels corrected; source colors, occlusion and boundaries verified\n",changed);
}
