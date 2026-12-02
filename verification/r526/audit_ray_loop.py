#!/usr/bin/env python3
"""Map the renderer ray-enumeration loop using both genuine ROMs.
Only original addresses, operand metadata and hashes are emitted. This
is a migration audit, not a claim that the full BZT renderer executes.
"""
import hashlib,json,re,struct,sys
from pathlib import Path
r,b=(Path(x).read_bytes() for x in sys.argv[1:3])
assert hashlib.sha256(r).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
assert hashlib.sha256(b).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
def w(rom,p):return struct.unpack_from('>H',rom,p)[0]
def sw(rom,p):return struct.unpack_from('>h',rom,p)[0]
def pc_relative(rom,p):return p+2+sw(rom,p+2)
# Retail two loops use constant increments 2 and 1. BZT has one loop
# with an original A6-relative word stride, initialized to 1 at $1382.
assert w(r,0xbb04)==w(r,0xbb2c)==w(b,0xc242)==0x41fa
retail_table=pc_relative(r,0xbb04);assert retail_table==pc_relative(r,0xbb2c)==0x9124
july_table=pc_relative(b,0xc242);assert july_table==0x8a4e
assert r[retail_table:retail_table+258]==b[july_table:july_table+258]
assert [w(r,x) for x in (0xbb16,0xbb3e)]==[0x6100,0x6100] and w(b,0xc254)==0x6100
assert pc_relative(r,0xbb16)==pc_relative(r,0xbb3e)==0xbc90 and pc_relative(b,0xc254)==0xc3aa
assert r[0xbb1a:0xbb1e]==bytes.fromhex('546e8e74') and r[0xbb42:0xbb46]==bytes.fromhex('526e8e74')
assert b[0xc258:0xc260]==bytes.fromhex('362edec2d76e8e9e')
assert r[0xbb1e:0xbb26]==bytes.fromhex('0c6e00808e746fda') and r[0xbb46:0xbb4e]==r[0xbb1e:0xbb26]
assert b[0xc260:0xc268]==bytes.fromhex('0c6e00808e9e6fd6')
pattern=bytes.fromhex('3d7c0001dec2')
writers=[hex(m.start()) for m in re.finditer(re.escape(pattern),b) if m.start()%2==0];assert '0x1382' in writers
out={'retail':{'loops':['0xbb00','0xbb28'],'angle_table':hex(retail_table),'counter_a6_displacement':hex(w(r,0xbb02)),'stride_values':[2,1],'ray_entry':'0xbc90','loop_upper_bound':128},'july':{'loop':'0xc23e','angle_table':hex(july_table),'counter_a6_displacement':hex(w(b,0xc240)),'stride_a6_displacement':hex(w(b,0xc25a)),'stride_ram_offset_at_a6_ff8000':hex((0x8000+sw(b,0xc25a))&0xffff),'ray_entry':'0xc3aa','loop_upper_bound':128,'literal_one_store_candidates':writers},'common_angle_words':129,'angle_table_sha256':hashlib.sha256(r[retail_table:retail_table+258]).hexdigest(),'scope':'Direct ROM verification of loop arithmetic/entry/table; not whole-renderer equivalence. Other stride writers or mode changes are not ruled out.'}
print(json.dumps(out,indent=2))
