#define _POSIX_C_SOURCE 200809L
#include "native_quicksave_r320.h"
#include "zt_inventory_hooks_r308.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <openssl/sha.h>
#include <math.h>
#include "native_present_r158.h"
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu*);
/* Explicitly selected gameplay/clock state. No live host pointers or locks.
 * Disk encoding below binds the native chunks to this compiler and revision. */
#define GAME_FIELDS(X) \
 X(frame_interval_cycles) X(modern_prev_jump) X(modern_prev_quick_turn) \
 X(modern_quick_turn_pending) X(modern_prev_previous) X(modern_previous_pending) \
 X(modern_prev_kick) X(modern_kick_pending) X(modern_kick_phase) X(pad_th) X(pad_buttons) \
 X(vdp_dma_fill) X(z80_busreq) X(vblanks) X(io_unsupported) X(last_unsupported) \
 X(frame_start_cycles) X(vblank_handoff_pending) X(dma_vblank_deferred) X(ticks) \
 X(head_ram) X(head_vblank) X(head_pose) X(head_valid) X(last_head_cycles) X(head_seen_vblank) X(irq_pc) \
 X(z80_reset) X(audio_frame_mclk) X(z80_faults) X(z80_unknown_program) X(z80_fault_pc) X(z80_fault_info) \
 X(r213_bus_wait_cycles) X(r213_bus_wait_calls) X(r219_pass_cycles) X(r219_pass_wait) X(r219_pass_steps) \
 X(r219_head_wait) X(r219_head_steps) X(r240_armed) X(r240_game_level) X(r240_game_sp) X(r240_game_return) \
 X(r240_next_head) X(r240_paced) X(r240_missed) X(r240_idle_vblanks) X(r300_analog_turn_last) \
 X(render_snapshot) X(render_slot) X(render_serial) X(cadence_armed) X(cadence_level) X(texture_failed) X(ai_due) X(ai_dispatch) \
 X(texture_next) X(ai_next) X(texture_ticks) X(ai_ticks) X(ai_late) X(cadence_generation) \
 X(map_tiles) X(map_slot) X(map_ticks) X(map_valid) X(map_level) X(map_marker) X(marker_count) X(map_marker_mode) \
 X(r311_inventory_display) X(r312_inventory_kind) X(r312_inventory_amount) X(stability) X(modern_motion)
#define AUDIO_FIELDS(X) X(ym) X(psg) X(ym_ctl_addr) X(ym_busy_until) X(rendered_mclk) X(ym_sample_index) X(psg_next) \
 X(rs_pos) X(prev_l) X(prev_r) X(cur_l) X(cur_r) X(lp_l) X(lp_r) X(dc_l) X(dc_r) X(dcx_l) X(dcx_r)
struct ZTR320Snapshot {
 ZTR158Game *owner; /* identity only; not a serialized pointer */
 ZTCpu cpu; ZTNativeMenuVDP vdp; ZTZ80 z80; uint8_t ram[65536],zram[8192];
 ZTR158Game *fields; /* allocated zeroed scratch; only listed fields copied */
 ZTAudio audio; ZTAudioEvent *events; size_t n;
 struct zt_r305_hooks inventory; unsigned expanded;
 unsigned responsive, knockback, mute_pain, smooth, window3d; ZTR165Cheats cheats;
};
static _Thread_local ZTR158Game *boundary;
static void service(ZTR158Game *g);
void zt_r320_at_head(ZTR158Game *g){boundary=g;if(g->tick_hook)g->tick_hook(g);service(g);boundary=NULL;}
static int safe(ZTR158Game *g,const struct zt_r305_hooks **bank){
 if(!g||!g->thread_started||!pthread_equal(g->thread,pthread_self())||!g->r315_real_campaign||g->cpu.fault||g->cpu.in_irq||g->quit||g->state!=ZT_R158_RUNNING||boundary!=g||g->vdp.dma_68k_active||g->vdp.dma_68k_reading||g->render_pending||g->r229_live_active||g->texture_busy||g->r245_kill_pending||g->r367_request||g->r319_pain_scope||g->z80_trace||g->audio.wav||g->r218_profile)return 0;
 unsigned sp=g->cpu.a[7];if(sp<0xff0000u||sp>0xfffffcu||(sp&1)||memcmp(g->ram+(sp&65535),"\0\0\x0e\x14",4))return 0;
 *bank=zt_r311_current(&g->cpu);
 if(g->r311_inventory_requested){if(!*bank||(*bank)->retired||(*bank)->suspended||(*bank)->depth||(*bank)->restart_armed)return 0;}else if(*bank)return 0;
 if(!g->audio_ready||g->audio.ev_n>65536||g->audio.ev_n>g->audio.ev_cap)return 0;
 return 1;
}
void zt_r320_free(ZTR320Snapshot*s){if(s){free(s->fields);free(s->events);free(s);}}
ZTR320Snapshot *zt_r320_capture(ZTR158Game*g){
 const struct zt_r305_hooks *b;
 if(!safe(g,&b))return NULL;
 ZTR320Snapshot*s=calloc(1,sizeof *s);if(!s)return NULL;
 s->fields=calloc(1,sizeof *s->fields);if(!s->fields)goto fail;
 s->owner=g;s->cpu=g->cpu;s->cpu.ram=NULL;s->cpu.rom=NULL;s->cpu.io_read=NULL;s->cpu.io_write=NULL;s->cpu.user=NULL;s->cpu.footprint=NULL;s->cpu.irq=NULL;s->cpu.raster_hook=NULL;s->cpu.ram_write16_filter=NULL;
 s->vdp=g->vdp;s->vdp.dma_68k_reader=NULL;s->vdp.dma_68k_reader_user=NULL;
 s->z80=g->z80;s->z80.ram=NULL;memset(&s->z80.bus,0,sizeof s->z80.bus);
 memcpy(s->ram,g->ram,sizeof s->ram);memcpy(s->zram,g->z80_ram,sizeof s->zram);
 #define COPY(f) memcpy(&s->fields->f,&g->f,sizeof g->f);
 GAME_FIELDS(COPY)
 #undef COPY
 #define COPY(f) memcpy(&s->audio.f,&g->audio.f,sizeof g->audio.f);
 AUDIO_FIELDS(COPY)
 #undef COPY
 s->n=g->audio.ev_n;if(s->n){s->events=malloc(s->n*sizeof *s->events);if(!s->events)goto fail;memcpy(s->events,g->audio.ev,s->n*sizeof *s->events);}
 s->expanded=!!b;if(b){s->inventory=*b;s->inventory.cpu=NULL;if(zt_native_sync(&s->inventory.bank,s->ram,sizeof s->ram))goto fail;}
 s->responsive=g->r315_responsive_movement;s->knockback=g->disable_player_knockback;s->mute_pain=g->r319_mute_player_pain;s->cheats=g->cheats;s->smooth=g->smooth_enabled;s->window3d=g->r229_window3d;
 return s;
fail:zt_r320_free(s);return NULL;
}
static int compatible(const ZTR158Game*g,const ZTR320Snapshot*s){
 return s&&s->expanded==!!g->r311_inventory_requested&&s->responsive==g->r315_responsive_movement&&s->knockback==(unsigned)g->disable_player_knockback&&s->mute_pain==g->r319_mute_player_pain&&s->smooth==g->smooth_enabled&&s->window3d==g->r229_window3d&&s->fields->stability.enabled==g->stability.enabled&&!memcmp(&s->cheats,&g->cheats,offsetof(ZTR165Cheats,infinite_items));
}
static int apply_snapshot(ZTR158Game*g,const ZTR320Snapshot*s,const struct zt_r305_hooks*b){
 /* All allocation before mutation. The audio output thread only consumes
  * PCM; never overwrite its synchronization objects or device handles. */
 if(s->n>g->audio.ev_cap){ZTAudioEvent*p=realloc(g->audio.ev,s->n*sizeof *p);if(!p)return -1;g->audio.ev=p;g->audio.ev_cap=s->n;}
 ZTCpu c=s->cpu;c.ram=g->cpu.ram;c.rom=g->cpu.rom;c.io_read=g->cpu.io_read;c.io_write=g->cpu.io_write;c.user=g->cpu.user;c.footprint=g->cpu.footprint;c.irq=g->cpu.irq;c.raster_hook=g->cpu.raster_hook;c.ram_write16_filter=g->cpu.ram_write16_filter;g->cpu=c;
 ZTZ80Bus bus=g->z80.bus;g->vdp=s->vdp;g->z80=s->z80;g->z80.ram=g->z80_ram;g->z80.bus=bus;
 memcpy(g->ram,s->ram,sizeof s->ram);memcpy(g->z80_ram,s->zram,sizeof s->zram);
 #define COPY(f) memcpy(&g->f,&s->fields->f,sizeof g->f);
 GAME_FIELDS(COPY)
 #undef COPY
 #define COPY(f) memcpy(&g->audio.f,&s->audio.f,sizeof g->audio.f);
 AUDIO_FIELDS(COPY)
 #undef COPY
 if(s->n)memcpy(g->audio.ev,s->events,s->n*sizeof *s->events);
 g->audio.ev_n=s->n;
 pthread_mutex_lock(&g->audio.lock);g->audio.rd=g->audio.wr;pthread_mutex_unlock(&g->audio.lock);
 if(b){struct zt_r305_hooks *live=(struct zt_r305_hooks*)b;*live=s->inventory;live->cpu=&g->cpu;}
 /* The live trace is derived from the old timeline. Never retain it. */
 zt_r229_trace_destroy(g);
 memset(&g->r322_inventory_fault,0,sizeof g->r322_inventory_fault);
 return 0;
}
int zt_r320_restore(ZTR158Game*g,const ZTR320Snapshot*s){
 const struct zt_r305_hooks*b;
 if(!s||!safe(g,&b)||s->owner!=g||s->expanded!=!!b||s->cpu.a[7]!=g->cpu.a[7]||!compatible(g,s))return -1;
 return apply_snapshot(g,s,b);
}

/* R324 disk format: explicitly selected, pointer-free chunks. Native ABI is
 * intentional: the exact compiler/revision tag and field sizes must match.
 * This is a local trusted save, not an interchange format. SHA detects
 * corruption, not hostile authorship. No host pointer is read from disk. */
#define SAVE_MAX (2u*1024u*1024u)
#define CPU_FIELDS(X) X(d) X(a) X(usp) X(x) X(n) X(z) X(v) X(cf) X(rom_len) X(fault) X(fault_pc) X(fault_info) X(last_pc) X(steps) X(step_limit) X(cycles) X(irq_at) X(imask) X(irq_level) X(in_irq) X(raster_at)
#define Z80_FIELDS(X) X(a) X(f) X(b) X(c) X(d) X(e) X(h) X(l) X(a_) X(f_) X(b_) X(c_) X(d_) X(e_) X(h_) X(l_) X(ix) X(iy) X(sp) X(pc) X(i) X(r) X(iff1) X(iff2) X(im) X(ei_delay) X(halted) X(t) X(until) X(int_until) X(bank) X(bank_shift) X(program) X(fault) X(fault_pc) X(fault_info)
#define INV_FIELDS(X) X(bank) X(next) X(previous) X(pickup) X(debit) X(sat) X(depth) X(direction) X(saved) X(restored) X(suspended) X(exports) X(restores) X(owner) X(world) X(death) X(successor) X(deaths) X(retired) X(restart_armed) X(gameovers) X(restarts) X(fresh)
static const char save_tag[]="ZTQUICK-R324-v1|" __VERSION__ "|" 
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 "LE";
#else
 "BE";
#endif
struct buffer {uint8_t *data;size_t pos,len;int reading,bad;};
static void field(struct buffer*b,void*p,size_t n){
 if(b->bad||n>b->len-b->pos){b->bad=1;return;}
 if(b->reading)memcpy(p,b->data+b->pos,n);else memcpy(b->data+b->pos,p,n);
 b->pos+=n;
}
/* R326: permit the exact tested peer ABI on Linux x86-64 LE only.
 * Keep writing the original tag for backward compatibility. */
static int transfer_tag(struct buffer *b){
 if(!b->reading){char tag[sizeof save_tag];memcpy(tag,save_tag,sizeof tag);field(b,tag,sizeof tag);return b->bad?-1:0;}
 size_t remain=b->len-b->pos;
 const uint8_t *start=b->data+b->pos;
 const uint8_t *end=memchr(start,0,remain<256?remain:256);
 if(!end)return -1;
 size_t n=(size_t)(end-start)+1;
 if(n==sizeof save_tag&&!memcmp(start,save_tag,n)){b->pos+=n;return 0;}
#if defined(__x86_64__) && defined(__linux__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
 static const char gcc_tag[]="ZTQUICK-R324-v1|14.2.0|LE";
 static const char clang_tag[]="ZTQUICK-R324-v1|Clang 17.0.0 (https://github.com/swiftlang/llvm-project.git 10999b6d034fe318f3d56c83bddb6572593a8bb0)|LE";
 if((!strcmp(save_tag,gcc_tag)&&n==sizeof clang_tag&&!memcmp(start,clang_tag,n))||
    (!strcmp(save_tag,clang_tag)&&n==sizeof gcc_tag&&!memcmp(start,gcc_tag,n))){b->pos+=n;return 0;}
#endif
 return -1;
}
static int transfer(struct buffer*b,ZTR320Snapshot*s,const uint8_t romhash[32]){
 uint8_t id[32];memcpy(id,romhash,32);
 if(transfer_tag(b))return -1;
 field(b,id,sizeof id);
 if(b->bad||memcmp(id,romhash,32))return -1;
 /* Selected chunks and their byte sizes, rather than raw owning structs. */
 #define F(obj,f) field(b,&(obj)->f,sizeof (obj)->f)
 #define C(f) F(&s->cpu,f);
 CPU_FIELDS(C)
 #undef C
 #define C(f) F(&s->z80,f);
 Z80_FIELDS(C)
 #undef C
 field(b,&s->vdp,offsetof(ZTNativeMenuVDP,dma_68k_reader));
 field(b,&s->vdp.dma_fill_active,sizeof s->vdp-offsetof(ZTNativeMenuVDP,dma_fill_active));
 F(s,ram);F(s,zram);
 #define C(f) F(s->fields,f);
 GAME_FIELDS(C)
 #undef C
 #define C(f) F(&s->audio,f);
 AUDIO_FIELDS(C)
 #undef C
 F(s,expanded);F(s,responsive);F(s,knockback);F(s,mute_pain);F(s,smooth);F(s,window3d);F(s,cheats.infinite_health);F(s,cheats.infinite_ammo);F(s,cheats.invincibility);F(s,cheats.no_clip);
 if(b->bad||s->expanded>1)return -1;
 if(s->expanded){
 #define C(f) F(&s->inventory,f);
 INV_FIELDS(C)
 #undef C
 }
 uint32_t count=(uint32_t)s->n;field(b,&count,sizeof count);
 if(b->bad||count>65536)return -1;
 if(b->reading){s->n=count;if(count){s->events=calloc(count,sizeof *s->events);if(!s->events)return -1;}}
 for(unsigned i=0;i<count;i++){F(&s->events[i],t);F(&s->events[i],kind);F(&s->events[i],port);F(&s->events[i],value);}
 #undef F
 return b->bad?-1:0;
}
static int snapshot_valid(ZTR320Snapshot*s){
 unsigned sp=s->cpu.a[7];
 /* Reject impossible option values even with a valid file checksum. */
 if(s->expanded>1||s->responsive>1||s->knockback>1||s->mute_pain>1||s->smooth>1||s->window3d>1|| (unsigned)s->fields->stability.enabled>1|| (unsigned)s->cheats.infinite_health>1||(unsigned)s->cheats.infinite_ammo>1||(unsigned)s->cheats.invincibility>1||(unsigned)s->cheats.no_clip>1)return 0;
 if(sp<0xff0000u||sp>0xfffffcu||(sp&1)||memcmp(s->ram+(sp&65535),"\0\0\x0e\x14",4)||s->ram[0x28fc]>=48||s->ram[0x1030]||s->ram[0x1031]>=5||s->cpu.fault||s->cpu.in_irq||s->cpu.rom_len!=2097152||s->cpu.imask>7||s->cpu.cycles<0||s->cpu.cycles>INT64_MAX/32||s->cpu.steps>s->cpu.step_limit||s->vdp.dma_68k_active||s->vdp.dma_68k_reading||s->vdp.fifo_count>4||s->vdp.fifo_head>3||s->vdp.fifo_index>3||s->z80.program<0||s->z80.program>2||s->z80.fault||s->fields->render_slot>2||s->fields->head_valid<1||s->fields->head_valid>2||s->fields->marker_count>4||s->fields->stability.frame_cycles<1||s->fields->stability.frame_cycles>ZT_R161_MAX_CYCLES||!isfinite(s->audio.rs_pos))return 0;
 if(s->expanded&&(s->inventory.depth||s->inventory.suspended||s->inventory.retired||s->inventory.restart_armed||zt_native_sync(&s->inventory.bank,s->ram,sizeof s->ram)))return 0;
 for(size_t i=0;i<s->n;i++)if(s->events[i].kind>1||s->events[i].port>3)return 0;
 return 1;
}
int zt_r324_save(ZTR158Game*g,const char*path){
 if(!path)return -1;
 ZTR320Snapshot*s=zt_r320_capture(g);if(!s)return -1;
 if(!snapshot_valid(s)){zt_r320_free(s);return -1;}
 uint8_t *data=malloc(SAVE_MAX),romhash[32];int rc=-1;
 if(!data)goto end;
 SHA256(g->cpu.rom,g->cpu.rom_len,romhash);
 struct buffer b={data,0,SAVE_MAX-32,0,0};if(transfer(&b,s,romhash))goto end;
 SHA256(data,b.pos,data+b.pos);b.pos+=32;
 size_t len=strlen(path);if(len>4000)goto end;
 char tmp[4096];snprintf(tmp,sizeof tmp,"%s.tmp.XXXXXX",path);
 int fd=mkstemp(tmp);if(fd<0)goto end;
 FILE*f=fdopen(fd,"wb");if(!f){close(fd);unlink(tmp);goto end;}
 int ok=fwrite(data,1,b.pos,f)==b.pos&&fflush(f)==0&&fsync(fd)==0;
 if(fclose(f))ok=0;
 if(ok&&rename(tmp,path)==0)rc=0;else unlink(tmp);
end:free(data);zt_r320_free(s);return rc;
}
static ZTR320Snapshot *read_snapshot(ZTR158Game*g,const char*path){
 if(!path||!g)return NULL;
 int fd=open(path,O_RDONLY|O_NOFOLLOW|O_NONBLOCK);if(fd<0)return NULL;
 struct stat st;if(fstat(fd,&st)||!S_ISREG(st.st_mode)||st.st_size<32||st.st_size>SAVE_MAX){close(fd);return NULL;}
 size_t len=(size_t)st.st_size;uint8_t *data=malloc(len);if(!data){close(fd);return NULL;}
 FILE*f=fdopen(fd,"rb");if(!f){close(fd);free(data);return NULL;}
 int ok=fread(data,1,len,f)==len&&fgetc(f)==EOF&&!ferror(f);fclose(f);
 uint8_t digest[32],romhash[32];ZTR320Snapshot*s=NULL,*result=NULL;
 if(!ok)goto end;
 SHA256(data,len-32,digest);if(memcmp(digest,data+len-32,32))goto end;
 SHA256(g->cpu.rom,g->cpu.rom_len,romhash);
 s=calloc(1,sizeof *s);if(!s)goto end;
 s->fields=calloc(1,sizeof *s->fields);if(!s->fields)goto end;
 struct buffer b={data,0,len-32,1,0};
 if(transfer(&b,s,romhash)||b.pos!=b.len||!snapshot_valid(s))goto end;
 s->owner=g;result=s;s=NULL;
end:zt_r320_free(s);free(data);return result;
}
int zt_r324_load(ZTR158Game*g,const char*path){
 const struct zt_r305_hooks*bank;
 if(!safe(g,&bank))return -1;
 ZTR320Snapshot*s=read_snapshot(g,path);if(!s)return -1;
 int rc=zt_r320_restore(g,s);zt_r320_free(s);return rc;
}
#ifdef ZT_R325_GLOBAL_LOAD
/* A fresh runtime has no menu/IRQ C stack to accidentally resume. All file
 * checks and allocations are completed before the old runtime is stopped. */
extern int zt_r325_bank_install(ZTCpu*,const struct zt_r305_hooks*);
void zt_r325_dispose_unstarted(ZTR158Game*g){
 zt_r320_free(g->r325_resume);g->r325_resume=NULL;
 if(g->audio_ready){zt_audio_shutdown(&g->audio);g->audio_ready=0;}
 if(g->z80_trace)fclose(g->z80_trace);
 pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);
}
int zt_r325_prepare(ZTR158Game*old,ZTR158Game*next,const char*path){
 if(!old||!next||old->state!=ZT_R158_AT_VBLANK||old->r218_profile||old->z80_trace||old->audio.wav)return -1;
 ZTR320Snapshot*s=read_snapshot(old,path);if(!s)return -1;
 /* R327: a fresh runtime can restore the saved mode, unlike an in-place load. */
 if(zt_r164_game_init_boot(next,old->cpu.rom,old->cpu.rom_len)){zt_r320_free(s);return -1;}
 next->r311_inventory_requested=s->expanded;
 next->r315_responsive_movement=s->responsive;
 next->disable_player_knockback=(int)s->knockback;
 next->r319_mute_player_pain=s->mute_pain;
 next->cheats=s->cheats;next->cheats.infinite_items=old->cheats.infinite_items;next->skip_intro_parts=old->skip_intro_parts;
 next->smooth_enabled=s->smooth;next->r229_window3d=s->window3d;
 next->capture_render=!!(s->smooth||s->window3d);
 next->audio.volume=old->audio.volume;next->audio.muted=old->audio.muted;
 if(!next->audio.ring||apply_snapshot(next,s,NULL)){zt_r320_free(s);zt_r325_dispose_unstarted(next);return -1;}
 next->r315_real_campaign=1;next->r325_resume=s;next->r325_skip_head=1;
 return 0;
}
int zt_r325_enter(ZTR158Game*g){
 ZTR320Snapshot*s=g->r325_resume;g->r325_resume=NULL;
 if(!s)return -1;
 int rc= s->expanded?zt_r325_bank_install(&g->cpu,&s->inventory):0;
 zt_r320_free(s);return rc;
}
#endif
int zt_r324_request(ZTR158Game*g,unsigned op){
 if(!g||!g->thread_started||(op!=1&&op!=2))return -1;
 pthread_mutex_lock(&g->lock);
 int ok=g->state==ZT_R158_AT_VBLANK&&g->r315_real_campaign&&zt_r164_in_gameplay(g)&&!g->r324_quick_request;
 if(ok){g->r324_quick_request=op;g->r324_quick_result=0;}
 pthread_mutex_unlock(&g->lock);return ok?0:-1;
}
static void service(ZTR158Game*g){
 unsigned op=g->r324_quick_request;if(!op)return;g->r324_quick_request=0;
 const char*path="zt_quicksave.dat";
 int rc=op==1?zt_r324_save(g,path):zt_r324_load(g,path);
 g->r324_quick_result=rc?-(int)op:(int)op;
}
