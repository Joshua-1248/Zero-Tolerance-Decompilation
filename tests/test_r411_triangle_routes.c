/* All four native triangles: only their open edges are routable. */
#define main previous_main
#include "test_r408_bot_nav.c"
#undef main
int main(void){
    static const unsigned mask[]={0,0,9,5,6,10};
    static const int dx[]={-1,1,0,0},dy[]={0,0,-1,1};
    for(unsigned s=2;s<=5;s++)for(unsigned a=0;a<4;a++)for(unsigned b=0;b<4;b++)if(a!=b){
        memset(world,0,sizeof world);memset(rom,0,sizeof rom);memset(ram,0,sizeof ram);memset(&nav,0,sizeof nav);
        memset(world+0x7cd6,1,1024);world[0x7bc7]=1;world[0x7bc6+s]=s;rom[0xe23f]=1;rom[0xe23e + s]=s;
        world[0x7cd6+cell(10,10)]=s;
        unsigned ax=10+dx[a],ay=10+dy[a],bx=10+dx[b],by=10+dy[b];
        world[0x7cd6+cell(ax,ay)]=world[0x7cd6+cell(bx,by)]=0;
        for(unsigned i=0;i<2;i++){roster[i].ram=ram[i];roster[i].alive=1;}
        place(0,bx,by);place(1,ax,ay);cmd(0);
        if((mask[s]&(1u<<a))&&(mask[s]&(1u<<b)))assert(nav.waypoint==cell(10,10)+1);
        else assert(!nav.waypoint);
    }
    puts("PASS 48 ordered triangle approach/exit combinations (8 open, 40 blocked)");
    return 0;
}
