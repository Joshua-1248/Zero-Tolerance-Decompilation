#include "zt_mp_live_audio.h"
#include <string.h>
#include <limits.h>
extern void f_0C615A(ZTCpu *);
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
/* Source thread stays parked at VBlank; only its private sound runtime
 * advances. Renderer uses the immutable head snapshot and VDP. */
int zt_mp_live_audio_init(ZtMpLiveAudio *a,ZTR158Game *g,const char *wav,int device){
    if(!a||!g||g->state!=ZT_R158_AT_VBLANK||!g->audio_ready||g->audio.wav||g->z80.fault||g->z80.program!=ZT_Z80_PROG_DRIVER||g->z80_reset||g->z80_busreq)return 0;
    if(wav&&*wav){g->audio.wav=fopen(wav,"wb");if(!g->audio.wav)return 0;uint8_t header[44]={0};if(fwrite(header,1,sizeof header,g->audio.wav)!=sizeof header){fclose(g->audio.wav);g->audio.wav=NULL;return 0;}g->audio.wav_frames=0;}
    if(device&&!zt_audio_open_device(&g->audio))fprintf(stderr,"Multiplayer audio device unavailable; synthesis remains active\n");
    *a=(ZtMpLiveAudio){.game=g};int64_t start=g->audio.rendered_mclk;if(g->z80.t*15>start)start=g->z80.t*15;
    g->audio_frame_mclk=start;g->frame_start_cycles=g->cpu.cycles;return 1;
}
static int sound_address(uint32_t addr){return (addr>=0xa00000u&&addr<0xa10000u)||(addr&~1u)==0xa11100u||(addr&~1u)==0xa11200u;}
static uint32_t read_io(ZTCpu*c,uint32_t addr,unsigned size){if(!sound_address(addr)){FAULT(c,c->last_pc,addr);return 0;}return zt_r158_io_read(c,addr,size);}
static void write_io(ZTCpu*c,uint32_t addr,uint32_t v,unsigned size){if(!sound_address(addr)){FAULT(c,c->last_pc,addr);return;}zt_r158_io_write(c,addr,v,size);}
static int batch(void *u,const ZtMpCombatSound *e,size_t n){
    ZtMpLiveAudio *a=u;ZTR158Game *g=a->game;
    for(size_t i=0;i<n;i++)if(!e[i].sound||e[i].sound>255||e[i].preempt>1||e[i].hold>65535||(!e[i].preempt&&e[i].hold))return 0;
    for(size_t i=0;i<n;i++){
        uint8_t stack[1024];memcpy(stack,g->ram+0xec00,sizeof stack);
        ZTCpu c={0};c.ram=g->ram;c.rom=g->cpu.rom;c.rom_len=g->cpu.rom_len;c.user=g;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.d[0]=e[i].sound;c.irq_at=INT64_MAX;c.step_limit=250000;c.io_read=read_io;c.io_write=write_io;
        if(e[i].preempt)memset(g->ram+0x2716,0,4);
        f_0C615A(&c);
        if(e[i].preempt){g->ram[0x2718]=(uint8_t)(e[i].hold>>8);g->ram[0x2719]=(uint8_t)e[i].hold;}
        memcpy(g->ram+0xec00,stack,sizeof stack);
        if(c.fault||c.a[7]!=0xfff000||g->z80.fault){fprintf(stderr,"MP native audio fault: sound=%u pc=%x info=%x\n",e[i].sound,c.fault_pc,c.fault_info);a->failed=1;return 0;}
        a->commands++;
    }return 1;
}
/* Run the exact native ambient stop/start calls used by the elevator
 * dispatcher. A single local sound device follows the primary Spycam
 * subject; other participants' private ambient state never drives it. */
int zt_mp_live_audio_ambient(ZtMpLiveAudio *a,unsigned desired){
    if(!a||!a->game||a->failed||desired>255)return 0;
    ZTR158Game *g=a->game;unsigned current=(unsigned)g->ram[0x2708]*256u+g->ram[0x2709];
    if(current==desired)return 1;
    if(current>255)return 0;
    uint8_t stack[1024];memcpy(stack,g->ram+0xec00,sizeof stack);
    ZTCpu c={0};c.ram=g->ram;c.rom=g->cpu.rom;c.rom_len=g->cpu.rom_len;c.user=g;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=250000;c.io_read=read_io;c.io_write=write_io;
    module_dispatch(&c,0xc62e8u,0);
    if(!c.fault&&c.a[7]==0xfff000u&&!g->z80.fault){
        c.a[7]=0xffeffc;c.a[6]=0xff8000;c.d[0]=desired;
        module_dispatch(&c,0xc6156u,0);
    }else a->failed=1;
    memcpy(g->ram+0xec00,stack,sizeof stack);
    if(c.fault||c.a[7]!=0xfff000u||g->z80.fault||a->failed){a->failed=1;fprintf(stderr,"MP ambient fault desired=%u pc=%x info=%x\n",desired,c.fault_pc,c.fault_info);return 0;}
    a->ambient_changes++;return 1;
}
int zt_mp_live_audio_tick(ZtMpLiveAudio *a,const ZtMpCombatWorld *w,unsigned subject){
    if(!a||!a->game||a->failed||!w||subject>=ZT_MP_ACTORS)return 0;
    ZTR158Game*g=a->game;
    /* Original VBlank $AB4/$ABC: decrement nonzero channel-15 hold once
     * per VBlank, before newly committed gameplay sound commands. */
    unsigned hold=(unsigned)g->ram[0x2718]*256u+g->ram[0x2719];
    if(hold){--hold;g->ram[0x2718]=(uint8_t)(hold>>8);g->ram[0x2719]=(uint8_t)hold;}
    if(w->clock.initialized&&(!a->cursor.initialized||a->cursor.tick<w->clock.last_tick)){
        if(w->radio_voice[subject].valid){g->ram[0x2716]=0;g->ram[0x2717]=(uint8_t)(w->radio_voice[subject].active!=0);}
        if(zt_mp_combat_audio_preferences(w,subject,&a->cursor,batch,a,a->mute_pain)!=1){a->failed=1;return 0;}
    }
    int64_t end=g->audio_frame_mclk+896040;ZTZ80*z=&g->z80;
    if(g->z80_busreq||g->z80_reset){a->failed=1;return 0;}
    z->until=end/15;while(z->t<z->until&&!z->fault)zt_z80_run_driver(z);
    if(z->fault){a->failed=1;return 0;}
    zt_audio_render_to(&g->audio,end);g->audio_frame_mclk=end;z->int_until=end/15+228;return 1;
}
/* Original Options bits and native music stop/start, not mixer mute. */
unsigned zt_mp_audio_options_get(const ZTR158Game *g){return g?g->ram[0x15]&3u:3u;}
int zt_mp_audio_options_set(ZTR158Game *g,unsigned flags){
    if(!g||!g->thread_started||flags>3)return 0;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK||g->cpu.rom_len!=2097152u){pthread_mutex_unlock(&g->lock);return 0;}
    unsigned old=zt_mp_audio_options_get(g);
    if(old==flags){pthread_mutex_unlock(&g->lock);return 1;}
    if((old^flags)&1u){
        if(!g->audio_ready||g->z80.program!=ZT_Z80_PROG_DRIVER||g->z80_reset||g->z80_busreq||g->z80.fault){pthread_mutex_unlock(&g->lock);return 0;}
        uint8_t stack[1024];memcpy(stack,g->ram+0xec00,sizeof stack);
        ZTCpu c={0};c.ram=g->ram;c.rom=g->cpu.rom;c.rom_len=g->cpu.rom_len;c.user=g;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=250000;c.io_read=read_io;c.io_write=write_io;
        unsigned track=zt_r164_in_gameplay(g)?((unsigned)g->ram[0x271c]*256u+g->ram[0x271d]):3u;
        if(track>3u)track=0;
        g->ram[0x15]=(uint8_t)((g->ram[0x15]&~3u)|flags);
        c.d[0]=track;module_dispatch(&c,(flags&1u)?0xc615au:0xc5dacu,0);
        memcpy(g->ram+0xec00,stack,sizeof stack);
        if(c.fault||c.a[7]!=0xfff000u||g->z80.fault){g->ram[0x15]=(uint8_t)((g->ram[0x15]&~3u)|old);pthread_mutex_unlock(&g->lock);return 0;}
    }else g->ram[0x15]=(uint8_t)((g->ram[0x15]&~3u)|flags);
    pthread_mutex_unlock(&g->lock);return 1;
}
