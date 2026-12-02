#include "bzt_native.h"
#include "bzt_map.h"
#include "boot_stage2.h"
#include <stdlib.h>
#include "rom_discovery.h"
#include <openssl/evp.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
static const BZTProfile profiles[] = {
 {BZT_PROTOTYPE_3M,"3 MiB prototype",3145728u,"8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0",0xA46u,0x8F8u,0x2154u,0x217Au},
 {BZT_JUNE_23,"June 23, 1995 prototype",2097152u,"1e7edd0cd1273e15eeb7054cd95c3413f1ff4b5db2472343c390d433328eb762",0xA46u,0x8F8u,0x2122u,0x2148u}
};
const BZTProfile *bzt_profile(BZTRevision revision) {
 for(size_t i=0;i<sizeof profiles/sizeof *profiles;i++) if(profiles[i].revision==revision)return &profiles[i];
 return NULL;
}
const BZTProfile *bzt_identify_file(const char *path) {
 struct stat st;
 if(!path||stat(path,&st)||!S_ISREG(st.st_mode)||(st.st_size!=2097152&&st.st_size!=3145728))return NULL;
 FILE *f=fopen(path,"rb"); if(!f)return NULL;
 EVP_MD_CTX *ctx=EVP_MD_CTX_new(); unsigned char buf[8192],digest[32]; unsigned n=0; size_t total=0,got; char hex[65];
 int ok=ctx&&EVP_DigestInit_ex(ctx,EVP_sha256(),NULL)==1;
 while(ok&&(got=fread(buf,1,sizeof buf,f))!=0){total+=got;if(total>3145728u||EVP_DigestUpdate(ctx,buf,got)!=1)ok=0;}
 if(ferror(f))ok=0;
 if(ok)ok=EVP_DigestFinal_ex(ctx,digest,&n)==1&&n==32u;
 EVP_MD_CTX_free(ctx); fclose(f); if(!ok)return NULL;
 for(unsigned i=0;i<32;i++)snprintf(hex+2*i,3,"%02x",digest[i]);
 for(size_t i=0;i<sizeof profiles/sizeof *profiles;i++)if(total==profiles[i].size&&!strcmp(hex,profiles[i].sha256))return &profiles[i];
 return NULL;
}
const BZTProfile *bzt_find_rom(char *path,size_t capacity) {
 char dir[4096]; if(!path||!capacity)return NULL; path[0]=0;
 if(zt_rom_executable_directory(dir,sizeof dir))return NULL;
 for(size_t i=0;i<sizeof profiles/sizeof *profiles;i++)if(zt_rom_find_in_directory(dir,profiles[i].sha256,profiles[i].size,path,capacity)==1)return &profiles[i];
 return NULL;
}
/* Both cartridge spans are byte-identical: call the retained retail code.
 * No BZT copy of controller or RNG logic is maintained. */
uint8_t bzt_controller_decode(uint8_t a,uint8_t b){return zt_controller_decode_8f8(a,b);}
uint32_t bzt_step_seed(uint32_t seed){return zt_step_seed_a5c(seed);}
int bzt_controller_probe(const ZTBus *bus,ZTControllerResult *out){return zt_controller_probe_8f8(bus,out);}

/* Table bytes exactly match the original VDP register data. Do not claim the
 * surrounding BZT VDP setup control flow has been reconstructed. */
int bzt_read_vdp_table(const BZTProfile *profile,const uint8_t *rom,size_t size,unsigned alternate,uint16_t words[19]){
 if(!profile||!rom||!words||size!=profile->size||alternate>1)return -1;
 size_t off=alternate?profile->vdp_table_b:profile->vdp_table_a;
 if(off>size||size-off<38u)return -1;
 for(unsigned i=0;i<19;i++)words[i]=(uint16_t)((uint16_t)rom[off+i*2]<<8|rom[off+i*2+1]);
 return 0;
}
int bzt_probe(const char *path,char *status,size_t capacity){
 const BZTProfile *p=bzt_identify_file(path);
 if(!status||!capacity)return -1;
 if(!p){snprintf(status,capacity,"Missing or unsupported Beyond Zero Tolerance ROM.");return -1;}
 /* The selector now validates the real region headers instead of reporting
  * only cartridge identity. Never enter retail gameplay with this image. */
 uint8_t *rom=malloc(p->size);FILE *f=fopen(path,"rb");
 if(!rom||!f){free(rom);if(f)fclose(f);snprintf(status,capacity,"Beyond ROM could not be read.");return -1;}
 int ok=fread(rom,1,p->size,f)==p->size&&fgetc(f)==EOF&&!ferror(f);fclose(f);
 unsigned char digest[32];unsigned len=0;char hex[65];
 if(ok)ok=EVP_Digest(rom,p->size,digest,&len,EVP_sha256(),NULL)==1&&len==32;
 if(ok){for(unsigned i=0;i<32;i++)snprintf(hex+2*i,3,"%02x",digest[i]);ok=!strcmp(hex,p->sha256);}
 unsigned regions=bzt_region_count(p),floors=0;
 for(unsigned i=0;ok&&i<regions;i++){BZTMap m;if(bzt_map_inspect(p,rom,p->size,i,&m))ok=0;else floors+=m.floor_count;}
 free(rom);if(!ok){snprintf(status,capacity,"Beyond ROM map validation failed.");return -1;}
 snprintf(status,capacity,"%s: %u regions, %u floors. %s",p->label,regions,floors,p->revision==BZT_PROTOTYPE_3M?"Experimental recurring native gameplay; combat and other paths remain guarded.":"Native gameplay is not yet implemented.");
 return 0;
}
