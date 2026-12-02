#define main preview_main
#include "../src/multiplayer/zt_mp_preview_r393.c"
#undef main
#include <assert.h>
static int accept_event(void *u,const ZtMpActorAttackEvent *e){(void)u;(void)e;return 1;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_mp_native_effects_available());
 ZTR158Game*g=calloc(1,sizeof*g);assert(g&&zt_mp_boot_match(g,rom,2097152,16,0));
 uint8_t *r=malloc(RAM),*p=malloc(RAM);assert(r&&p);
 unsigned floor=g->head_ram[0x1029],grid=GRID+1024*floor;
 const unsigned classes[]={0x29,0x2a,0x2b,0x65,0x66,0x67,0x68,0x69,0x6a,0x6b};
 for(unsigned k=0;k<sizeof classes/sizeof *classes;k++){
    unsigned cls=classes[k],found=0;
    for(unsigned cell=0;cell<1024&&!found;cell++)if(g->head_ram[0x7bc6+g->head_ram[grid+cell]]==0x66){
      for(unsigned j=0;j<4&&!found;j++){int xx=(int)(cell%32)+(j==0?1:j==1?-1:0),yy=(int)(cell/32)+(j==2?1:j==3?-1:0);if(xx<1||xx>30||yy<1||yy>30||g->head_ram[0x7bc6+g->head_ram[grid+yy*32+xx]])continue;
       for(unsigned h=0;h<512&&!found;h+=64){memcpy(r,g->head_ram,RAM);memcpy(p,r,RAM);
        unsigned tile=r[grid+cell];r[0x7bc6+tile]=(uint8_t)cls;
        put(p,0xdec,xx*256+128);put(p,0xdee,yy*256+128);put(p,0xe04,h);
        ZtMpCombatWorld w={.ram=r};assert(zt_mp_pool_refresh(r,&w.life));
        ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){p,NULL,1};
        if(!zt_mp_spawn_enemies(&w,1,m,rom,2097152)){printf("spawn reject class=%02x cell=%u heading=%u\n",cls,cell,h);continue;}
        unsigned addr=cls<0x65?0xab0c+38*(cls-0x29):0xab7e + 38*(cls-0x65);unsigned cb=word(rom,addr)*65536+word(rom,addr+2);
        unsigned target_slot=64;for(unsigned i=0;i<w.result.spawn_count;i++)if(word(w.life.snapshot.record[w.result.spawn[i].slot],18)*65536+word(w.life.snapshot.record[w.result.spawn[i].slot],20)==cb){found=1;target_slot=w.result.spawn[i].slot;break;}
        if(!found)continue;
        printf("class=%02x cb=%06x spawned=%u",cls,cb,w.result.spawn_count);
        ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[0]=(ZtMpActorPeer){1,1,16,floor,word(p,0xdec),word(p,0xdee)};
        /* Verify a nonlethal hit on every class using its actual spawned record,
         * then restore the original fixture for the scheduling test. */
        uint8_t *hitram=malloc(RAM);assert(hitram);memcpy(hitram,r,RAM);ZtMpActorLife hitlife=w.life;
        const uint8_t *a=hitlife.snapshot.record[target_slot];unsigned before=word(a,54);
        ZtMpHitPacket packet={ZT_MP_HIT_ORDINARY,a[62],128,0,1000};ZtMpHitTarget target={0};ZtMpHitEffects effects={0};
        assert(zt_mp_hit_resolve(&hitlife,16,&packet,&target)==1&&target.slot==target_slot);
        int hitrc=zt_mp_hit_npc_world(hitram,&hitlife,&packet,&target,&effects);
        if(!hitrc)hitrc=zt_mp_native_npc_hit(hitram,&hitlife,&packet,&target,rom,2097152,&effects);
        printf(" hit=%d hp=%u->%u",hitrc,before,word(hitlife.snapshot.record[target_slot],54));free(hitram);assert(hitrc==1);
        unsigned ticks=0;for(unsigned n=1;n<=120;n++){ZtMpActorBehaviorEffects e={0};int rc=zt_mp_actor_behavior_pass_combat(r,&w.life,&w.clock,n,rom,2097152,peers,NULL,profiles,accept_event,NULL,&e);if(rc!=1)break;ticks++;}printf(" ticks=%u actors=%u\n",ticks,w.life.snapshot.count);fflush(stdout);assert(ticks==120);
       }
      }
    }
    assert(found);
 }
 zt_r158_game_stop(g);free(g);free(r);free(p);free(rom);return 0;}
