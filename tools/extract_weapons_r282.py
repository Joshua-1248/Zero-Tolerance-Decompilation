#!/usr/bin/env python3
"""Export complete original VDP weapon records from ROM banks, not visible crops.
Capture records prove observed shapes/palette; unarmed table supplies unobserved shapes.
"""
import argparse, hashlib, json, struct
from collections import Counter,defaultdict
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('rom',type=Path);p.add_argument('captures',type=Path);p.add_argument('pack',type=Path);a=p.parse_args()
rom=a.rom.read_bytes();assert hashlib.sha256(rom).hexdigest()=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
names={0:'unarmed',4:'fire_extinguisher',7:'hand_grenade',8:'handgun',10:'laser_aimed_gun',11:'rocket_launcher',12:'shotgun',13:'flamethrower',14:'pulse_laser'}
addresses={i:int.from_bytes(rom[0x11c98+i*4:0x11c9c+i*4],'big') for i in range(15)}
banknames={addresses[k]:v for k,v in names.items()};banknames[0x16c038]='unarmed_alt';banks={rom[o:o+672]:o for o in banknames};assert len(banks)==10
seen=Counter();samples=Counter();palettes={};hidden=Counter();records_count=0;visible_count=0;verified_count=0
for path in sorted(a.captures.glob('*.bin')):
    d=path.read_bytes();count=struct.unpack_from('=I',d)[0];off=4+28*count;bank=d[off:off+672];cram=d[off+672:off+800];layer=d[off+800:off+800+256*88*4];owners=d[off+800+256*88*4:];assert len(owners)==256*88;addr=banks[bank];state=int(path.stem[5:7]);samples[state]+=1
    for i in range(count):
        x,y,idx,t,tw,th,attr=struct.unpack_from('=iiIIIII',d,4+28*i);pal=(attr>>13)&3;key=(addr,t,tw,th,pal);seen[key]+=1;records_count+=1
        palette=cram[pal*32:pal*32+32];assert palettes.setdefault(pal,palette)==palette
        for j in range(th*8):
            for k in range(tw*8):
                tx=tw*8-1-k if attr&0x800 else k;ty=th*8-1-j if attr&0x1000 else j
                value=bank[(t+(tx//8)*th+ty//8)*32+(ty%8)*4+(tx%8)//2];ci=(value>>(0 if tx&1 else 4))&15
                if not ci:continue
                px,py=x+k,y+j
                if not (32<=px<288 and 40<=py<128):hidden[key]+=1;continue
                q=(py-40)*256+px-32
                if owners[q]!=idx:continue
                c=int.from_bytes(palette[ci*2:ci*2+2],'big');expected=bytes(((c>>1&7)*255//7,(c>>5&7)*255//7,(c>>9&7)*255//7,255));assert layer[q*4:q*4+4]==expected;verified_count+=1
        visible_count+=sum(q==idx for q in owners)
assert visible_count==verified_count
# Table at $1219A: original unarmed animation dispatch chooses groups of
# three eight-byte records. Groups 0/1 use the alternate bank uploaded at
# $11FBE; groups 2..7 use the normal bank. Mirror handled by SAT flags.
static={}
for i in range(24):
    a0=0x1219a+8*i;y,size,attr,x=struct.unpack_from('>4H',rom,a0);tw=((size>>10)&3)+1;th=((size>>8)&3)+1;tile=(attr&0x7ff)-0x500;pal=(attr>>13)&3
    key=(0x16c038 if i<6 else addresses[0],tile,tw,th,pal);assert 0<=tile and tile+tw*th<=21;static.setdefault(key,[]).append(a0)
keys=sorted(set(seen)|set(static));art=a.pack/'weapons_full';ref=a.pack/'reference'/'weapons_full';art.mkdir(parents=True,exist_ok=True);ref.mkdir(parents=True,exist_ok=True)
manifest=[];lines=[];covered=defaultdict(set)
for addr,t,tw,th,pal in keys:
    key=(addr,t,tw,th,pal);base=banknames[addr]
    # Original down+attack kick: legacy filenames retained for pack compatibility.
    if base=='unarmed_alt':name='unarmed_punch' if t==0 else 'unarmed_punch_transition'
    elif base=='unarmed':name='unarmed_fist' if t==0 else 'unarmed_attack'
    elif t==0:name=base
    else:name=base+'_attack'
    w,h=tw*8,th*8;palette=palettes[pal];img=Image.new('RGBA',(w,h));pixels=[];roundtrip=bytearray(tw*th*32);indices=[]
    for y in range(h):
        for x in range(w):
            o=((x//8)*th+y//8)*32+(y%8)*4+(x%8)//2;raw=rom[addr+t*32+o];shift=0 if x&1 else 4;ci=(raw>>shift)&15;roundtrip[o]|=ci<<shift;indices.append(ci);c=int.from_bytes(palette[ci*2:ci*2+2],'big');pixels.append(((c>>1&7)*255//7,(c>>5&7)*255//7,(c>>9&7)*255//7,255) if ci else (0,0,0,0))
    assert bytes(roundtrip)==rom[addr+t*32:addr+(t+tw*th)*32];img.putdata(pixels);img.save(ref/f'{name}.png');dst=art/f'{name}.png'
    if not dst.exists():img.resize((w*4,h*4),Image.Resampling.NEAREST).save(dst)
    lines.append(f'{name} {addr:06x} {t} {tw} {th} {pal}');covered[addr].update(range(t,t+tw*th));manifest.append(dict(name=name,bank_rom_offset=addr,bank_sha256=hashlib.sha256(rom[addr:addr+672]).hexdigest(),tile=t,tiles_w=tw,tiles_h=th,palette=pal,width=w,height=h,observed_sat_records=seen[key],opaque_pixels_outside_viewport=hidden[key],original_descriptor_addresses=static.get(key,[]),native_indices=bytes(indices).hex(),source_sha256=hashlib.sha256(roundtrip).hexdigest()))
(art/'frames.txt').write_text('\n'.join(lines)+'\n');(art/'manifest.json').write_text(json.dumps(dict(rom_sha256=hashlib.sha256(rom).hexdigest(),held_state_bank_offsets=addresses,captured_samples=samples,verified_visible_pixels=verified_count,records=manifest,bank_coverage={f'{addr:06x}':dict(used_tiles=sorted(covered[addr]),unassigned_tiles=sorted(set(range(21))-covered[addr]),raw_bank_hex=rom[addr:addr+672].hex()) for addr in banknames}),indent=2)+'\n')
print(f'{len(manifest)} complete records, {sum(samples.values())} snapshots, {records_count} SAT records, {verified_count} exact visible pixels, {sum(hidden.values())} opaque source pixels outside viewport')
for r in manifest:print(r['name'],r['width'],r['height'],r['observed_sat_records'],r['opaque_pixels_outside_viewport'],r['original_descriptor_addresses'])
print('unassigned tiles:',{f'{addr:06x}':sorted(set(range(21))-covered[addr]) for addr in banknames if len(covered[addr])<21})
