#define _GNU_SOURCE
#include "native_crash_r321.h"
#include "native_crash_worker_r355.h"
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <ucontext.h>
#include <errno.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <sys/prctl.h>
#include <dirent.h>
#include <poll.h>
#include <sys/syscall.h>
#include <sys/socket.h>

_Static_assert(ATOMIC_INT_LOCK_FREE==2,"crash diagnostics require lock-free unsigned atomics");
static _Atomic unsigned stage_sample,pc_sample,vblank_sample,level_sample,settings_sample;
static _Atomic unsigned host_phase;
static atomic_flag reporting=ATOMIC_FLAG_INIT;
static char primary[4096],session_path[4096],revision_text[64];
static char directory[4096],stamp[80];
static unsigned runtime_serial;
static unsigned char alternate_stack[65536];
/* Alternate signal stacks are per-thread, not inherited by pthread_create. */
static _Thread_local unsigned worker_role;
static _Thread_local uintptr_t alt_low,alt_high;
typedef struct { void *(*entry)(void *); void *arg; unsigned role; } WorkerStart;
typedef struct { void *mapping; size_t size; stack_t previous; } WorkerStack;
static void worker_stack_cleanup(void *opaque){
    WorkerStack *s=opaque;
    if(s->mapping && sigaltstack(&s->previous,NULL)==0){
        alt_low=alt_high=0;
        munmap(s->mapping,s->size);
    }
}
static void *worker_start(void *opaque){
    WorkerStart start=*(WorkerStart *)opaque;free(opaque);
    WorkerStack stack={0};void *result;
    worker_role=start.role;
    size_t size=65536u;
    long minimum=sysconf(_SC_MINSIGSTKSZ);
    if(minimum>0 && (size_t)minimum>size)size=(size_t)minimum;
    void *mem=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    if(mem!=MAP_FAILED){
        stack_t ss={.ss_sp=mem,.ss_size=size,.ss_flags=0};
        if(sigaltstack(&ss,&stack.previous)==0){
            stack.mapping=mem;stack.size=size;
            alt_low=(uintptr_t)mem;alt_high=alt_low+size;
        }else munmap(mem,size);
    }
    if(!stack.mapping)fprintf(stderr,"Zero Tolerance: alternate signal stack unavailable for worker role %u\n",start.role);
    pthread_cleanup_push(worker_stack_cleanup,&stack);
    result=start.entry(start.arg);
    pthread_cleanup_pop(1);
    return result;
}
int zt_crash_worker_create(pthread_t *thread,const pthread_attr_t *attr,
                           void *(*entry)(void *),void *arg,unsigned role){
    WorkerStart *start=malloc(sizeof *start);
    if(!start)return ENOMEM;
    *start=(WorkerStart){entry,arg,role};
    int error=pthread_create(thread,attr,worker_start,start);
    if(error)free(start);
    return error;
}

static int initialized,session_fd=-1,finished;
static time_t last_heartbeat;
static uintptr_t executable_base;
/* Single host writer, readers can be the signal handler or supervisor.
 * Sequentially consistent atomic words + a commit sequence prevent torn
 * records, including if the writer dies partway through a publication. */
#define FLIGHT_COUNT 512u
#define FLIGHT_WORDS 27u
_Static_assert(sizeof(ZTCrashFrame)==FLIGHT_WORDS*sizeof(unsigned),"frame layout");
typedef struct { _Atomic unsigned seq,word[FLIGHT_WORDS]; } FlightSlot;
typedef struct { _Atomic unsigned head,phase,pulse,stage,last_event,main_finished,main_status,fatal_signal,fatal_tid,runtime_fault; FlightSlot slots[FLIGHT_COUNT]; } Flight;
static Flight local_flight;
static Flight *flight=&local_flight;
static ZTCrashFrame previous_frame;
static unsigned frame_seen;
static volatile sig_atomic_t supervised_pid;
static void forward_signal(int sig){int saved=errno; if(supervised_pid>0) (void)kill((pid_t)supervised_pid,sig);errno=saved;}

#if defined(__clang__)
static const char compiler_name[]="Clang " __clang_version__;
#else
static const char compiler_name[]="GCC " __VERSION__;
#endif

/* Only async-signal-safe operations and lock-free atomics below this line
 * until the handler returns. No allocation, stdio, unwinding or game locks. */
static void put_bytes(int fd,const char *s,size_t n){
    while(n){ssize_t w=write(fd,s,n);if(w>0){s+=w;n-=(size_t)w;}else if(w<0&&errno==EINTR)continue;else break;}
}
static void put(int fd,const char *s){size_t n=0;while(s[n])++n;put_bytes(fd,s,n);}
static void hex(int fd,const char *label,uintptr_t val){
    char b[2*sizeof(uintptr_t)];static const char digits[]="0123456789abcdef";
    for(size_t i=sizeof b;i>0;--i){b[i-1]=digits[val&15u];val>>=4;}
    put(fd,label);put(fd,"0x");put_bytes(fd,b,sizeof b);put(fd,"\n");
}
void zt_crash_frame(const ZTCrashFrame *frame){
    /* Every completed VBlank; suppress duplicate paused samples. */
    if(frame_seen&&frame->vblank>=previous_frame.vblank&&frame->vblank==previous_frame.vblank&&
       frame->level==previous_frame.level&&frame->state==previous_frame.state&&
       frame->cheats==previous_frame.cheats&&frame->settings==previous_frame.settings&&
       frame->fault_pc==previous_frame.fault_pc&&frame->fault_info==previous_frame.fault_info)return;
    previous_frame=*frame;frame_seen=1;
    unsigned data[FLIGHT_WORDS];memcpy(data,frame,sizeof data);
    unsigned n=atomic_load(&flight->head)+1u;
    FlightSlot *slot=&flight->slots[(n-1u)%FLIGHT_COUNT];
    atomic_store(&slot->seq,0u);
    for(unsigned i=0;i<FLIGHT_WORDS;++i)atomic_store(&slot->word[i],data[i]);
    atomic_store(&slot->seq,n);
    atomic_store(&flight->head,n);
}
static int flight_read(unsigned n,ZTCrashFrame *frame){
    unsigned data[FLIGHT_WORDS]; FlightSlot *slot=&flight->slots[(n-1u)%FLIGHT_COUNT];
    if(atomic_load(&slot->seq)!=n)return 0;
    for(unsigned i=0;i<FLIGHT_WORDS;++i)data[i]=atomic_load(&slot->word[i]);
    if(atomic_load(&slot->seq)!=n)return 0;
    memcpy(frame,data,sizeof data);return 1;
}
static void frame_write(int fd,const ZTCrashFrame *f){
    hex(fd,"frame_vblank=",f->vblank);hex(fd,"frame_level=",f->level);
    hex(fd,"frame_pc=",f->pc);hex(fd,"frame_irq_pc=",f->irq_pc);
    hex(fd,"frame_ticks=",f->ticks);hex(fd,"frame_state=",f->state);
    hex(fd,"cheats_mask=",f->cheats);hex(fd,"frame_settings=",f->settings);
    hex(fd,"player_xy=",f->pose_xy);hex(fd,"player_angle_vertical=",f->pose_av);
    hex(fd,"player_health=",f->health);hex(fd,"pad_buttons=",f->input);
    hex(fd,"modern_forward_lateral=",f->move);hex(fd,"modern_turn_flags=",f->turn_flags);hex(fd,"inventory_display_selection=",f->selected);
    for(unsigned i=0;i<5;++i){hex(fd,"inventory_kind=",f->kind[i]);hex(fd,"inventory_amount=",f->amount[i]);}
    hex(fd,"frame_fault_pc=",f->fault_pc);hex(fd,"frame_fault_info=",f->fault_info);
}
static void flight_write(int fd,unsigned limit){
    unsigned head=atomic_load(&flight->head),count=head<limit?head:limit;
    put(fd,"flight_recorder_begin (parked snapshots, oldest first)\n"
           "cheats: bit0 infinite health, bit1 infinite ammo, bit2 invincibility, bit3 no-clipping, bit4 disable knockback\n"
           "player_xy: upper16 X, lower16 Y; angle_vertical: upper16 angle, lower16 vertical\n"
           "modern_forward_lateral: signed 16-bit forward,lateral; modern_turn_flags: signed upper16 turn; low bits jump=1 crouch=2 enabled=4 previous=8 quick_turn=16 quick_kick=32\n"
           "inventory: five committed expanded HUD slots; selection 0=inactive\n");
    for(unsigned i=0;i<count;++i){ZTCrashFrame frame;if(flight_read(head-count+1u+i,&frame))frame_write(fd,&frame);}
    put(fd,"flight_recorder_end\n");
}
/* Watchdog observes host progress, including intentional F12 pauses.
 * Missing samples are not proof of deadlock. Never stop or kill the child. */
#define STALL_SECONDS 10u
#define CHECKPOINT_SECONDS 30u
static const char *const event_names[]={"none","startup","runtime_replace_begin",
    "return_menu_begin","return_menu_complete","return_menu_rejected",
    "quickload_begin","quickload_complete","quickload_rejected","window_destroyed",
    "window_close_requested","escape_exit","q_exit","f12_paused","f12_resumed",
    "quicksave_complete","quicksave_rejected","frontend_error","frontend_closed",
    "normal_exit","error_exit","game_runtime_fault","x11_protocol_error","x11_io_error","frontend_cleanup_begin","frontend_cleanup_complete","other"};
static void last_event_write(int fd){
    unsigned id=atomic_load(&flight->last_event);
    put(fd,"last_game_event=");put(fd,id<sizeof event_names/sizeof event_names[0]?event_names[id]:"unknown");put(fd,"\n");
}
static unsigned monotonic_seconds(void){
    struct timespec ts;if(clock_gettime(CLOCK_MONOTONIC,&ts)!=0)return 0;
    return (unsigned)ts.tv_sec;
}
static void report_time(int fd){
    struct timespec ts;if(clock_gettime(CLOCK_REALTIME,&ts)==0)hex(fd,"unix_seconds=",(uintptr_t)ts.tv_sec);
}
/* Bounded observations from the parent; no ptrace or debugger. */
static void proc_observe(int fd,pid_t child,int threads){
    char path[128],line[512];
    snprintf(path,sizeof path,"/proc/%ld/status",(long)child);
    FILE *f=fopen(path,"r");put(fd,"proc_status_begin\n");
    if(f){
        unsigned lines=0;
        while(lines++<256u&&fgets(line,sizeof line,f)){
            static const char *const keys[]={"State:","VmPeak:","VmSize:","VmHWM:","VmRSS:","RssAnon:","RssFile:","RssShmem:","VmSwap:","Threads:","voluntary_ctxt_switches:","nonvoluntary_ctxt_switches:"};
            for(unsigned i=0;i<sizeof keys/sizeof keys[0];++i)if(strncmp(line,keys[i],strlen(keys[i]))==0){put(fd,line);break;}
        }
        fclose(f);
    }else put(fd,"unavailable\n");
    put(fd,"proc_status_end\n");
    if(!threads)return;
    snprintf(path,sizeof path,"/proc/%ld/task",(long)child);DIR *d=opendir(path);
    put(fd,"thread_waits_begin (kernel wait channels, not user-space stacks)\n");
    if(d){
        struct dirent *entry;unsigned count=0;
        while(count<32u&&(entry=readdir(d))!=NULL){
            char *end;long tid=strtol(entry->d_name,&end,10);
            if(*end||tid<=0)continue;
            ++count;hex(fd,"tid=",(uintptr_t)tid);
            snprintf(path,sizeof path,"/proc/%ld/task/%ld/wchan",(long)child,tid);
            f=fopen(path,"r");put(fd,"wchan=");
            if(f){if(fgets(line,sizeof line,f))put(fd,line);else put(fd,"unavailable");fclose(f);}else put(fd,"unavailable");
            put(fd,"\n");
        }
        if(count==32u)put(fd,"thread_list_limit=32\n");
        closedir(d);
    }else put(fd,"unavailable\n");
    put(fd,"thread_waits_end\n");
}
static void supervisor_snapshot(int fd,pid_t child,const char *event,unsigned age,unsigned elapsed,int stalled){
    put(fd,"event=");put(fd,event);put(fd,"\n");report_time(fd);
    hex(fd,"elapsed_seconds=",elapsed);hex(fd,"seconds_without_host_sample=",age);
    hex(fd,"last_stage=",atomic_load(&flight->stage));hex(fd,"last_host_phase=",atomic_load(&flight->phase));
    last_event_write(fd);proc_observe(fd,child,stalled);flight_write(fd,stalled?FLIGHT_COUNT:1u);
}
/* Retain the final 64 KiB of child stderr, including failures in libraries
 * that call exit() directly. Drain continuously and preserve normal console output. */
#define STDERR_TAIL_CAP 65536u
typedef struct { char bytes[STDERR_TAIL_CAP];size_t head,count; } StderrTail;
/* Never let a full inherited console pipe prevent the supervisor from reaping
 * the game or completing its report. Opening procfd creates an independent
 * open file description for pipes/terminals; do NOT change the launcher flags.
 * Regular files retain their original offset. Socket writes use MSG_DONTWAIT.
 * Console mirroring is best effort; the diagnostic tail is always retained. */
typedef struct { int fd,owned,is_socket; uintptr_t dropped; } ConsoleSink;
static ConsoleSink console_open(void){
    ConsoleSink c={.fd=-1};struct stat st;
    if(fstat(STDERR_FILENO,&st)!=0)return c;
    if(S_ISREG(st.st_mode)){c.fd=STDERR_FILENO;return c;}
    if(S_ISSOCK(st.st_mode)){c.fd=STDERR_FILENO;c.is_socket=1;return c;}
    if(S_ISFIFO(st.st_mode)||S_ISCHR(st.st_mode)){
        c.fd=open("/proc/self/fd/2",O_WRONLY|O_NONBLOCK|O_CLOEXEC|O_NOCTTY);
        c.owned=c.fd>=0;
    }
    return c;
}
static void console_write(ConsoleSink *c,const char *buf,size_t n){
    if(c->fd>=0){
        ssize_t w=c->is_socket?send(c->fd,buf,n,MSG_DONTWAIT|MSG_NOSIGNAL):write(c->fd,buf,n);
        if(w>0)n-=(size_t)w;
    }
    c->dropped+=(uintptr_t)n;
}
static void stderr_drain(int fd,StderrTail *tail,ConsoleSink *console){
    char buf[4096];
    for(unsigned batch=0;batch<64u;++batch){
        ssize_t n=read(fd,buf,sizeof buf);
        if(n<0&&errno==EINTR)continue;
        if(n<=0)break;
        for(ssize_t i=0;i<n;++i){tail->bytes[tail->head]=buf[i];tail->head=(tail->head+1u)%STDERR_TAIL_CAP;if(tail->count<STDERR_TAIL_CAP)++tail->count;}
        console_write(console,buf,(size_t)n);
    }
}
static void stderr_write(int fd,const StderrTail *tail){
    size_t start=(tail->head+STDERR_TAIL_CAP-tail->count)%STDERR_TAIL_CAP;
    size_t first=STDERR_TAIL_CAP-start;if(first>tail->count)first=tail->count;
    put(fd,"child_stderr_tail_begin\n");put_bytes(fd,tail->bytes+start,first);
    put_bytes(fd,tail->bytes,tail->count-first);put(fd,"\nchild_stderr_tail_end\n");
}
int zt_crash_supervise(void){
    /* No threads, X11, or audio have started when main calls this. */
    char path[4096],exe[4096];struct timespec now={0};int errpipe[2]={-1,-1};
    ssize_t n=readlink("/proc/self/exe",exe,sizeof exe-1);
    if(n<=0||(size_t)n>=sizeof exe-1)goto unavailable;
    exe[n]='\0';char *slash=strrchr(exe,'/');if(!slash)goto unavailable;*slash='\0';
    (void)clock_gettime(CLOCK_REALTIME,&now);
    int len=snprintf(path,sizeof path,"%s/zt_process_%lld-%09ld-%ld.log",exe,(long long)now.tv_sec,now.tv_nsec,(long)getpid());
    if(len<0||len>=(int)sizeof path)goto unavailable;
    int fd=open(path,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC,0600);if(fd<0)goto unavailable;
    Flight *shared=mmap(NULL,sizeof *shared,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    if(shared==MAP_FAILED){close(fd);unlink(path);goto unavailable;}
    atomic_init(&shared->head,0u);atomic_init(&shared->phase,0u);
    atomic_init(&shared->pulse,0u);atomic_init(&shared->stage,0u);atomic_init(&shared->last_event,0u);
    for(unsigned i=0;i<FLIGHT_COUNT;++i){atomic_init(&shared->slots[i].seq,0u);for(unsigned j=0;j<FLIGHT_WORDS;++j)atomic_init(&shared->slots[i].word[j],0u);}
    atomic_init(&shared->main_finished,0u);atomic_init(&shared->main_status,0u);
    atomic_init(&shared->runtime_fault,0u);atomic_init(&shared->fatal_signal,0u);atomic_init(&shared->fatal_tid,0u);
    if(pipe2(errpipe,O_CLOEXEC)!=0){munmap(shared,sizeof *shared);close(fd);unlink(path);goto unavailable;}
    if(fcntl(errpipe[0],F_SETFL,O_NONBLOCK)<0){munmap(shared,sizeof *shared);close(fd);unlink(path);goto unavailable;}
    sigset_t block,old;sigemptyset(&block);sigaddset(&block,SIGTERM);sigaddset(&block,SIGINT);sigaddset(&block,SIGHUP);
    if(sigprocmask(SIG_BLOCK,&block,&old)!=0){munmap(shared,sizeof *shared);close(fd);unlink(path);goto unavailable;}
    pid_t parent=getpid(),child=fork();
    if(child<0){sigprocmask(SIG_SETMASK,&old,NULL);munmap(shared,sizeof *shared);close(fd);unlink(path);goto unavailable;}
    flight=shared;
    if(child==0){close(fd);close(errpipe[0]);if(dup2(errpipe[1],STDERR_FILENO)<0)_exit(125);close(errpipe[1]);(void)prctl(PR_SET_PDEATHSIG,SIGTERM);if(getppid()!=parent)_exit(143);sigprocmask(SIG_SETMASK,&old,NULL);return -1;}
    close(errpipe[1]);errpipe[1]=-1;
    StderrTail tail={0};
    ConsoleSink console=console_open();
    supervised_pid=(sig_atomic_t)child;
    struct sigaction sa;memset(&sa,0,sizeof sa);sa.sa_handler=forward_signal;sigemptyset(&sa.sa_mask);
    (void)sigaction(SIGTERM,&sa,NULL);(void)sigaction(SIGINT,&sa,NULL);(void)sigaction(SIGHUP,&sa,NULL);
    (void)signal(SIGPIPE,SIG_IGN);
    sigprocmask(SIG_SETMASK,&old,NULL);
    put(fd,"Zero Tolerance R371 process supervisor\ncompiler=");put(fd,compiler_name);put(fd,"\n");hex(fd,"supervisor_pid=",(unsigned)parent);hex(fd,"game_pid=",(unsigned)child);
    put(fd,"event=game_started\n");report_time(fd);
    put(fd,"watchdog: no host sample for 10 seconds; diagnostic only; never terminates the game\ncheckpoint_interval_seconds=30\n");
    char notice[4200];int notice_len=snprintf(notice,sizeof notice,"Zero Tolerance process log: %s\n",path);
    if(notice_len>0&&(size_t)notice_len<sizeof notice)console_write(&console,notice,(size_t)notice_len);
    int status=0;struct rusage usage;memset(&usage,0,sizeof usage);pid_t got;
    unsigned began=monotonic_seconds(),last_progress=began,last_checkpoint=began;
    unsigned pulse=atomic_load(&flight->pulse);int stalled=0;
    for(;;){
        stderr_drain(errpipe[0],&tail,&console);
        got=wait4(child,&status,WNOHANG,&usage);
        if(got<0&&errno==EINTR)continue;
        if(got!=0)break;
        unsigned t=monotonic_seconds(),current=atomic_load(&flight->pulse);
        if(current!=pulse){
            pulse=current;last_progress=t;
            if(stalled){supervisor_snapshot(fd,child,"host_progress_resumed",0u,t-began,0);stalled=0;}
        }
        unsigned age=t-last_progress;
        if(!stalled&&age>=STALL_SECONDS){
            supervisor_snapshot(fd,child,"possible_host_stall",age,t-began,1);stalled=1;last_checkpoint=t;
        }else if(t-last_checkpoint>=CHECKPOINT_SECONDS){
            supervisor_snapshot(fd,child,"supervisor_checkpoint",age,t-began,0);last_checkpoint=t;
        }
        struct pollfd pfd={.fd=errpipe[0],.events=POLLIN};
        if(poll(&pfd,1,100)>0&&(pfd.revents&POLLHUP)&&!(pfd.revents&POLLIN)){const struct timespec delay={0,100000000L};(void)nanosleep(&delay,NULL);}
    }
    supervised_pid=0;
    stderr_drain(errpipe[0],&tail,&console);close(errpipe[0]);
    if(got==child){
        put(fd,"event=game_terminated\n");if(clock_gettime(CLOCK_REALTIME,&now)==0)hex(fd,"unix_seconds=",(uintptr_t)now.tv_sec);
        if(WIFSIGNALED(status)){hex(fd,"termination_signal=",(unsigned)WTERMSIG(status));hex(fd,"core_dump_flag=",WCOREDUMP(status)?1u:0u);}
        else if(WIFEXITED(status))hex(fd,"exit_status=",(unsigned)WEXITSTATUS(status));
        hex(fd,"peak_rss_kib=",(uintptr_t)usage.ru_maxrss);
        hex(fd,"last_host_phase=",atomic_load(&flight->phase));
        hex(fd,"last_stage=",atomic_load(&flight->stage));hex(fd,"elapsed_seconds=",monotonic_seconds()-began);
        hex(fd,"seconds_without_host_sample=",monotonic_seconds()-last_progress);
        hex(fd,"stall_pending=",(unsigned)stalled);last_event_write(fd);
        unsigned completed=atomic_load(&flight->main_finished);
        unsigned signaled=atomic_load(&flight->fatal_signal);
        hex(fd,"main_finish_marker=",completed);hex(fd,"main_reported_status=",atomic_load(&flight->main_status));
        hex(fd,"handler_signal=",signaled);hex(fd,"handler_tid=",atomic_load(&flight->fatal_tid));
        int clean=WIFEXITED(status)&&WEXITSTATUS(status)==0&&completed&&atomic_load(&flight->main_status)==0&&!signaled&&!atomic_load(&flight->runtime_fault);
        hex(fd,"runtime_fault_seen=",atomic_load(&flight->runtime_fault));
        put(fd,clean?"termination_class=clean_main_return\n":WIFSIGNALED(status)?"termination_class=signal\n":!completed?"termination_class=exit_without_main_finish\n":atomic_load(&flight->runtime_fault)?"termination_class=runtime_fault\n":"termination_class=error_main_return\n");
        hex(fd,"console_mirror_dropped_bytes=",console.dropped);
        stderr_write(fd,&tail);flight_write(fd,clean?1u:FLIGHT_COUNT);
    }else{put(fd,"event=wait_failed\n");hex(fd,"errno=",(unsigned)errno);}
    if(console.owned)close(console.fd);
    put(fd,"process_report_complete\n");(void)fdatasync(fd);close(fd);munmap(shared,sizeof *shared);flight=&local_flight;
    return got!=child?125:WIFEXITED(status)?WEXITSTATUS(status):WIFSIGNALED(status)?128+WTERMSIG(status):125;
unavailable:
    if(errpipe[0]>=0)close(errpipe[0]);
    if(errpipe[1]>=0)close(errpipe[1]);
    fprintf(stderr,"Zero Tolerance: process supervisor unavailable; continuing with internal reporter. Check executable directory permissions.\n");return -1;
}
static void sample_write(int fd){
    put(fd,"Last published game snapshot (individual fields; not a fault-time state dump):\n");
    hex(fd,"stage=",atomic_load_explicit(&stage_sample,memory_order_relaxed));
    hex(fd,"last_game_pc=",atomic_load_explicit(&pc_sample,memory_order_relaxed));
    hex(fd,"last_vblank_low32=",atomic_load_explicit(&vblank_sample,memory_order_relaxed));
    hex(fd,"level_selector=",atomic_load_explicit(&level_sample,memory_order_relaxed));
    hex(fd,"host_phase=",atomic_load_explicit(&host_phase,memory_order_relaxed));
    hex(fd,"settings_mask=",atomic_load_explicit(&settings_sample,memory_order_relaxed));
    unsigned head=atomic_load(&flight->head);ZTCrashFrame frame;
    if(head&&flight_read(head,&frame))frame_write(fd,&frame);
    put(fd,"stage: 0=startup, 1=ROM loading, 2=frontend, 3=game VBlank, 4=shutdown, 5=F12 paused\n"
           "host_phase: 0=idle, 1=VBlank handoff, 2=render, 3=paused, 4=quickload, 5=return menu, 6=runtime replace\n"
           "settings: bit0 extended inventory, bit1 responsive movement, bit2 smooth presentation, bit3 window-resolution 3D, bit4 pain sounds, bit5 requested inventory, bit6 frame stabilization, bit7 gameplay\n");
}
/* Linux memory mappings identify the image containing a host PC, even in
 * a shared library. Bounded copy using only signal-safe I/O. */
static void crash_maps(int fd){
    int maps=open("/proc/self/maps",O_RDONLY|O_CLOEXEC);if(maps<0)return;
    char buf[4096];size_t remain=256u*1024u;
    put(fd,"memory_maps_begin\n");
    while(remain){ssize_t n=read(maps,buf,remain<sizeof buf?remain:sizeof buf);if(n>0){put_bytes(fd,buf,(size_t)n);remain-=(size_t)n;}else if(n<0&&errno==EINTR)continue;else break;}
    close(maps);put(fd,"\nmemory_maps_end\n");
}
static void fatal_handler(int sig,siginfo_t *info,void *ctx){
    int saved=errno,fd;
    const char *path=primary;
    if(atomic_flag_test_and_set_explicit(&reporting,memory_order_relaxed)){
        _exit(128+sig);
    }
    atomic_store(&flight->fatal_tid,(unsigned)syscall(SYS_gettid));
    atomic_store(&flight->fatal_signal,(unsigned)sig);
    fd=path[0]?open(path,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC,0600):-1;
    if(session_fd>=0){
        put(session_fd,"event=fatal_signal\n");hex(session_fd,"signal=",(unsigned)sig);
#if defined(__x86_64__) && defined(REG_RIP)
        if(ctx)hex(session_fd,"host_instruction_pointer=",(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[REG_RIP]);
#endif
        sample_write(session_fd);
    }
    if(fd>=0){
        put(fd,"Zero Tolerance crash report\nkind=native_fatal_signal\nrevision=");put(fd,revision_text);put(fd,"\n");
        put(fd,"compiler=");put(fd,compiler_name);put(fd,"\n");
        const char *name=sig==SIGSEGV?"SIGSEGV":sig==SIGBUS?"SIGBUS":sig==SIGILL?"SIGILL":sig==SIGFPE?"SIGFPE":sig==SIGABRT?"SIGABRT":sig==SIGTERM?"SIGTERM":sig==SIGINT?"SIGINT":sig==SIGHUP?"SIGHUP":"unknown";
        put(fd,"signal_name=");put(fd,name);put(fd,"\n");
        hex(fd,"signal=",(unsigned)sig);hex(fd,"pid=",(unsigned)getpid());hex(fd,"fault_thread_tid=",(unsigned)syscall(SYS_gettid));
        hex(fd,"fault_thread_role=",worker_role);
        put(fd,"thread roles: 0=main or unregistered, 1=game, 2=render, 3=overlay, 4=audio\n");
        uintptr_t handler_sp=(uintptr_t)&saved;
        hex(fd,"handler_on_alternate_stack=",handler_sp>=alt_low&&handler_sp<alt_high);
        struct timespec now;
        if(clock_gettime(CLOCK_REALTIME,&now)==0)hex(fd,"crash_unix_seconds=",(uintptr_t)now.tv_sec);
        hex(fd,"executable_load_base=",executable_base);
        if(info){hex(fd,"si_code=",(unsigned)info->si_code);
            if(info->si_code>0&&(sig==SIGSEGV||sig==SIGBUS||sig==SIGILL||sig==SIGFPE))
                hex(fd,"fault_address=",(uintptr_t)info->si_addr);}
#if defined(__x86_64__) && defined(REG_RIP)
        if(ctx){hex(fd,"host_instruction_pointer=",(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[REG_RIP]);
            hex(fd,"host_stack_pointer=",(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[REG_RSP]);
            hex(fd,"host_frame_pointer=",(uintptr_t)((ucontext_t *)ctx)->uc_mcontext.gregs[REG_RBP]);
            const greg_t *g=((ucontext_t *)ctx)->uc_mcontext.gregs;
            hex(fd,"host_rax=",(uintptr_t)g[REG_RAX]);
            hex(fd,"host_rbx=",(uintptr_t)g[REG_RBX]);
            hex(fd,"host_rcx=",(uintptr_t)g[REG_RCX]);
            hex(fd,"host_rdx=",(uintptr_t)g[REG_RDX]);
            hex(fd,"host_rsi=",(uintptr_t)g[REG_RSI]);
            hex(fd,"host_rdi=",(uintptr_t)g[REG_RDI]);
            hex(fd,"host_r8=",(uintptr_t)g[REG_R8]);
            hex(fd,"host_r9=",(uintptr_t)g[REG_R9]);
            hex(fd,"host_r10=",(uintptr_t)g[REG_R10]);
            hex(fd,"host_r11=",(uintptr_t)g[REG_R11]);
            hex(fd,"host_r12=",(uintptr_t)g[REG_R12]);
            hex(fd,"host_r13=",(uintptr_t)g[REG_R13]);
            hex(fd,"host_r14=",(uintptr_t)g[REG_R14]);
            hex(fd,"host_r15=",(uintptr_t)g[REG_R15]);
            hex(fd,"host_efl=",(uintptr_t)g[REG_EFL]);
        }
#else
        (void)ctx;
#endif
        last_event_write(fd);sample_write(fd);flight_write(fd,FLIGHT_COUNT);crash_maps(fd);close(fd);
        put(STDERR_FILENO,"Zero Tolerance fatal signal; crash report: ");put(STDERR_FILENO,path);put(STDERR_FILENO,"\n");
    }else put(STDERR_FILENO,"Zero Tolerance fatal signal; unable to create crash report.\n");
    /* SA_RESETHAND restored the default disposition on entry. Re-raise
     * on this thread; the signal is delivered after this handler returns. */
    errno=saved;if(raise(sig)!=0)_exit(128+sig);
}
static void session_exit(void){
    if(session_fd>=0&&!finished){put(session_fd,"event=exit_without_main_result\n");sample_write(session_fd);}
}
void zt_crash_phase(unsigned phase){atomic_store_explicit(&host_phase,phase,memory_order_relaxed);atomic_store(&flight->phase,phase);}
void zt_crash_event(const char *event){
    if(strcmp(event,"heartbeat")!=0){
        unsigned id=1u;while(id+1u<sizeof event_names/sizeof event_names[0]&&strcmp(event,event_names[id])!=0)++id;
        atomic_store(&flight->last_event,id);
    }
    if(session_fd<0)return;
    put(session_fd,"event=");put(session_fd,event);put(session_fd,"\n");
    struct timespec ts;
    if(clock_gettime(CLOCK_REALTIME,&ts)==0)hex(session_fd,"unix_seconds=",(uintptr_t)ts.tv_sec);
    sample_write(session_fd);
}
void zt_crash_finish(int status){
    if(session_fd>=0){hex(session_fd,"exit_status=",(unsigned)status);
        zt_crash_event(status==0?"normal_exit":"error_exit");}
    finished=1;
    atomic_store(&flight->main_status,(unsigned)status);atomic_store(&flight->main_finished,1u);
}
void zt_crash_init(const char *revision){
    struct timespec ts={0};struct sigaction sa;stack_t ss;
    if(initialized)return;
    initialized=1;
    Dl_info image_info;
    if(dladdr(&initialized,&image_info))executable_base=(uintptr_t)image_info.dli_fbase;
    (void)snprintf(revision_text,sizeof revision_text,"%s",revision?revision:"unknown");
    ssize_t n=readlink("/proc/self/exe",directory,sizeof directory-1);
    if(n>0&&(size_t)n<sizeof directory-1){directory[n]='\0';char *p=strrchr(directory,'/');if(p==directory)p[1]='\0';else if(p)*p='\0';else directory[0]='\0';}
    else directory[0]='\0';
    (void)clock_gettime(CLOCK_REALTIME,&ts);
    (void)snprintf(stamp,sizeof stamp,"%lld-%09ld-%ld",(long long)ts.tv_sec,ts.tv_nsec,(long)getpid());
    if(!directory[0]||snprintf(primary,sizeof primary,"%s/zt_crash_%s_native.log",directory,stamp)>=(int)sizeof primary)primary[0]='\0';
    if(directory[0]&&snprintf(session_path,sizeof session_path,"%s/zt_session_%s.log",directory,stamp)<(int)sizeof session_path)
        session_fd=open(session_path,O_WRONLY|O_CREAT|O_EXCL|O_APPEND|O_CLOEXEC,0600);
    if(session_fd<0)fprintf(stderr,"Zero Tolerance: cannot create session log beside executable (%s). Check directory write permissions.\n",directory[0]?directory:"unresolved executable path");
    else{
        put(session_fd,"Zero Tolerance session diagnostic\nrevision=");put(session_fd,revision_text);
        put(session_fd,"\ncompiler=");put(session_fd,compiler_name);put(session_fd,"\n");
        hex(session_fd,"pid=",(unsigned)getpid());hex(session_fd,"executable_load_base=",executable_base);
        put(session_fd,"cheats_mask: bit0 infinite health, bit1 infinite ammo, bit2 invincibility, bit3 no-clipping, bit4 disable knockback\n"
            "player_xy: upper16 X, lower16 Y; player_angle_vertical: upper16 angle, lower16 vertical\n");
        zt_crash_event("startup");
        fprintf(stderr,"Zero Tolerance session log: %s\n",session_path);
        (void)atexit(session_exit);
    }
    memset(&ss,0,sizeof ss);ss.ss_sp=alternate_stack;ss.ss_size=sizeof alternate_stack;
    int stack_ok=sigaltstack(&ss,NULL)==0;
    if(stack_ok){alt_low=(uintptr_t)alternate_stack;alt_high=alt_low+sizeof alternate_stack;}
    else fprintf(stderr,"Zero Tolerance: main alternate signal stack unavailable\n");
    memset(&sa,0,sizeof sa);sigfillset(&sa.sa_mask);sa.sa_sigaction=fatal_handler;
    sa.sa_flags=SA_SIGINFO|SA_RESETHAND|SA_ONSTACK;
    const int signals[]={SIGSEGV,SIGBUS,SIGILL,SIGFPE,SIGABRT,SIGTERM,SIGINT,SIGHUP};
    for(size_t i=0;i<sizeof signals/sizeof signals[0];++i)
        if(sigaction(signals[i],&sa,NULL)!=0)fprintf(stderr,"Crash handler installation failed for signal %d\n",signals[i]);
}
void zt_crash_sample(unsigned stage,uint32_t pc,uint32_t vblank,unsigned level,unsigned settings){
    atomic_store_explicit(&stage_sample,stage,memory_order_relaxed);
    atomic_store(&flight->stage,stage);atomic_fetch_add(&flight->pulse,1u);
    atomic_store_explicit(&pc_sample,pc,memory_order_relaxed);
    atomic_store_explicit(&vblank_sample,vblank,memory_order_relaxed);
    atomic_store_explicit(&level_sample,level,memory_order_relaxed);
    atomic_store_explicit(&settings_sample,settings,memory_order_relaxed);
    struct timespec ts;
    if(session_fd>=0&&clock_gettime(CLOCK_MONOTONIC,&ts)==0&&
        (!last_heartbeat||ts.tv_sec-last_heartbeat>=2)){
        last_heartbeat=ts.tv_sec;zt_crash_event("heartbeat");
    }
}
FILE *zt_crash_runtime_open(const char *reason,int state,uint32_t pc,uint32_t info){
    if(!initialized)return NULL;
    char path[4096];int fd=-1;
    atomic_store(&flight->runtime_fault,1u);
    zt_crash_event("game_runtime_fault");
    unsigned serial=++runtime_serial;
    int n=snprintf(path,sizeof path,"%s/zt_crash_%s_runtime_%u.log",directory,stamp,serial);
    if(directory[0]&&n>0&&n<(int)sizeof path)fd=open(path,O_WRONLY|O_CREAT|O_EXCL|O_CLOEXEC,0600);
    if(fd<0){fprintf(stderr,"Unable to create runtime crash report\n");return NULL;}
    if(session_fd>=0){put(session_fd,"runtime_report=");put(session_fd,path);put(session_fd,"\n");}
    FILE *f=fdopen(fd,"w");if(!f){close(fd);return NULL;}
    fprintf(f,"Zero Tolerance crash report\nkind=game_runtime_fault\nrevision=%s\ncompiler=%s\nreason=%s\nstate=%d\nfault_pc=%06X\nfault_info=%08X\n",revision_text,compiler_name,reason,state,pc,info);
    if(fflush(f)==0)sample_write(fd);
    fprintf(stderr,"Zero Tolerance runtime fault; crash report: %s\n",path);
    return f;
}
