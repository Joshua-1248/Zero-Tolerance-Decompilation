/* Audit actual retail map geometry through R409's bot and native movement adapters.
 * The players start at actual flat staircase thresholds. No ROM bytes bundled. */
#define main r409_synthetic_main
#include "test_r409_bot_floors.c"
#undef main
static const unsigned bases[]={0x15a10a,0x160424,0x16602c};
static unsigned cls(unsigned f,unsigned c){return world[0x7bc6+world[grid(f)+c]];}
static unsigned entrance(unsigned f,unsigned c,unsigned p,int delta){
    int x=c%32,y=c/32; /* entrance is on the same side as the appropriate ramp */
    int sign=(p==23)==(delta>0)?1:-1;
    x+=sign;y+=p==23?2:-2;
    if(x<0||x>=32||y<0||y>=32)return 1024;
    unsigned e=y*32+x;return cls(f,e)==(p==23?19u:61u)?e:1024;
}
static int multi(FILE *fp,unsigned e,unsigned f,unsigned g,unsigned c,unsigned end){
    reset();rewind(fp);assert(fread(rom,1,sizeof rom,fp)==sizeof rom);unsigned b=bases[e];
    memcpy(world+0x7bc6,rom+b+6144,256);memcpy(world+grid(0),rom+b+6400,16384);
    world[0x28fc]=e*16;ram[0][0x28fc]=ram[1][0x28fc]=world[0x28fc];
    int d=g>f?1:-1;unsigned p=cls(f,c),a=entrance(f,c,p,d),z=entrance(g,end,cls(g,end),-d);assert(a<1024&&z<1024);
    place(1,f,a%32,a/32,p==23?0:256);place(0,g,z%32,z/32,0);
    unsigned ticks,changes=0,wrong=0,ok=1;
    for(ticks=0;ticks<6000;ticks++){unsigned old=ram[1][0x1029];ZtMpCommand cmd;ZtMpTileResult res;unsigned snd;
        if(!zt_mp_bot_command_nav(world,&life,roster,1,3,0,1,rom,sizeof rom,&nav,&cmd)||!zt_mp_gameplay_command(world,ram[1],rom,sizeof rom,1,&cmd,&res)||!zt_mp_floor_step(world,ram[1],&snd)){ok=0;break;}
        memcpy(ram[1]+0xe16,ram[1]+0xe12,4);if(old!=ram[1][0x1029]){changes++;wrong+=((int)ram[1][0x1029]-(int)old)!=d;}
        if(ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0)break;
    }
    int pass=ok&&!wrong&&ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0;
    printf("%s MULTI env=%u floor=%u->%u ticks=%u changes=%u wrong=%u final_floor=%u end=(%u,%u) height=%d\n",pass?"PASS":"BLOCKED",e,f,g,ticks,changes,wrong,ram[1][0x1029],at()%32,at()/32,(int16_t)get(ram[1],0x116e));
    return pass;
}
/* Real floor-5 split: the western and eastern regions communicate only
 * via another floor. Verify actual elevator motion and return to floor 5. */
static int region(FILE *fp,unsigned f,unsigned a,unsigned g,unsigned z,unsigned minlift,unsigned minstairs){
    reset();rewind(fp);assert(fread(rom,1,sizeof rom,fp)==sizeof rom);unsigned b=bases[1];
    memcpy(world+0x7bc6,rom+b+6144,256);memcpy(world+grid(0),rom+b+6400,16384);
    world[0x28fc]=ram[0][0x28fc]=ram[1][0x28fc]=16;
    place(1,f,a%32,a/32,0);place(0,g,z%32,z/32,0);
    unsigned ticks,lc=0,sc=0,ok=1;printf("REGION %u:(%u,%u) -> %u:(%u,%u) path %u",f,a%32,a/32,g,z%32,z/32,f);
    for(ticks=0;ticks<8000;ticks++){
        unsigned old=ram[1][0x1029];ZtMpCommand cmd;ZtMpTileResult res;unsigned snd;
        if(!zt_mp_bot_command_nav(world,&life,roster,1,3,0,1,rom,sizeof rom,&nav,&cmd)||!zt_mp_gameplay_command(world,ram[1],rom,sizeof rom,1,&cmd,&res)||!zt_mp_floor_step(world,ram[1],&snd)){ok=0;break;}
        memcpy(ram[1]+0xe16,ram[1]+0xe12,4);
        if(old!=ram[1][0x1029]){unsigned p=cls(old,at());if(p==23||p==63||p==71||p==79){sc++;printf(" -S-> %u",ram[1][0x1029]);}else {lc++;printf(" -L-> %u",ram[1][0x1029]);}}
        if(ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0)break;
    }
    int pass=ok&&ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0&&lc>=minlift&&sc>=minstairs;
    printf(" %s ticks=%u lifts=%u stairs=%u final=(%u,%u,%u)\n",pass?"PASS":"FAIL",ticks,lc,sc,ram[1][0x1029],at()%32,at()/32);return pass;
}
int main(int argc,char **argv){
    assert(argc==2);FILE *fp=fopen(argv[1],"rb");assert(fp);unsigned total=0,success=0;
    for(unsigned e=0;e<3;e++){for(unsigned f=0;f<16;f++){for(int d=-1;d<=1;d+=2){
        int g=(int)f+d;if(g<0||g>=16)continue;
        reset();rewind(fp);assert(fread(rom,1,sizeof rom,fp)==sizeof rom);unsigned b=bases[e];
        memcpy(world+0x7bc6,rom+b+6144,256);memcpy(world+grid(0),rom+b+6400,16384);
        world[0x28fc]=e*16;ram[0][0x28fc]=ram[1][0x28fc]=world[0x28fc];
        for(unsigned c=0;c<1024;c++){
            unsigned p=cls(f,c);if((p!=23&&p!=63)||cls(g,c)!=p)continue;
            unsigned a=entrance(f,c,p,d),z=entrance(g,c,p,-d);
            if(a>=1024||z>=1024)continue;
            memset(ram[0],0,65536);memset(ram[1],0,65536);memset(&nav,0,sizeof nav);
            ram[0][0x28fc]=ram[1][0x28fc]=world[0x28fc];
            place(1,f,a%32,a/32,p==23?0:256);place(0,g,z%32,z/32,0);
            changes=sounds=0;unsigned ticks=0,ok=1,seen=0;
            for(;ticks<600;ticks++){
                unsigned old=ram[1][0x1029];ZtMpCommand cmd;ZtMpTileResult res;unsigned snd;
                if(!zt_mp_bot_command_nav(world,&life,roster,1,3,0,1,rom,sizeof rom,&nav,&cmd)||!zt_mp_gameplay_command(world,ram[1],rom,sizeof rom,1,&cmd,&res)||!zt_mp_floor_step(world,ram[1],&snd)){ok=0;break;}
                memcpy(ram[1]+0xe16,ram[1]+0xe12,4);if(old!=ram[1][0x1029]){changes++;if(ram[1][0x1029]==g)seen=1;}
                if(seen&&ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0)break;
            }
            int pass=ok&&seen&&changes==1&&ram[1][0x1029]==g&&at()==z&&get(ram[1],0x116e)==0;
            printf("%s env=%u floor=%u->%d trigger=(%u,%u) class=%u ticks=%u changes=%u end=(%u,%u) height=%d dest=(%u,%u)\n",pass?"PASS":"FAIL",e,f,g,c%32,c/32,p,ticks,changes,at()%32,at()/32,(int16_t)get(ram[1],0x116e),z%32,z/32);total++;success+=pass;
        }
    }}}
    int repeat=multi(fp,1,0,5,4*32+7,4*32+7)+multi(fp,1,5,0,4*32+7,4*32+7);
    int extended=multi(fp,1,9,13,30*32+29,30*32+29)+multi(fp,1,13,9,30*32+29,30*32+29);
    int disconnected=multi(fp,1,0,7,4*32+7,4*32+25)+multi(fp,1,7,0,4*32+25,4*32+7);
    int long_routes=multi(fp,1,8,14,13*32+18,4*32+12)+multi(fp,1,14,8,4*32+12,13*32+18);
    printf("%d/2 repeated well routes, %d/2 extended routes, %d/2 long routes, %d/2 cross-region routes\n",repeat,extended,long_routes,disconnected);
    int detours=region(fp,5,6*32+6,5,2*32+17,1,1)+region(fp,5,2*32+17,5,6*32+6,1,1);
    int lifts=region(fp,5,29*32+4,7,29*32+4,2,0)+region(fp,7,29*32+4,5,29*32+4,2,0)+region(fp,5,29*32+27,8,29*32+27,3,0)+region(fp,8,29*32+27,5,29*32+27,3,0);
    printf("%d/2 same-floor detours, %d/4 complete retail lift trips\n",detours,lifts);
    fclose(fp);printf("%u/%u directed retail stair approaches reach opposite flat threshold\n",success,total);
    return total!=28||success!=total||repeat!=2||extended!=2||long_routes!=2||disconnected!=2||detours!=2||lifts!=4;
}
