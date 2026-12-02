/* Compile against the parent or current native_destripe_r265.h at the
 * same optimization level. Optional private raw screenshot: W H FILE. */
#include "native_destripe_r265.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <inttypes.h>
static void bench(const char *name,const uint32_t *original,unsigned w,unsigned h){
    const size_t n=(size_t)w*h;uint32_t *p=malloc(n*sizeof *p);if(!p)exit(1);
    double ms=0;unsigned changed=0;uint64_t hash=UINT64_C(14695981039346656037);
    for(unsigned i=0;i<24;i++){
        memcpy(p,original,n*sizeof *p);clock_t t=clock();
        changed=zt_r265_destripe_rows(p,w,w,h);ms+=1000.0*(clock()-t)/CLOCKS_PER_SEC;
    }
    for(size_t i=0;i<n;i++){hash^=p[i];hash*=UINT64_C(1099511628211);}
    printf("%s %ux%u: changed=%u hash=%016" PRIx64 " mean CPU ms=%.3f\n",name,w,h,changed,hash,ms/24);free(p);
}
int main(int argc,char **argv){
    unsigned w=1646,h=514;size_t n=(size_t)w*h;uint32_t *p=malloc(n*sizeof *p);if(!p)return 1;
    for(size_t i=0;i<n;i++)p[i]=0x604020;
    bench("uniform",p,w,h);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)p[(size_t)y*w+x]=x>300&&x<480&&y>90&&y<450?((x/6)&1u?0xa08060:0x604020):0;
    bench("sparse stripes",p,w,h);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)p[(size_t)y*w+x]=(x/6)&1u?0xa08060:0x604020;
    bench("dense stripes",p,w,h);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)p[(size_t)y*w+x]=((x*31337u+y*7717u)^(x*y*567u))&0xffffffu;
    bench("nonrepeating",p,w,h);free(p);
    if(argc==4){w=(unsigned)atoi(argv[1]);h=(unsigned)atoi(argv[2]);if(!w||w>4096||!h||h>4096)return 2;n=(size_t)w*h;p=malloc(n*sizeof *p);if(!p)return 1;FILE *f=fopen(argv[3],"rb");if(!f||fread(p,sizeof *p,n,f)!=n)return 2;fclose(f);bench("private screenshot",p,w,h);free(p);}
    return 0;
}
