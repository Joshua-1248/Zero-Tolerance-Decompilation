#define _POSIX_C_SOURCE 200809L
#include "zt_inventory_persist_r309.h"
#include <openssl/sha.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
/* Canonical byte layout, not a C struct dump. All integers big endian. */
static const uint8_t magic[8]={'Z','T','I','N','V',0,1,0};
static const uint8_t retail[32]={0x02,0xe9,0x8d,0x4d,0xbf,0x68,0xc2,0x27,0x9b,0xf1,0x47,0x1b,0xfc,0x7d,0xf4,0xd6,0xb8,0xdc,0x86,0x44,0x35,0x58,0x2b,0xee,0xa9,0x2d,0x29,0x15,0xfe,0xbd,0x0e,0xeb};
static int identity(const uint8_t *rom,size_t n,const uint8_t *password){
 uint8_t digest[32];if(!rom||!password||n!=2097152||!SHA256(rom,n,digest)||memcmp(retail,digest,32))return -1;
 /* Original alphabet at $585EA. Case-sensitive; no whitespace normalization. */
 for(unsigned i=0;i<9;i++)if(!memchr(rom+0x585ea,password[i],64))return -1;
 return 0;
}
static int validate(const struct zt_native_bank *b,struct zt_scroll_view *v){
 if(!b||b->bank.reserved!=14||b->active_mask>31||zt_scroll_project(&b->bank.cursor,b->bank.items,b->bank.reserved,v))return -1;
 static const unsigned kinds[]={9,6,1,3,5};unsigned owned=0;
 for(unsigned i=0;i<15;i++)for(unsigned j=0;j<5;j++)if(b->bank.items[i].kind==kinds[j])owned|=1u<<j;
 if(b->active_mask&~owned)return -1;
 return 0;
}
int zt_r309_encode(uint8_t out[160],const struct zt_native_bank *b,const uint8_t password[9],const uint8_t *rom,size_t n){
 struct zt_scroll_view v;uint8_t rec[160]={0};
 if(!out||identity(rom,n,password)||validate(b,&v))return -1;
 memcpy(rec,magic,8);memcpy(rec+8,retail,32);memcpy(rec+40,password,9);
 rec[49]=b->bank.cursor.first;rec[50]=b->bank.cursor.selected;rec[51]=b->bank.reserved;rec[52]=b->active_mask;
 for(unsigned i=0;i<15;i++){const struct zt_scroll_item *x=&b->bank.items[i];uint8_t *p=rec+53+5*i;p[0]=(uint8_t)(x->kind>>8);p[1]=(uint8_t)x->kind;p[2]=(uint8_t)(x->amount>>8);p[3]=(uint8_t)x->amount;p[4]=x->status;}
 if(!SHA256(rec,128,rec+128))return -1;
 memcpy(out,rec,sizeof rec);return 0;
}
int zt_r309_decode(struct zt_native_bank *out,const uint8_t *rec,size_t len,const uint8_t password[9],const uint8_t *rom,size_t n){
 uint8_t digest[32];struct zt_native_bank b={0};
 if(!out||!rec||len!=160||identity(rom,n,password)||memcmp(rec,magic,8)||memcmp(rec+8,retail,32)||memcmp(rec+40,password,9)||!SHA256(rec,128,digest)||memcmp(rec+128,digest,32))return -1;
 b.bank.cursor=(struct zt_scroll){rec[49],rec[50]};b.bank.reserved=rec[51];b.active_mask=rec[52];
 for(unsigned i=0;i<15;i++){const uint8_t *p=rec+53+5*i;b.bank.items[i]=(struct zt_scroll_item){(uint16_t)((unsigned)p[0]<<8|p[1]),(uint16_t)((unsigned)p[2]<<8|p[3]),p[4]};}
 if(validate(&b,&b.view.view))return -1;
 *out=b;return 0;
}
static int write_all(int fd,const uint8_t *p,size_t n){while(n){ssize_t k=write(fd,p,n);if(k<0&&errno==EINTR)continue;if(k<=0)return -1;p+=k;n-=(size_t)k;}return 0;}
int zt_r309_save(const char *path,const struct zt_native_bank *b,const uint8_t password[9],const uint8_t *rom,size_t n){
 uint8_t rec[160];if(!path||!*path||zt_r309_encode(rec,b,password,rom,n))return -1;
 size_t len=strlen(path);if(len>4096)return -1;
 char *tmp=malloc(len+12);if(!tmp)return -1;memcpy(tmp,path,len);memcpy(tmp+len,".tmp.XXXXXX",12);
 int fd=mkstemp(tmp),rc=-1;
 if(fd>=0){int good=!write_all(fd,rec,sizeof rec)&&!fsync(fd);if(close(fd))good=0;if(good&&!link(tmp,path))rc=0;unlink(tmp);}
 free(tmp);return rc;
}
int zt_r309_load(struct zt_native_bank *out,const char *path,const uint8_t password[9],const uint8_t *rom,size_t n){
 if(!out||!path)return -1;
 int fd=open(path,O_RDONLY|O_NOFOLLOW|O_NONBLOCK);if(fd<0)return -1;
 uint8_t rec[161];size_t used=0;struct stat st;int rc=-1;
 if(fstat(fd,&st)||!S_ISREG(st.st_mode)||st.st_size!=160)goto end;
 while(used<sizeof rec){ssize_t k=read(fd,rec+used,sizeof rec-used);if(k<0&&errno==EINTR)continue;if(k<0)goto end;if(!k)break;used+=(size_t)k;}
 rc=zt_r309_decode(out,rec,used,password,rom,n);
end: close(fd);return rc;
}
