/* Offline research harness for Zero Tolerance RE: drives Genesis Plus GX
 * (linked statically from its object files) with a scripted pad, dumps
 * frames, work RAM, VRAM, CRAM, VSRAM, and can trace PCs / memory writes.
 * NOT part of the shipped port. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include "libretro.h"

extern unsigned char work_ram[0x10000];
extern unsigned char vram[0x10000];
extern unsigned char cram[0x80];
extern unsigned char vsram[0x80];
extern unsigned char reg[0x20];
typedef void (*hookfn)(int type,int width,unsigned addr,unsigned value);
extern void set_cpu_hook(void (*hook)(int,int,unsigned,unsigned));
extern unsigned int m68k_get_reg(int reg);

static uint16_t fb[1024*1024];
static unsigned fb_w, fb_h; static size_t fb_pitch;
static unsigned pad;           /* bit per retro id */
static uint64_t frame_no;

static void video_cb(const void *data, unsigned w, unsigned h, size_t pitch){
    if(!data) return;
    fb_w=w; fb_h=h; fb_pitch=pitch;
    for(unsigned y=0;y<h;y++) memcpy(fb+y*w,(const uint8_t*)data+y*pitch,w*2);
}
static FILE *aud_f;
static void audio_cb(int16_t l,int16_t r){ if(aud_f){int16_t b[2]={l,r}; fwrite(b,4,1,aud_f);} }
static size_t audio_batch(const int16_t *d,size_t f){ if(aud_f) fwrite(d,4,f,aud_f); return f;}
static void poll_cb(void){}
static int16_t input_cb(unsigned port,unsigned dev,unsigned idx,unsigned id){
    (void)dev;(void)idx; if(port) return 0;
    if(id==RETRO_DEVICE_ID_JOYPAD_MASK) return (int16_t)pad;
    return (pad>>id)&1;
}
static void log_cb(enum retro_log_level l,const char *f,...){(void)l;(void)f;}
static bool env_cb(unsigned cmd, void *data){
    switch(cmd){
    case RETRO_ENVIRONMENT_GET_LOG_INTERFACE:
        ((struct retro_log_callback*)data)->log=log_cb; return true;
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        return *(enum retro_pixel_format*)data==RETRO_PIXEL_FORMAT_RGB565;
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char**)data="/tmp"; return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE: {
        struct retro_variable *v=data;
        if(!strcmp(v->key,"genplus_bram")) {v->value=NULL; return false;}
        v->value=NULL; return false; }
    case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool*)data=false; return true;
    case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS: return true;
    default: return false;
    }
}

/* ---- tracing ---- */
static FILE *trace_pc_f, *trace_w_f;
static unsigned trace_lo=0, trace_hi=0xffffff;
static unsigned wlo=0xff0000, whi=0xffffff;
static unsigned long long pc_count[0x10000]; /* PC histogram for low 64K/2 */
static int pc_hist_on;
static unsigned stop_pc=0xffffffff; static int stop_hit;
static unsigned long long exec_n;
static unsigned long long z80_hist[0x10000]; static int z80_hist_on;
static FILE *z80w_f; static unsigned z80_lastpc; static unsigned z80_cyc;
static unsigned prev_pc; static FILE *ind_f; static unsigned char *romp; static size_t roml;
#define IND_MAX 65536
static unsigned ind_site[IND_MAX], ind_tgt[IND_MAX]; static int ind_n;
static void ind_note(unsigned site,unsigned tgt){
    for(int i=0;i<ind_n;i++) if(ind_site[i]==site&&ind_tgt[i]==tgt) return;
    if(ind_n<IND_MAX){ind_site[ind_n]=site;ind_tgt[ind_n]=tgt;ind_n++;}
}
/* paired snapshots: RAM+regs at entry PC and at exit PC */
static unsigned snap_in_pc=0xffffffff, snap_out_pc=0xffffffff; static int snap_left, snap_state, snap_idx;
static char snap_prefix[256];
static unsigned full_pc=0xffffffff; static char full_prefix[256]; static int full_left;
static void full_write(void){
    char p[400]; FILE *f;
    snprintf(p,sizeof p,"%s.full",full_prefix); f=fopen(p,"wb");
    for(int i=0;i<0x10000;i++) fputc(work_ram[i^1],f);
    for(int r=0;r<18;r++){unsigned v=m68k_get_reg(r); fputc(v>>24,f);fputc(v>>16,f);fputc(v>>8,f);fputc(v,f);}
    for(int i=0;i<0x10000;i++) fputc(vram[i^1],f);
    for(int i=0;i<64;i++){uint16_t d=*(uint16_t*)&cram[i<<1]; uint16_t g=((d&0x1C0)<<3)|((d&0x038)<<2)|((d&0x007)<<1); fputc(g>>8,f);fputc(g&0xff,f);}
    for(int i=0;i<80;i++) fputc(vsram[i^1],f);
    fwrite(reg,1,32,f);
    fclose(f);
}
static unsigned pokeat_pc=0xffffffff, pokeat_addr, pokeat_val, pokeat_w; static int pokeat_left;
static void snap_write(const char *suffix){
    char p[300]; snprintf(p,sizeof p,"%s_%03d_%s.ram",snap_prefix,snap_idx,suffix);
    FILE *f=fopen(p,"wb"); for(int i=0;i<0x10000;i++) fputc(work_ram[i^1],f);
    for(int r=0;r<18;r++){unsigned v=m68k_get_reg(r); fputc(v>>24,f);fputc(v>>16,f);fputc(v>>8,f);fputc(v,f);}
    for(int i=0;i<64;i++){uint16_t d=*(uint16_t*)&cram[i<<1]; uint16_t g=((d&0x1C0)<<3)|((d&0x038)<<2)|((d&0x007)<<1); fputc(g>>8,f);fputc(g&0xff,f);}
    fclose(f);
}
static void hook(int type,int width,unsigned addr,unsigned value){
    if(type==(1<<9)){ /* Z80 exec */
        z80_lastpc=addr; z80_cyc=value;
        if(z80_hist_on) z80_hist[addr&0xffff]++;
        return;
    }
    if(type==(1<<11)){ /* Z80 write */
        if(z80w_f) fprintf(z80w_f,"%llu %u %04X %02X pc=%04X\n",(unsigned long long)frame_no,z80_cyc,addr&0xffff,value&0xff,z80_lastpc);
        return;
    }
    if(type==1){ /* exec */
        exec_n++;
        if(prev_pc+1<roml){
            unsigned op=(romp[prev_pc]<<8)|romp[prev_pc+1];
            int ind=((op&0xFFC0)==0x4E80||(op&0xFFC0)==0x4EC0) && (op&0x38)!=0x38; /* jsr/jmp via An modes */
            if(ind) ind_note(prev_pc,addr);
        }
        prev_pc=addr;
        if(pc_hist_on && addr<0x20000) pc_count[addr>>1]++;
        if(trace_pc_f && addr>=trace_lo && addr<trace_hi){
            fprintf(trace_pc_f,"%06X",addr);
            for(int r=0;r<16;r++) fprintf(trace_pc_f," %08X",m68k_get_reg(r));
            fputc('\n',trace_pc_f);
        }
        if(addr==stop_pc) stop_hit=1;
        if(full_left>0 && addr==full_pc){ full_write(); full_left--; }
        if(pokeat_left>0 && addr==pokeat_pc){ unsigned ad=pokeat_addr&0xffff;
            if(pokeat_w==1) work_ram[ad^1]=pokeat_val; else {work_ram[ad^1]=pokeat_val>>8;work_ram[(ad+1)^1]=pokeat_val;}
            pokeat_left--; }
        if(snap_left>0){
            if(snap_state==0 && addr==snap_in_pc){ snap_write("in"); snap_state=1; }
            else if(snap_state==1 && addr==snap_out_pc){ snap_write("out"); snap_state=0; snap_idx++; snap_left--; }
        }
    } else if(type==4 && trace_w_f){ /* m68k write */
        unsigned a=addr&0xffffff;
        if(a>=wlo && a<whi) fprintf(trace_w_f,"%llu %06X %d %X pc=%06X\n",
              (unsigned long long)frame_no,a,width,value,m68k_get_reg(16));
    } else if(type==(1<<6) && trace_w_f){ /* cram write */
        fprintf(trace_w_f,"%llu CRAM %02X %X pc=%06X\n",(unsigned long long)frame_no,
                addr,value,m68k_get_reg(16));
    }
}

static void dump_swapped(const char *path,const unsigned char *m,size_t n){
    FILE *f=fopen(path,"wb"); if(!f){perror(path);return;}
    for(size_t i=0;i<n;i++) fputc(m[i^1],f);
    fclose(f);
}
static void write_ppm(const char *path){
    FILE *f=fopen(path,"wb"); if(!f){perror(path);return;}
    fprintf(f,"P6\n%u %u\n255\n",fb_w,fb_h);
    for(unsigned i=0;i<fb_w*fb_h;i++){
        uint16_t p=fb[i];
        unsigned r=(p>>11)&31,g=(p>>5)&63,b=p&31;
        fputc(r*255/31,f);fputc(g*255/63,f);fputc(b*255/31,f);
    }
    fclose(f);
}
static void dump_cram(const char *path){
    FILE *f=fopen(path,"wb");
    for(int i=0;i<64;i++){
        uint16_t d=*(uint16_t*)&cram[i<<1];
        uint16_t g=((d&0x1C0)<<3)|((d&0x038)<<2)|((d&0x007)<<1);
        fputc(g>>8,f);fputc(g&0xff,f);
    }
    fclose(f);
}

static unsigned parse_buttons(const char *s){
    unsigned m=0;
    for(;*s;s++) switch(*s){
        case 'U': m|=1u<<RETRO_DEVICE_ID_JOYPAD_UP; break;
        case 'D': m|=1u<<RETRO_DEVICE_ID_JOYPAD_DOWN; break;
        case 'L': m|=1u<<RETRO_DEVICE_ID_JOYPAD_LEFT; break;
        case 'R': m|=1u<<RETRO_DEVICE_ID_JOYPAD_RIGHT; break;
        case 'A': m|=1u<<RETRO_DEVICE_ID_JOYPAD_Y; break; /* genesis A */
        case 'B': m|=1u<<RETRO_DEVICE_ID_JOYPAD_B; break; /* genesis B */
        case 'C': m|=1u<<RETRO_DEVICE_ID_JOYPAD_A; break; /* genesis C */
        case 'S': m|=1u<<RETRO_DEVICE_ID_JOYPAD_START; break;
        case '-': break;
    }
    return m;
}

static void run_frames(unsigned n){ for(unsigned i=0;i<n;i++){retro_run();frame_no++;} }

int main(int argc,char **argv){
    if(argc<3){fprintf(stderr,"usage: zthar rom script\n");return 2;}
    retro_set_environment(env_cb); retro_set_video_refresh(video_cb);
    retro_set_audio_sample(audio_cb); retro_set_audio_sample_batch(audio_batch);
    retro_set_input_poll(poll_cb); retro_set_input_state(input_cb);
    retro_init();
    FILE *rf=fopen(argv[1],"rb"); if(!rf){perror("rom");return 1;}
    static unsigned char rom[4<<20]; size_t rl=fread(rom,1,sizeof rom,rf); fclose(rf); romp=rom; roml=rl;
    struct retro_game_info gi={argv[1],rom,rl,NULL};
    if(!retro_load_game(&gi)){fprintf(stderr,"load fail\n");return 1;}
    retro_set_controller_port_device(0,RETRO_DEVICE_JOYPAD);
    set_cpu_hook((void(*)(int,int,unsigned,unsigned))hook);
    FILE *sf=strcmp(argv[2],"-")?fopen(argv[2],"r"):stdin; char line[512];
    while(sf && fgets(line,sizeof line,sf)){
        char cmd[64],a[256]="",b[256]=""; unsigned n=0;
        if(sscanf(line,"%63s",cmd)!=1||cmd[0]=='#') continue;
        if(!strcmp(cmd,"wait")){ sscanf(line,"%*s %u",&n); pad=0; run_frames(n); }
        else if(!strcmp(cmd,"hold")){ sscanf(line,"%*s %255s %u",a,&n); pad=parse_buttons(a); run_frames(n); pad=0; }
        else if(!strcmp(cmd,"tap")){ sscanf(line,"%*s %255s",a); pad=parse_buttons(a); run_frames(4); pad=0; run_frames(8);}
        else if(!strcmp(cmd,"shot")){ sscanf(line,"%*s %255s",a); write_ppm(a);}
        else if(!strcmp(cmd,"ram")){ sscanf(line,"%*s %255s",a); dump_swapped(a,work_ram,0x10000);}
        else if(!strcmp(cmd,"vram")){ sscanf(line,"%*s %255s",a); dump_swapped(a,vram,0x10000);}
        else if(!strcmp(cmd,"cram")){ sscanf(line,"%*s %255s",a); dump_cram(a);}
        else if(!strcmp(cmd,"vdpreg")){ sscanf(line,"%*s %255s",a); FILE*f=fopen(a,"wb"); fwrite(reg,1,0x20,f); fclose(f);}
        else if(!strcmp(cmd,"save")){ sscanf(line,"%*s %255s",a); size_t s=retro_serialize_size(); void*p=malloc(s); retro_serialize(p,s); FILE*f=fopen(a,"wb"); fwrite(p,1,s,f); fclose(f); free(p);}
        else if(!strcmp(cmd,"load")){ sscanf(line,"%*s %255s",a); size_t s=retro_serialize_size(); void*p=malloc(s); FILE*f=fopen(a,"rb"); if(!f){perror(a);continue;} fread(p,1,s,f); fclose(f); retro_unserialize(p,s); free(p);}
        else if(!strcmp(cmd,"poke")){ unsigned ad,v,w; sscanf(line,"%*s %x %x %u",&ad,&v,&w); ad&=0xffff;
            if(w==1) work_ram[ad^1]=v; else if(w==2){work_ram[ad^1]=v>>8;work_ram[(ad+1)^1]=v;} else {for(int i=0;i<4;i++) work_ram[(ad+i)^1]=v>>(24-8*i);} }
        else if(!strcmp(cmd,"tracepc")){ unsigned lo,hi; sscanf(line,"%*s %255s %x %x",a,&lo,&hi); trace_lo=lo;trace_hi=hi; trace_pc_f=fopen(a,"w"); }
        else if(!strcmp(cmd,"tracepcoff")){ if(trace_pc_f)fclose(trace_pc_f); trace_pc_f=NULL; }
        else if(!strcmp(cmd,"tracew")){ unsigned lo,hi; sscanf(line,"%*s %255s %x %x",a,&lo,&hi); wlo=lo;whi=hi; trace_w_f=fopen(a,"w"); }
        else if(!strcmp(cmd,"tracewoff")){ if(trace_w_f)fclose(trace_w_f); trace_w_f=NULL; }
        else if(!strcmp(cmd,"hist")){ memset(pc_count,0,sizeof pc_count); pc_hist_on=1; }
        else if(!strcmp(cmd,"histdump")){ sscanf(line,"%*s %255s",a); FILE*f=fopen(a,"w"); for(unsigned i=0;i<0x10000;i++) if(pc_count[i]) fprintf(f,"%06X %llu\n",i*2,pc_count[i]); fclose(f); pc_hist_on=0; }
        else if(!strcmp(cmd,"runto")){ unsigned pc,max; sscanf(line,"%*s %x %u",&pc,&max); stop_pc=pc; stop_hit=0; for(unsigned i=0;i<max && !stop_hit;i++){retro_run();frame_no++;} printf("runto %06X hit=%d frame=%llu\n",pc,stop_hit,(unsigned long long)frame_no); stop_pc=0xffffffff; }
        else if(!strcmp(cmd,"snap")){ unsigned i_,o_; int n_; sscanf(line,"%*s %x %x %d %255s",&i_,&o_,&n_,snap_prefix); snap_in_pc=i_; snap_out_pc=o_; snap_left=n_; snap_state=0; }
        else if(!strcmp(cmd,"pokeat")){ sscanf(line,"%*s %x %x %x %u %d",&pokeat_pc,&pokeat_addr,&pokeat_val,&pokeat_w,&pokeat_left); }
        else if(!strcmp(cmd,"inddump")){ sscanf(line,"%*s %255s",a); FILE*f=fopen(a,"a"); for(int i=0;i<ind_n;i++) fprintf(f,"%06X %06X\n",ind_site[i],ind_tgt[i]); fclose(f); }
        else if(!strcmp(cmd,"fullnow")){ sscanf(line,"%*s %255s",full_prefix); full_write(); }
        else if(!strcmp(cmd,"fullat")){ sscanf(line,"%*s %x %255s",&full_pc,full_prefix); full_left=1; }
        else if(!strcmp(cmd,"z80hist")){ memset(z80_hist,0,sizeof z80_hist); z80_hist_on=1; }
        else if(!strcmp(cmd,"z80histdump")){ sscanf(line,"%*s %255s",a); FILE*f=fopen(a,"w"); for(unsigned i=0;i<0x10000;i++) if(z80_hist[i]) fprintf(f,"%04X %llu\n",i,z80_hist[i]); fclose(f); z80_hist_on=0; }
        else if(!strcmp(cmd,"z80w")){ sscanf(line,"%*s %255s",a); z80w_f=fopen(a,"w"); }
        else if(!strcmp(cmd,"z80woff")){ if(z80w_f) fclose(z80w_f); z80w_f=NULL; }
        else if(!strcmp(cmd,"audio")){ struct retro_system_av_info av; sscanf(line,"%*s %255s",a); aud_f=fopen(a,"wb"); retro_get_system_av_info(&av); printf("audio rate %f\n",av.timing.sample_rate); }
        else if(!strcmp(cmd,"audiooff")){ if(aud_f) fclose(aud_f); aud_f=NULL; }
        else if(!strcmp(cmd,"echo")){ printf("%s",line+5); }
        else if(!strcmp(cmd,"frame")){ printf("frame %llu exec %llu\n",(unsigned long long)frame_no,exec_n); }
        else fprintf(stderr,"unknown cmd %s\n",cmd);
        (void)b;
    }
    fflush(stdout);
    retro_unload_game(); retro_deinit();
    return 0;
}
