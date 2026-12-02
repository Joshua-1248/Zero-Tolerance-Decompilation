/* Live native corpse callbacks, actual per-player receipt and refusal. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static unsigned quantity(ZtMpCombatMember*m,unsigned k){if(m->bank){for(unsigned i=0;i<15;i++)if(m->bank->bank.items[i].kind==k)return m->bank->bank.items[i].amount;}else{for(unsigned i=0;i<5;i++)if(word(m->ram,0x1036+4*i)==k)return word(m->ram,0x1038+4*i);}return 0;}
static ZtMpMode* start(const uint8_t*rom,unsigned env,int expanded){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);return zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);}

int main(int argc,char **argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 unsigned successes=0,refusals=0,mask=0;
 for(unsigned cb=0;cb<3;cb++)for(unsigned exp=0;exp<2;exp++)for(unsigned refuse=0;refuse<2;refuse++)for(unsigned seed=0;seed<4;seed++){
  ZtMpMode*m=start(rom,0,exp);assert(m);ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
  unsigned floor=a->ram[0x1029],x=word(a->ram,0xdec),y=word(a->ram,0xdee);unsigned slot;uint64_t gen;
  if(refuse){for(unsigned k=7;k<=10;k++)if(k!=9){if(!exp&&k!=8&&cb==0)continue;assert(zt_mp_cheat_grant(a,0,k,rom,2097152)||quantity(a,k)==word(rom,0x11240+2*k));}}
  unsigned before[15],other[15];for(unsigned k=1;k<15;k++){before[k]=quantity(a,k);other[k]=quantity(b,k);}
  assert(zt_mp_pool_allocate(w->ram,&w->life,&slot,&gen)==1);unsigned off=0x11e8+76*slot;uint8_t*r=w->ram;
  put(r,off+32,x);put(r,off+34,y);put(r,off+42,0);put(r,off+44,0);r[off+50]=floor;r[off+52]=3;r[off+31]=0;lng(r,off+6,0xff119c);lng(r,off+18,(unsigned[]){0x186b8,0x19fd2,0x1b6a2}[cb]);lng(r,6,0x1234abcd+seed*0x1234567);assert(zt_mp_pool_refresh(r,&w->life));
  ZtMpCommand c[36]={0};assert(zt_mp_mode_tick(m,c)==1);
  unsigned found=0;for(unsigned i=0;i<w->result.behavior.attack_count;i++){ZtMpActorAttackEvent*e=&w->result.behavior.attack[i];if(e->slot!=slot||e->kind!=ZT_MP_ATTACK_PICKUP)continue;found++;unsigned k=e->target_slot;assert(k==7||k==8||k==10);mask|=1u<<k;unsigned cap=word(rom,0x11240+2*k),want=before[k]+e->magnitude;if(want>cap)want=cap;
   printf("cb=%u exp=%u refuse=%u seed=%u kind=%u before=%u after=%u state=%u sound=%u\n",cb,exp,refuse,seed,k,before[k],quantity(a,k),r[off+52],e->sound);fflush(stdout);
   assert(e->peer==0&&quantity(b,k)==other[k]);if(refuse){assert(quantity(a,k)==before[k]&&r[off+52]==3&&!e->sound);refusals++;}else{assert(quantity(a,k)==want&&want>before[k]&&r[off+52]==4&&e->sound==105);successes++;}}
  if(found!=1)fprintf(stderr,"missing receipt cb=%u exp=%u refuse=%u seed=%u state=%u handgun %u -> %u laser %u -> %u grenades %u -> %u\n",cb,exp,refuse,seed,r[off+52],before[8],quantity(a,8),before[10],quantity(a,10),before[7],quantity(a,7));
  assert(found==1);zt_mp_mode_stop(m);
 }
 printf("PASS %u collected %u refused mask=%x\n",successes,refusals,mask);assert(mask==((1u<<7)|(1u<<8)|(1u<<10)));free(rom);return 0;
}
