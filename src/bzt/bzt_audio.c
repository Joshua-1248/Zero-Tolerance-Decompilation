#include "bzt_audio.h"
#include <string.h>
#include <openssl/evp.h>
/* The entire driver and init stub are identical, not just their headers.
 * Validate the loaded program itself before entering the shared native C. */
static int digest_matches(const uint8_t *bytes,size_t n,const char *hex){
 unsigned char digest[32];unsigned len=0;
 if(!EVP_Digest(bytes,n,digest,&len,EVP_sha256(),NULL)||len!=32)return 0;
 static const char alphabet[]="0123456789abcdef";
 for(unsigned i=0;i<32;i++)if(hex[2*i]!=alphabet[digest[i]>>4]||hex[2*i+1]!=alphabet[digest[i]&15])return 0;
 return 1;
}
int bzt_z80_load(const BZTProfile *p,const uint8_t *rom,size_t size,ZTZ80 *z,int program){
 if(!p||p!=bzt_profile(p->revision)||!rom||size!=p->size||!z||!z->ram)return -1;
 size_t off,n;const char *hash;
 if(program==ZT_Z80_PROG_DRIVER){off=p->revision==BZT_PROTOTYPE_3M?0x2a470u:0x5eb68u;n=0x188cu;hash="5b73ac0d7306bea6a560c713115c91f1522b166de1ce0684a74b10d920ed0d39";}
 else if(program==ZT_Z80_PROG_STUB){off=0x2c4u;n=0x26u;hash="2eaa830f89e9443f07c1c637df822f83d6a9e17d6a797c32947e20fd2435bb01";}
 else return -1;
 if(off>size||size-off<n||!digest_matches(rom+off,n,hash))return -1;
 memcpy(z->ram,rom+off,n);z->program=program;z->pc=0;return 0;
}
int bzt_z80_run(ZTZ80 *z){
 if(!z||!z->ram||z->fault)return -1;
 if(z->program==ZT_Z80_PROG_DRIVER)zt_z80_run_driver(z);
 else if(z->program==ZT_Z80_PROG_STUB)zt_z80_run_stub(z);
 else return -1;
 return z->fault?-2:0;
}

/* Attach the original driver after the 68000 has uploaded it and enqueued
 * its startup commands. Never reload the image over live queue cursors. */
int bzt_z80_attach_driver(const BZTProfile *p,const uint8_t *rom,size_t size,ZTZ80 *z){
 if(!p||p!=bzt_profile(p->revision)||!rom||size!=p->size||!z||!z->ram)return -1;
 const size_t off=p->revision==BZT_PROTOTYPE_3M?0x2a470u:0x5eb68u;
 const size_t n=0x188cu;
 if(off>size||size-off<n||!digest_matches(rom+off,n,"5b73ac0d7306bea6a560c713115c91f1522b166de1ce0684a74b10d920ed0d39"))return -1;
 if(memcmp(z->ram,rom+off,0x36u)||memcmp(z->ram+0x38u,rom+off+0x38u,n-0x38u)||z->ram[0x36]>=64||z->ram[0x37]>=64)return -1;
 z->program=ZT_Z80_PROG_DRIVER;z->pc=0;z->sp=0xffffu;z->a=z->f=0xffu;return 0;
}
