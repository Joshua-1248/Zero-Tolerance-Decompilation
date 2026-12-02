/* Test-only census of real guest indirect-transfer pairs. Never linked into production. */
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#define N 16384u
static struct {uint32_t site,target;uint64_t count;} edges[N];
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static pthread_once_t once=PTHREAD_ONCE_INIT;
static void report(void){
 for(unsigned i=0;i<N;i++)if(edges[i].count)
  fprintf(stderr,"EDGE %06" PRIX32 " %06" PRIX32 " %" PRIu64 "\n",edges[i].site,edges[i].target,edges[i].count);
}
static void init(void){assert(!atexit(report));}
void zt_r362_observe(uint32_t site,uint32_t target){
 pthread_once(&once,init);pthread_mutex_lock(&lock);
 unsigned i=(unsigned)(((uint64_t)site*UINT64_C(2654435761)+target*UINT64_C(2246822519))&(N-1u));
 for(unsigned n=0;n<N;n++,i=(i+1u)&(N-1u)){
  if(!edges[i].count || (edges[i].site==site&&edges[i].target==target)){
   edges[i].site=site;edges[i].target=target;edges[i].count++;
   pthread_mutex_unlock(&lock);return;
  }
 }
 abort();
}
