#!/usr/bin/env python3
"""Reproduce R511 from retained retail C and archived R505 relocation evidence.
The retail ROM is required to independently verify recorded source span hashes.
Actual Beyond spans are checked by the C dispatcher before executing any leaf.
"""
import csv, hashlib, pathlib, re, sys
root=pathlib.Path(__file__).resolve().parents[2]
if (root/'src/native_shared_leaves_r520.h').exists():
 raise SystemExit('Historical generator retired by R520: use the shared engine implementation, not copied BZT routine bodies.')
rom=pathlib.Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
rows=list(csv.DictReader((root/'beyond_zero_tolerance/research/m68k_relocation_candidates.tsv').open(),delimiter='\t'))
ids='01F610 01F62C 01F648 01F66C 01F698 01F6AA 01F70A 01F750 01F84E 00BFE2 00BFFA 00C1DE 00C1F6 00C3DA 00C3F2 00C5D6 00C5EE'.split()
code=['/* R511: retained native retail leaf bodies, relocated PC diagnostics only. */','#include "bzt_render_leaves.h"','#include <openssl/evp.h>','#include <string.h>']; ref=['/* Unmodified retail C bodies for differential test. */','#include "bzt_render_leaves.h"']; manifest=[]
for a in ids:
 for r in rows:
  if r['retail_entry']!=a or r['scope']!='rts-ended-leaf-candidate' or not all(re.fullmatch('[0-9A-F]{6}',r[k]) for k in ('prototype_3m','june_23')):continue
  s=(root/'src'/r['retail_module']).read_text(); m=re.search(r'static void f_'+a+r'\(ZTCpu \*c\) \{\n(.*?)\n\}',s,re.S)
  if not m:continue
  body=m[1]
  if re.search(r'\bf_[0-9A-F]+\(',body):continue
  pc=[int(x,16) for x in re.findall(r'STEP\(c,0x([0-9A-F]+)U',body)]; off=int(a,16); n=int(r['span_bytes']); digest=hashlib.sha256(rom[off:off+n]).hexdigest(); assert digest==r['retail_span_sha256'] and min(pc)==off and max(pc)==off+n-2 and rom[off+n-2:off+n]==b'\x4e\x75'; assert not re.search(r'\b(?:FAULT|MULU|MULS|DIVU|DIVS)\(',body)
  assert not re.search(r'\b(?:JSR|JMP|CALL)\(',body)
  relocated=re.sub(r'STEP\(c,0x([0-9A-F]+)U',lambda m:'STEP(c,entry+0x%XU'%(int(m[1],16)-off),body)
  code.append(f'static void leaf_{a}(ZTCpu *c,uint32_t entry) {{\n{relocated}\n}}')
  ref.append(f'static void ref_{a}(ZTCpu *c) {{\n{body}\n}}')
  manifest.append((r,digest));break
 else:raise ValueError(a)
code.append('typedef struct { BZTRenderLeaf meta; void (*run)(ZTCpu *,uint32_t); uint8_t digest[32]; } Entry;\nstatic const Entry entries[]={')
for r,d in manifest:
 a=r['retail_entry'];code.append('{{0x%sU,{0x%sU,0x%sU},%s},leaf_%s,{%s}},'%(a,r['prototype_3m'],r['june_23'],r['span_bytes'],a,','.join('0x'+d[i:i+2] for i in range(0,64,2))))
code.append('};\nsize_t bzt_render_leaf_count(void){return sizeof entries/sizeof *entries;}\nconst BZTRenderLeaf *bzt_render_leaf_at(size_t i){return i<bzt_render_leaf_count()?&entries[i].meta:NULL;}\nint bzt_render_leaf_run(BZTRevision revision,uint32_t pc,ZTCpu *c){\n const BZTProfile *p=bzt_profile(revision);\n if(!p||!c||!c->rom||c->rom_len!=p->size||!c->ram||c->fault)return -1;\n for(size_t i=0;i<bzt_render_leaf_count();i++){const Entry *e=&entries[i];if(e->meta.beyond[revision-1]!=pc)continue;\n  unsigned char digest[32];unsigned len=0;if(pc>c->rom_len||e->meta.bytes>c->rom_len-pc||EVP_Digest(c->rom+pc,e->meta.bytes,digest,&len,EVP_sha256(),NULL)!=1||len!=32||memcmp(digest,e->digest,32))return -3;\n  e->run(c,pc);return c->fault?-2:0;\n }return -1;\n}')
ref.append('static void (*const references[])(ZTCpu *)={'+','.join('ref_'+a for a in ids)+'};')
(root/'src/bzt/bzt_render_leaves.c').write_text('\n\n'.join(code)+'\n')
(root/'tests/r511_retail_render_reference.inc').write_text('\n\n'.join(ref)+'\n')
with (root/'beyond_zero_tolerance/research/R511_RENDER_LEAVES.tsv').open('w') as f:
 w=csv.DictWriter(f,fieldnames=rows[0].keys(),delimiter='\t',lineterminator='\n');w.writeheader();w.writerows(r for r,_ in manifest)
