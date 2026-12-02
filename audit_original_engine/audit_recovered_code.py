#!/usr/bin/env python3
"""Read-only static audit. Usage: python audit_recovered_code.py PROJECT ROM OUTPUT.
No ROM or generated game assets are copied to the output. STEP locations are
translated instruction labels, not independent evidence of executable coverage.
"""
import csv, hashlib, re, sys, json, collections
from pathlib import Path
root, rom_path, out = map(Path, sys.argv[1:]); out.mkdir(parents=True,exist_ok=True)
rom=rom_path.read_bytes(); sha=lambda b:hashlib.sha256(b).hexdigest()
assert len(rom)==2097152 and sha(rom)=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
def table(name,header,rows):
 with (out/name).open('w',newline='') as f:
  w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(header);w.writerows(rows)
files=[]
for directory in ('src','tools','scripts','tests'):
 for p in sorted((root/directory).rglob('*')):
  if p.is_file() and p.suffix in ('.c','.h','.cpp','.py','.json','.S','.s','.asm'):
   b=p.read_bytes();files.append((str(p.relative_to(root)),len(b),len(b.splitlines()),sha(b),'original_c' if p.is_relative_to(root/'src/original_c') else directory))
table('source_inventory.tsv',['path','bytes','lines','sha256','tree'],files)
mods=['src/native_game_r158_gen.c','src/native_view_r158_gen.c']; rows=[]; routines=[]; edges=[]; refs=[]; hooks=[]; allpc=set(); stats={}
fn=re.compile(r'^static void f_([0-9A-F]+)\(ZTCpu \*c\) \{'); step=re.compile(r'STEP\(c,0x([0-9A-F]+)U,'); call=re.compile(r'\bf_([0-9A-F]+)\(c\)'); frame=re.compile(r'%fp@\((-?\d+)\)'); hook=re.compile(r'\b(zt_r\d+_\w+)\(c(?:,|\))'); comm=re.compile(r'/\*\s*(.*?)\s*\*/');
for mod in mods:
 pc=0; function=None; start=0; n=0; unique=set(); comment=''; direct=0; blocks=0
 for line_num,line in enumerate((root/mod).read_text().splitlines(),1):
  m=fn.match(line)
  if m:
   if function is not None:routines.append((mod,function,start,line_num-1,n))
   function=m[1];start=line_num;n=0;blocks+=1;pc=int(function,16);comment=''
  if function is None:continue
  if line=='}':
   routines.append((mod,function,start,line_num,n));function=None;continue
  cm=comm.search(line)
  if cm:comment=re.sub(r'^[0-9A-F]{6}:\s*','',cm[1])
  m=step.search(line)
  if m:
   pc=int(m[1],16);assert pc<len(rom);n+=1;unique.add(pc);allpc.add(pc)
   rows.append((mod,function,f'{pc:06X}',line_num,comment))
   for off in set(frame.findall(comment)):refs.append((mod,function,f'{pc:06X}',line_num,f'{(0x8000+int(off))&0xffff:04X}',comment))
  for m in call.finditer(line):
   dest=int(m[1],16);edges.append((mod,function,f'{pc:06X}',m[1],line_num,'call' if 'PUSH32' in line else 'flow'))
  for m in hook.finditer(line):hooks.append((mod,function,f'{pc:06X}',line_num,m[1]))
 if function is not None:routines.append((mod,function,start,line_num,n))
 stats[mod]={'unique_step_addresses':len(unique),'generated_function_definitions':blocks,'lines':line_num}
table('m68k_instruction_index.tsv',['module','generated_entry','rom_pc','source_line','annotation'],rows)
table('m68k_function_index.tsv',['module','generated_entry','first_line','last_line','step_occurrences'],routines)
table('m68k_edges.tsv',['module','generated_entry','source_pc','target_entry','source_line','edge_kind'],edges)
table('m68k_ram_references.tsv',['module','generated_entry','rom_pc','source_line','ram_offset_from_ff0000','annotation'],refs)
table('generated_host_hooks.tsv',['module','generated_entry','rom_pc','source_line','hook'],hooks)
# Actual build is an adapted generated source; inventory its explicitly named host hooks too.
p=root/'build/native_game_r208_adapted.c'; adapted=[]
if p.exists():
 function=None;pc=0
 for i,line in enumerate(p.read_text().splitlines(),1):
  if m:=fn.match(line):function=m[1];pc=int(function,16)
  if line=='}':function=None
  if function is None:continue
  if m:=step.search(line):pc=int(m[1],16)
  for m in hook.finditer(line):adapted.append((function,f'{pc:06X}',i,m[1]))
table('adapted_build_hooks.tsv',['generated_entry','rom_pc','source_line','hook'],adapted)
z=[]; program='';base=0
for i,line in enumerate((root/'src/native_z80_r164_gen.c').read_text().splitlines(),1):
 if m:=re.search(r'original Z80 program "(.*?)": ROM \$([0-9A-F]+)',line):program=m[1];base=int(m[2],16)
 if m:=re.search(r'CHK\(0x([0-9A-F]+)u\)',line):a=int(m[1],16);z.append((program,f'{a:04X}',f'{base+a:06X}',i))
table('z80_instruction_index.tsv',['program','z80_pc','rom_source_offset','source_line'],z)
# Independently decode direct absolute JSR or relative BSR machine words at known frame sites.
expected={0x1452:0x57e0c,0x145e:0x22be,0x1464:0x1e0fa,0x162c:0x79a,0x1630:0xd36,0x1642:0x23c2,0x1680:0xdab8,0x16b0:0x131e8,0x16bc:0x1c410,0x16c2:0xec1c,0x16c8:0xd49a,0x16ce:0xb9a6,0x16d4:0xe816,0x16da:0xece2,0x16e0:0xecc0,0x16e6:0xb35c,0x16ec:0x13182,0xece6:0x108d6,0xed36:0x11c2c,0xed44:0x2404,0x171a:0x744}
checks=[]
for a,t in expected.items():
 op=int.from_bytes(rom[a:a+2],'big')
 if op==0x4eb9:target=int.from_bytes(rom[a+2:a+6],'big');length=6
 elif op==0x4eba or op==0x6100:target=a+2+int.from_bytes(rom[a+2:a+4],'big',signed=True);length=4
 elif op&0xff00==0x6100:target=a+2+int.from_bytes(rom[a+1:a+2],'big',signed=True);length=2
 else:target=None;length=2
 checks.append((f'{a:06X}',rom[a:a+length].hex(),f'{t:06X}',f'{target:06X}' if target is not None else 'unknown','PASS' if target==t else 'FAIL'))
table('retail_frame_call_checks.tsv',['call_pc','opcode_bytes','expected_target','decoded_target','result'],checks)
assert all(x[-1]=='PASS' for x in checks),checks
summary={'rom_sha256':sha(rom),'source_files':len(files),'source_lines':sum(x[2] for x in files),'original_c_files':sum(x[-1]=='original_c' for x in files),'generated_modules':stats,'unique_m68k_step_addresses_union':len(allpc),'m68k_step_occurrences':len(rows),'generated_functions':len(routines),'direct_generated_edges':len(edges),'frame_relative_ram_references':len(refs),'z80_instruction_locations':len(z),'raw_rom_frame_call_checks':len(checks),'adapted_build_hook_occurrences':len(adapted)}
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary,indent=2))
# Exhaustive scan of direct call annotations in both generated 68000 modules.
# This checks opcode/target identity, not whether every address is reachable.
annotated=set(); other=set()
for mod,fun,pc,ln,annotation in rows:
 a=int(pc,16)
 m=re.match(r'^(?:jsr|bsr[swl]?)\s+(?:%pc@\()?0x([\da-fA-F]+)\)?$',annotation)
 if m:annotated.add((a,int(m[1],16),annotation))
 elif re.match(r'^(?:jsr|bsr[swl]?)\b',annotation):other.add((a,annotation))
results=[]
for a,t,annotation in sorted(annotated):
 op=int.from_bytes(rom[a:a+2],'big');target=None;n=2
 if op==0x4eb9:target=int.from_bytes(rom[a+2:a+6],'big');n=6
 elif op==0x4eb8:target=int.from_bytes(rom[a+2:a+4],'big',signed=True)&0xffffff;n=4
 elif op in (0x4eba,0x6100):target=a+2+int.from_bytes(rom[a+2:a+4],'big',signed=True);n=4
 elif op&0xff00==0x6100:target=a+2+int.from_bytes(rom[a+1:a+2],'big',signed=True)
 results.append((f'{a:06X}',annotation,rom[a:a+n].hex(),f'{t:06X}',f'{target:06X}' if target is not None else '', 'PASS' if target==t else 'UNDECODED' if target is None else 'MISMATCH'))
table('all_annotated_direct_calls_rom_check.tsv',['pc','annotation','opcode_bytes','expected_target','decoded_target','status'],results)
table('other_call_annotations.tsv',['pc','annotation'],((f'{a:06X}',s) for a,s in sorted(other)))
summary['annotated_direct_calls_rom_checked']=dict(collections.Counter(x[-1] for x in results));summary['other_call_annotations_not_decoded']=len(other)
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
