#ifndef ZT_NATIVE_CRASH_WORKER_R355_H
#define ZT_NATIVE_CRASH_WORKER_R355_H
#include <pthread.h>
enum { ZT_CRASH_GAME=1, ZT_CRASH_RENDER=2, ZT_CRASH_OVERLAY=3, ZT_CRASH_AUDIO=4 };
int zt_crash_worker_create(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *, unsigned);
#ifdef ZT_R355_WORKER_CRASH
#define ZT_WORKER_CREATE(t,a,f,v,r) zt_crash_worker_create(t,a,f,v,r)
#else
#define ZT_WORKER_CREATE(t,a,f,v,r) pthread_create(t,a,f,v)
#endif
#endif
