/* Local trusted native-ABI checkpoint, like retail R324. No host pointers,
 * locks or device handles serialized. Separate ROM-bound file. */
#define GAME(X) X(ram) X(zram) X(io) X(frames) X(audio_ticks) X(hv_reads) X(selection) X(moves) X(commands) X(gameplay_ticks) X(rays_returned) X(automap_draw) X(scroll_left) X(scroll_delta) X(rotation_column) X(modern) X(first_ray) X(ray_cursor) X(suspended_ray) X(suspended_trace) X(ray_trace) X(wall_span) X(campaign_map) X(campaign_floor) X(sr) X(game_wait_frame) X(previous) X(release_gate)
#define AUDIO(X) X(ym) X(psg) X(ym_ctl_addr) X(ym_busy_until) X(rendered_mclk) X(ym_sample_index) X(psg_next) X(rs_pos) X(prev_l) X(prev_r) X(cur_l) X(cur_r) X(lp_l) X(lp_r) X(dc_l) X(dc_r) X(dcx_l) X(dcx_r)
#define Z80(X) X(a) X(f) X(b) X(c) X(d) X(e) X(h) X(l) X(a_) X(f_) X(b_) X(c_) X(d_) X(e_) X(h_) X(l_) X(ix) X(iy) X(sp) X(pc) X(i) X(r) X(iff1) X(iff2) X(im) X(ei_delay) X(halted) X(t) X(until) X(int_until) X(bank) X(bank_shift) X(program) X(fault) X(fault_pc) X(fault_info)
#define VDP_AFTER (offsetof(ZTNativeMenuVDP,dma_68k_reader_user)+sizeof(void*))
typedef struct {
 char magic[16], compiler[128], romhash[65]; uint32_t size;
 ZTR165Cheats cheats;
 #define FIELD(f) __typeof__(((BZTFrontend*)0)->f) f;
 GAME(FIELD)
 #undef FIELD
 uint8_t vdp_before[offsetof(ZTNativeMenuVDP,dma_68k_reader)],vdp_after[sizeof(ZTNativeMenuVDP)-VDP_AFTER];
 struct {
 #define FIELD(f) __typeof__(((ZTZ80*)0)->f) f;
 Z80(FIELD)
 #undef FIELD
 } z80;
 struct {
 #define FIELD(f) __typeof__(((ZTAudio*)0)->f) f;
 AUDIO(FIELD)
 #undef FIELD
 } audio;
} BZTSave559;
static int bzt_checkpoint_idle(const BZTFrontend*f){return f&&f->rom&&f->profile&&f->profile->revision==BZT_PROTOTYPE_3M&&f->audio_ready&&!f->held&&!f->reset&&!f->error&&!f->unknown_io&&!f->z80.fault&&!f->audio.wav&&!f->vdp.dma_68k_active&&!f->vdp.dma_68k_reading&&!f->vdp.dma_68k_pending&&!f->vdp.dma_copy_active&&!f->vdp.dma_fill_active&&!f->audio.ev_n;}
static int bzt_save_safe(const BZTFrontend*f){return bzt_frontend_can_resume(f)&&bzt_checkpoint_idle(f);}
/* Loading replaces the entire native game/VDP/driver state synchronously.
 * Unlike saving, it does not need the discarded frame to finish. */
static int bzt_load_safe(const BZTFrontend*f){
 return f&&f->rom&&f->profile&&f->profile->revision==BZT_PROTOTYPE_3M&&f->audio_ready&&!f->audio.wav&&f->phase!=BZT_MENU_FAULT;
}
static void bzt_save_capture(const BZTFrontend*f,BZTSave559*s){
 memcpy(s->magic,"BZT-JULY-R559",sizeof "BZT-JULY-R559");snprintf(s->compiler,sizeof s->compiler,"%s",__VERSION__);snprintf(s->romhash,sizeof s->romhash,"%s",f->profile->sha256);s->size=sizeof *s;s->cheats=f->cheats;
 #define COPY(x) memcpy(&s->x,&f->x,sizeof s->x);
 GAME(COPY)
 #undef COPY
 memcpy(s->vdp_before,&f->vdp,sizeof s->vdp_before);memcpy(s->vdp_after,(const uint8_t*)&f->vdp+VDP_AFTER,sizeof s->vdp_after);
 #define COPY(x) memcpy(&s->z80.x,&f->z80.x,sizeof s->z80.x);
 Z80(COPY)
 #undef COPY
 #define COPY(x) memcpy(&s->audio.x,&f->audio.x,sizeof s->audio.x);
 AUDIO(COPY)
 #undef COPY
}
static void bzt_save_vdp(const BZTSave559*s,ZTNativeMenuVDP*v){memset(v,0,sizeof *v);memcpy(v,s->vdp_before,sizeof s->vdp_before);memcpy((uint8_t*)v+VDP_AFTER,s->vdp_after,sizeof s->vdp_after);}
/* Cheats are live host settings, not a checkpoint ABI requirement. The
 * captured RAM remains authoritative; the current settings remain active. */
static int bzt_save_valid(const BZTFrontend*f,const BZTSave559*s){
 char compiler[128]={0},hash[65]={0};snprintf(compiler,sizeof compiler,"%s",__VERSION__);snprintf(hash,sizeof hash,"%s",f->profile->sha256);
 if(memcmp(s->magic,"BZT-JULY-R559",sizeof "BZT-JULY-R559")||memcmp(s->compiler,compiler,sizeof compiler)||memcmp(s->romhash,hash,sizeof hash)||s->size!=sizeof *s||s->selection>=5||s->campaign_map.region>=bzt_region_count(f->profile)||s->campaign_map.floor_count>BZT_MAX_FLOORS||s->campaign_floor.floor>=s->campaign_map.floor_count||s->campaign_map.packed_bytes>0x4000u||s->ram[0x1085]>5||s->z80.program!=ZT_Z80_PROG_DRIVER||s->z80.fault||s->z80.t<0||s->z80.t>INT64_MAX/32||s->audio.rendered_mclk<0||s->audio.rendered_mclk>INT64_MAX/32||!isfinite(s->audio.rs_pos))return 0;
 ZTNativeMenuVDP v;bzt_save_vdp(s,&v);return !v.dma_68k_active&&!v.dma_68k_reading&&!v.dma_68k_pending&&!v.dma_copy_active&&!v.dma_fill_active&&v.fifo_count<=4&&v.fifo_head<4&&v.fifo_index<4;
}
int bzt_frontend_quicksave(BZTFrontend*f,const char*path){
 if(!path||strlen(path)>4000||!bzt_save_safe(f))return -1;
 size_t len=sizeof(BZTSave559)+32u;uint8_t*data=calloc(1,len);if(!data)return -1;
 BZTSave559*s=(BZTSave559*)data;bzt_save_capture(f,s);int rc=-1;if(!bzt_save_valid(f,s))goto end;
 SHA256(data,len-32,data+len-32);char tmp[4096];snprintf(tmp,sizeof tmp,"%s.tmp.XXXXXX",path);int fd=mkstemp(tmp);if(fd<0)goto end;
 FILE*out=fdopen(fd,"wb");if(!out){close(fd);unlink(tmp);goto end;}int ok=fwrite(data,1,len,out)==len&&!fflush(out)&&!fsync(fd);if(fclose(out))ok=0;
 if(ok&&!rename(tmp,path))rc=0;else unlink(tmp);
end:free(data);return rc;
}
int bzt_frontend_quickload(BZTFrontend*f,const char*path){
 if(!path||!bzt_load_safe(f))return -1;
 int fd=open(path,O_RDONLY|O_NOFOLLOW|O_NONBLOCK);if(fd<0)return -1;
 size_t len=sizeof(BZTSave559)+32u;struct stat st;if(fstat(fd,&st)||!S_ISREG(st.st_mode)||st.st_size!=(off_t)len){close(fd);return -1;}
 FILE*in=fdopen(fd,"rb");if(!in){close(fd);return -1;}uint8_t*data=calloc(1,len);if(!data){fclose(in);return -1;}
 int ok=fread(data,1,len,in)==len&&fgetc(in)==EOF&&!ferror(in);fclose(in);uint8_t hash[32];SHA256(data,len-32,hash);BZTSave559*s=(BZTSave559*)data;
 if(!ok||memcmp(hash,data+len-32,32)||!bzt_save_valid(f,s)){free(data);return -1;}
 unsigned responsive=f->modern.responsive;
 #define COPY(x) memcpy(&f->x,&s->x,sizeof f->x);
 GAME(COPY)
 #undef COPY
 bzt_save_vdp(s,&f->vdp);
 #define COPY(x) memcpy(&f->z80.x,&s->z80.x,sizeof f->z80.x);
 Z80(COPY)
 #undef COPY
 #define COPY(x) memcpy(&f->audio.x,&s->audio.x,sizeof f->audio.x);
 AUDIO(COPY)
 #undef COPY
 f->held=0;f->reset=0;f->error=0;f->unknown_io=0;f->audio.ev_n=0;pthread_mutex_lock(&f->audio.lock);f->audio.rd=f->audio.wr;pthread_mutex_unlock(&f->audio.lock);f->modern.responsive=responsive;f->phase=BZT_GAME_BOUNDARY;f->next_pc=0x13e0u;
 free(data);return 0;
}
#undef GAME
#undef AUDIO
#undef Z80
#undef VDP_AFTER
