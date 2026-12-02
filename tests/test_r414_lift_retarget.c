/* Retail mid-ride target changes and unattended sealed vestibules. */
#define ZT_R414_REUSE_FIXTURE
#include "test_r413_lift_stops.c"
#undef ZT_R414_REUSE_FIXTURE
static void advance(void){ZtMpCommand cmd;ZtMpTileResult res;unsigned snd;
    assert(zt_mp_bot_command_nav(world,&life,roster,1,3,0,1,rom,sizeof rom,&nav,&cmd));
    assert(zt_mp_gameplay_command(world,ram[1],rom,sizeof rom,1,&cmd,&res));
    assert(zt_mp_floor_step(world,ram[1],&snd));memcpy(ram[1]+0xe16,ram[1]+0xe12,4);
}
static int test(FILE *fp,unsigned env,unsigned low,unsigned high,unsigned vx,unsigned vy,unsigned angle,int down,unsigned scenario){
    load(fp,env);unsigned start=down?high:low,end=down?low:high,mid=down?high-1:low+1;
    place(1,start,vx,vy,angle);place(0,scenario==1?end:mid,vx,vy,angle);
    unsigned i,c,n;for(i=0;i<500;i++){advance();if(abs((int16_t)get(ram[1],0x1170))==1&&ram[1][0x1029]==start)break;}
    if(i==500)return 0;
    if(scenario==0){place(0,end,vx,vy,angle);n=trip(end,vx,vy,1500,&c);return n<1500&&c==high-low&&!unexpected_stop;}
    if(scenario==1)place(0,mid,vx,vy,angle);
    n=trip(mid,vx,vy,1500,&c);if(n>=1500||c!=1)return 0;
    if(scenario==1)return 1;
    roster[0].alive=0; /* No live target in the sealed vestibule. */
    n=trip(end,vx,vy,1500,&c);roster[0].alive=1;
    if(n>=1500)printf("abandoned end=%u floor=%u cell=%u,%u state=%d changes=%u\n",end,ram[1][0x1029],at()%32,at()/32,(int16_t)get(ram[1],0x1170),c);
    return n<1500&&c==high-low-1&&!unexpected_stop;
}
int main(int argc,char **argv){assert(argc==2);FILE *fp=fopen(argv[1],"rb");assert(fp);unsigned total=0,pass=0;
    for(int d=0;d<2;d++)for(unsigned s=0;s<3;s++){
        unsigned a=test(fp,0,3,5,29,14,128,d,s);unsigned b=test(fp,0,4,6,3,14,384,d,s);
        printf("Space Colony dir=%d scenario=%u west=%s east=%s\n",d,s,a?"PASS":"FAIL",b?"PASS":"FAIL");pass+=a+b;total+=2;
    }
    fclose(fp);printf("%u/%u retail retarget / abandoned vestibule tests\n",pass,total);return pass!=total;
}
