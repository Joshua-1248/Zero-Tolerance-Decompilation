#include "bzt_backported.h"
#include "native_shared_leaves_r520.h"
/* Backported register-level C from the original retail generated source.
 * Complete RTS-ended spans match both prototype ROMs. No code fetch/decoder. */

int bzt_run_backported_leaf(BZTRevision revision,uint32_t entry,ZTCpu *cpu){
 if(!cpu)return -1;
 switch(revision){
 case 1: switch(entry){
 case 0x2612u: zt_shared_002728(cpu,entry);return cpu->fault?-2:0;
 case 0xDFE4u: zt_shared_00D7C0(cpu,entry);return cpu->fault?-2:0;
 case 0x21EB0u: zt_shared_01F6FE(cpu,entry);return cpu->fault?-2:0;
 default:return -1;}
 case 2: switch(entry){
 case 0x25E0u: zt_shared_002728(cpu,entry);return cpu->fault?-2:0;
 case 0xD158u: zt_shared_00D7C0(cpu,entry);return cpu->fault?-2:0;
 case 0x1C464u: zt_shared_01F6FE(cpu,entry);return cpu->fault?-2:0;
 default:return -1;}
 default:return -1;}
}
