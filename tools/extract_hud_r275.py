#!/usr/bin/env python3
"""Export whole R275 logical HUD assets from verified ROM and original captures."""
import argparse, hashlib, json, struct
from pathlib import Path
from PIL import Image, ImageDraw
NAMES=['bio_scanner','mine','bulletproof_vest','fire_extinguisher','fireproof_suit','flashlight','hand_grenade','handgun','night_vision','laser_aimed_gun','rocket_launcher','shotgun','flamethrower','pulse_laser']
CHARACTERS=['satoe_ishii','scott_haile','justin_wolf','tony_ramos','thomas_gjoerup']
parser=argparse.ArgumentParser();parser.add_argument('rom',type=Path);parser.add_argument('capture',type=Path);parser.add_argument('out',type=Path);args=parser.parse_args()
rom=args.rom.read_bytes();digest=hashlib.sha256(rom).hexdigest();assert digest=='02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb'
root=args.out;root.mkdir(parents=True,exist_ok=True);meta=[]
frames=[Image.open(args.capture/f'game_{i}.ppm').convert('RGBA') for i in range(5)]
cram=(args.capture/'game_4.cram').read_bytes();pal=[tuple(((int.from_bytes(cram[96+2*i:98+2*i],'big')>>b)&7)*255//7 for b in (1,5,9)) for i in range(16)]
def put(name,im,source):
    for dest,img in [(root/'reference'/f'{name}.png',im),(root/f'{name}.png',im.resize((im.width*4,im.height*4),Image.Resampling.NEAREST))]:
        dest.parent.mkdir(parents=True,exist_ok=True);img.save(dest)
    meta.append(dict(name=name,size=list(im.size),source=source))
for i,name in enumerate(NAMES):
    off=struct.unpack_from('>I',rom,0x10ac8+4*i)[0];raw=rom[off:off+512];assert len(raw)==512
    im=Image.new('RGBA',(32,32));roundtrip=bytearray(512);idx=Image.new('P',(32,32));idx.putpalette([c for p in pal for c in p]+[0]*720)
    for y in range(32):
        for x in range(32):
            b=(x//8*4+y//8)*32+y%8*4+x%8//2;n=(raw[b]>>(0 if x%2 else 4))&15;idx.putpixel((x,y),n);roundtrip[b]|=n<<(0 if x%2 else 4)
            if n and not 104<=b<128:im.putpixel((x,y),(*pal[n],255))
    assert bytes(roundtrip)==raw
    put(f'inventory/{i+1:02}_{name}',im,dict(rom_offset=hex(off),source_bytes=512,sha256=hashlib.sha256(raw).hexdigest(),palette=3,dynamic_byte_range=[104,128]))
    # Exact indexed source image, whole assembled item including source quantity field.
    src=root/'source_inventory'/f'{i+1:02}_{name}.png';src.parent.mkdir(exist_ok=True);idx.save(src,transparency=0)
for i,name in enumerate(CHARACTERS):
    put(f'cards/{i:02}_{name}',frames[i].crop((192,128,320,224)),dict(capture_character=i,rect=[192,128,128,96]))
    put(f'portraits/{i:02}_{name}',frames[i].crop((196,132,244,196)),dict(capture_character=i,rect=[196,132,48,64]))
# Structural HUD components, NOT a complete screenshot: transparent holes
# intentionally leave every live HUD readout, inventory sprite and 3D view alone.
frame=frames[4].copy();draw=ImageDraw.Draw(frame);clear=(0,0,0,0)
for box in [(30,38,289,121),(0,128,319,223),(0,68,31,83),(292,68,315,83)]:draw.rectangle(box,fill=clear)
for x in (40,88,144,200,248):draw.rectangle((x,3,x+31,34),fill=clear)
# Cover only original chassis, leave obvious outside-screen black transparent.
for y in range(frame.height):
    for x in range(frame.width):
        if frame.getpixel((x,y))[:3]==(0,0,0):frame.putpixel((x,y),clear)
put('frame/chassis',frame,dict(capture_character=4,mask='world, inventory sprites, numeric readouts, panels and black cutouts'))
put('radio/complete_panel',frames[4].crop((0,128,100,224)),dict(capture_character=4,rect=[0,128,100,96]))
bezel=frames[4].crop((100,128,192,224));ImageDraw.Draw(bezel).rectangle((4,8,83,87),fill=clear);put('automap/complete_bezel',bezel,dict(capture_character=4,rect=[100,128,92,96],mask='live automap'))
# Complete number font reference (original ROM 5 pairs of 4x6 glyphs).
font=Image.new('RGBA',(40,6));off=0x15a06e
for d in range(10):
    for y in range(6):
        for x in range(4):
            b=off+(d//2)*24+(d%2)*2+y*4+x//2;n=(rom[b]>>(0 if x%2 else 4))&15
            if n:font.putpixel((4*d+x,y),(*pal[n],255))
put('fonts/inventory_quantity',font,dict(rom_offset=hex(off),source_bytes=120,layout='10 consecutive 4x6 glyphs in PNG; ROM interleaves pairs',palette=3))
(root/'reference_only').mkdir(exist_ok=True);font.save(root/'reference_only'/'inventory_quantity_font_0_to_9.png');font.resize((160,24),Image.Resampling.NEAREST).save(root/'reference_only'/'inventory_quantity_font_0_to_9_4x.png')
# One complete status font: fixed left digits, then five original right-color states.
status=Image.new('RGBA',(80,48))
for row in range(6):
    for d in range(10):
        addr=(0x16ea98 if row==0 else 0x16e618)+32*d
        for y in range(8):
            m=0 if row==0 else [0x55,0x65,0x66,0x76,0x77][row-1]
            if y%2:m=((m<<4)|(m>>4))&255
            for x in range(8):
                n=((rom[addr+y*4+x//2]|m)>>(0 if x%2 else 4))&15
                if n!=15 and n!=0:status.putpixel((8*d+x,8*row+y),(*pal[n],255))
put('fonts/status_numbers',status,dict(rom_offsets=['0x16ea98','0x16e618'],size=[80,48],layout='ten 8x8 digits per row, left display followed by right display masks 55,65,66,76,77',palette=3))
(root/'manifest.json').write_text(json.dumps(dict(rom_sha256=digest,assets=meta,reference_only_font={'rom_offset':hex(off),'size':[40,6],'runtime_replacement':True}),indent=2)+'\n')
print('Exported',len(meta),'whole runtime art templates, all 14 inventory sources round-trip byte exact, five character cards and portraits, one runtime glyph atlas')
