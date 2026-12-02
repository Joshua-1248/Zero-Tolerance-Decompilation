#define _POSIX_C_SOURCE 200809L
#include "native_crash_r321.h"
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main(int argc,char **argv){
    int status=zt_crash_supervise();
    if(status>=0)return status;
    zt_crash_init("R340-fixture");
    for(unsigned i=1;i<=520;++i){
        ZTCrashFrame frame={.vblank=i,.level=32,.pc=0x11284};
        zt_crash_frame(&frame);zt_crash_sample(3,frame.pc,i,32,0);
    }
    char buf[4096];memset(buf,'X',sizeof buf);
    for(unsigned i=0;i<40;++i){
        size_t at=0;while(at<sizeof buf){ssize_t w=write(2,buf+at,sizeof buf-at);if(w<=0)return 99;at+=(size_t)w;}
    }
    static const char marker[]="\nR340 LAST STDERR MARKER\n";
    if(write(2,marker,sizeof marker-1)!=(ssize_t)(sizeof marker-1))return 98;
    if(argc>1&&!strcmp(argv[1],"kill"))raise(SIGKILL);
    if(argc>1&&!strcmp(argv[1],"segv"))raise(SIGSEGV);
    if(argc>1&&!strcmp(argv[1],"zero"))_exit(0);
    zt_crash_finish(0);return 0;
}
