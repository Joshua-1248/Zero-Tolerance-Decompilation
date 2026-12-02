/* Synthetic cartridge text and voiced record; actual recovered radio code. */
#include "../src/multiplayer/zt_mp_gameplay.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152],ram[65536],other[65536],world[65536];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static unsigned w(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void queue(uint8_t*r,unsigned n,unsigned flags){memset(r,0,65536);r[0x15]=(uint8_t)flags;put(r,0x90e,n);for(unsigned i=0;i<n;i++){put(r,0x8ceu+4*i,1);put(r,0x8d0+4*i,0xe800);}}
static void actual_pickup(void){
    const unsigned msg=0x1e5c2,prop=0x25;
    for(unsigned j=0;j<36;j++)rom[msg+j]=(uint8_t)('A'+j%26);
    put(rom,msg+36,3);put(rom,msg+38,106);put(rom,msg+40,0xffff);
    /* $11AB4 dispatch table entry 13 is the original health handler. */
    put(rom,0x11ae2+4*13,1);put(rom,0x11ae4+4*13,0x1b7c);
    unsigned cases=0;
    for(unsigned f=0;f<16;f++)for(unsigned c=0;c<5;c++)for(unsigned flags=0;flags<4;flags++){
        memset(world,0,65536);memset(ram,0,65536);memset(other,0,65536);
        unsigned cell=0x7cd6+1024*f+12*32+12;
        world[0x28fc]=ram[0x28fc]=other[0x28fc]=16;world[cell]=201;world[0x7bc6+201]=prop;
        ram[0x15]=(uint8_t)flags;ram[0x1029]=(uint8_t)f;
        put(ram,0xdec,3200);put(ram,0xdee,3200);put(ram,0xde4,60);put(ram,0xde6,60);put(ram,0x1030,c);
        ZtMpCombatMember m={ram,NULL,1};unsigned address,sound;
        int rc=zt_mp_ground_contact(world,&m,35,rom,sizeof rom,&address,&sound);
        if(rc!=1)fprintf(stderr,"ground pickup rejected f=%u char=%u flags=%u rc=%d\n",f,c,flags,rc);
        assert(rc==1&&world[cell]==0&&address==0xff0000u+cell&&sound==106);
        assert(w(ram,0xde4)==(c==2?100:80)&&w(ram,0x90e)==1&&w(ram,0x910)==0);
        uint16_t panel[36]={0};unsigned valid=0;
        assert(zt_mp_radio_tick(ram,rom,sizeof rom,panel,&valid)&&valid&&w(ram,0x90e)==0&&w(ram,0x910)==20&&ram[0x15]==flags);
        for(unsigned j=0;j<36;j++)assert(panel[j]==0xe400u+(unsigned)(rom[msg+j]-32));
        assert(w(other,0x90e)==0&&w(other,0xde4)==0);
        assert(zt_mp_ground_contact(world,&m,35,rom,sizeof rom,&address,&sound)==0&&!address&&!sound);cases++;
    }
    printf("PASS %u native health-pickup -> next-frame radio cases, 16 floors, 5 characters, all sound/voice option pairs, no duplicate pickup\n",cases);
}
int main(void){
    const unsigned address=0x1e800;
    for(unsigned i=0;i<36;i++)rom[address+i]=(uint8_t)('A'+i%26);
    for(unsigned i=0;i<256;i++)put(rom,0x1e04c+2*i,0xe400u+i);
    put(rom,address+36,3);put(rom,address+38,105);put(rom,address+40,0xffff);
    unsigned cases=0;
    for(unsigned flags=0;flags<16;flags++)for(unsigned n=1;n<=16;n++){
        queue(ram,n,flags);queue(other,1,flags);uint16_t panel[36]={0};unsigned valid=0;
        if(!zt_mp_radio_tick(ram,rom,sizeof rom,panel,&valid)){fprintf(stderr,"radio rejected flags=%x queue=%u\n",flags,n);return 1;}
        assert(valid&&w(ram,0x90e)==n-1&&w(ram,0x910)==20&&ram[0x15]==flags);
        assert(w(other,0x90e)==1&&!w(other,0x910)&&other[0x15]==flags);
        for(unsigned i=0;i<36;i++)assert(panel[i]==0xe400u+(unsigned)(rom[address+i]-32));
        unsigned duration=(20+n-1)/n;
        for(unsigned i=0;i<duration;i++)assert(zt_mp_radio_tick(ram,rom,sizeof rom,panel,&valid));
        assert(!w(ram,0x910));for(unsigned i=0;i<36;i++)assert(panel[i]==0xe573);
        cases++;
    }
    printf("PASS %u first-notification/expiry cases, voice enabled/disabled, all queue lengths, unchanged participant options and isolated second participant\n",cases);actual_pickup();return 0;
}
