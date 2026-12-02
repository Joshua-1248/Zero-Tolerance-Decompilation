#!/usr/bin/env python3
"""Add host-only call-site adapters to a copy; original translation unchanged."""
import sys
from pathlib import Path
source=Path(sys.argv[1])
s=source.read_text()
# Expand the single shared callback source in the derived gameplay translation
# so all subsequent hook/guard transforms retain their original call sites.
shared='#include "native_shared_wall_callbacks_r521.inc"'
if shared in s:
 assert s.count(shared)==1
 s=s.replace(shared,(source.parent/"native_shared_wall_callbacks_r521.inc").read_text())
replacements={
 # R289: native cycle sound/refresh and original melee action.
 'L_00DADA: /* btst #5,%fp@(-32722) */':('L_00DADA: /* btst #5,%fp@(-32722) */\n    if(zt_r289_previous_prepare(c)){PUSH32(c,0xDAEEU); f_01125E(c); if(c->fault) return; goto L_00DAEE;}',1),
 'L_011C2C: /* tstw %fp@(-29214) */':('L_011C2C: /* tstw %fp@(-29214) */\n    {int action=zt_r289_weapon_action(c); if(action){zt_r292_kick(c,action); if(c->fault) return;}}',1),
 # R245: bypass player wall probe AND corner correction only in the live movement path.
 'PUSH32(c,0xDDB6U); f_00E1B2(c); if(c->fault) return;':('if(zt_r245_noclip_move(c)) { goto L_00E1AE; } PUSH32(c,0xDDB6U); f_00E1B2(c); if(c->fault) return;',4),
 # R231: bypass the two optional startup splash calls, never the title or New Game.
 'PUSH32(c,0xA32U); f_05711E(c); if(c->fault) return;':('zt_r231_boot_intro_call(c,f_05711E,0xA32U); if(c->fault) return;',1),
 'PUSH32(c,0xA38U); f_01CDEE(c); if(c->fault) return;':('zt_r231_boot_intro_call(c,f_01CDEE,0xA38U); if(c->fault) return;',1),
 'PUSH32(c,0x16D4U); f_00B9A6(c); if(c->fault) return;':('zt_r208_render_begin(c); PUSH32(c,0x16D4U); f_00B9A6(c); if(c->fault) return; zt_r208_render_end(c);',1),
 'PUSH32(c,0x16B6U); f_0131E8(c); if(c->fault) return;':('zt_r208_actor_call(c,f_0131E8,0x16B6U); if(c->fault) return;',2),
 '    { STEP(c,0x1327AU,16);':('    if(zt_r208_skip_actor(c)) goto L_01328A;\n    { STEP(c,0x1327AU,16);',2),
 'PUSH32(c,0x1648U); f_0023C2(c); if(c->fault) return;':('zt_r208_texture_call(c,f_0023C2,0x1648U); if(c->fault) return;',3),
}
# R292: use the actual directional unarmed kick contact tail.
start=s.index('    { STEP(c,0x1205CU,12);')
end=s.index('\nstatic void f_012124(ZTCpu *c) {',start)
body=s[start:end]
assert 'L_012198:' in body and 'L_012160:' in body
helper=("static void zt_r292_kick_contact(ZTCpu *c) {\n"+body+
"\nstatic void zt_r292_kick(ZTCpu *c,int action) {\n"
"    uint32_t d[8],a[8]; unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;\n"
"    for(unsigned i=0;i<8;i++){d[i]=c->d[i];a[i]=c->a[i];}\n"
"    if(action==2){WR16(c,c->a[6]-22762u,0); WR16(c,c->a[6]-22760u,0); c->d[0]=(c->d[0]&0xffff0000u)|27u; PUSH32(c,0x11C2CU); f_00D760(c); if(!c->fault) WR16(c,c->a[6]-22760u,15); }\n"
"    else {uint32_t selector=RD16(c,c->a[6]-28580u); WR16(c,c->a[6]-28580u,1); PUSH32(c,0x11C2CU); zt_r292_kick_contact(c); WR16(c,a[6]-28580u,selector);}\n"
"    if(!c->fault){for(unsigned i=0;i<8;i++){c->d[i]=d[i];c->a[i]=a[i];} c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;}\n"
"}\n")
anchor='static void f_011C2C(ZTCpu *c) {'
assert s.count(anchor)==1
s=s.replace(anchor,helper+anchor)
for old,(new,n) in replacements.items():
 assert s.count(old)==n,(old,s.count(old))
 s=s.replace(old,new)
needle='void zt_r164_loop_head(ZTCpu *c);'
assert s.count(needle)==1
s=s.replace(needle,needle+'\nint zt_r245_noclip_move(ZTCpu *c);\nvoid zt_r231_boot_intro_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);\nvoid zt_r208_render_begin(ZTCpu *c);\nvoid zt_r208_render_end(ZTCpu *c);\nint zt_r208_skip_actor(ZTCpu *c);\nvoid zt_r208_actor_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);\nvoid zt_r208_texture_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);')
Path(sys.argv[2]).write_text(s)
