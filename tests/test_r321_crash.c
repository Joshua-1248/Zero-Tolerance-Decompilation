#define _GNU_SOURCE
#include "native_crash_r321.h"
#include "native_game_r158.h"
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
static void *worker(void *unused){(void)unused;raise(SIGABRT);return NULL;}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    zt_crash_init("R321-test");
    zt_crash_sample(3,0x1442,123,0x2b,31);
    if(!strcmp(argv[1],"clean"))return 0;
    if(!strcmp(argv[1],"fault")){
        ZTR158Game *g=calloc(1,sizeof *g);if(!g)return 3;
        g->state=ZT_R158_FAULTED;g->cpu.fault_pc=0x123456;g->cpu.fault_info=0xcafebabe;g->cpu.last_pc=0x1442;g->ram[0x28fc]=0x2b;
        g->r322_inventory_fault.stage=ZT_INV_CYCLE_POST_SYNC;
        g->r322_inventory_fault.result=-5;g->r322_inventory_fault.sync_result=-6;
        g->r322_inventory_fault.sp_before=0xffeff4;g->r322_inventory_fault.sp_after=0xffeff8;
        g->r322_inventory_fault.kind[14]=0;g->r322_inventory_fault.kind[3]=2;g->r322_inventory_fault.amount[3]=768;
        g->r322_inventory_fault.before[0x104f-0x1036]=2;g->r322_inventory_fault.original_return[0x104f-0x1036]=3;g->r322_inventory_fault.after[0x104f-0x1036]=3;
        for(int i=0;i<2;i++){
            FILE *f=zt_crash_runtime_open("controlled fixture",g->state,g->cpu.fault_pc,g->cpu.fault_info);
            if(!f||zt_r321_game_fault_details(g,f)||fclose(f))return 4;
        }
        free(g);return 0;
    }
    if(!strcmp(argv[1],"segv")){
        void *p=mmap(NULL,4096,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
        if(p==MAP_FAILED)return 5;
        *(volatile unsigned char *)p=1;return 6;
    }
    if(!strcmp(argv[1],"worker")){
        pthread_t t;if(pthread_create(&t,NULL,worker,NULL))return 7;
        pthread_join(t,NULL);return 8;
    }
    int sig=atoi(argv[1]);raise(sig);return 9;
}
