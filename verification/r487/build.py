import pathlib,shlex,subprocess,sys
cc=sys.argv[1]
line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];roots=[pathlib.Path(f'build/r{r}_objects_{cc}') for r in (487,486,485,484,483,482,481)];roots[0].mkdir(exist_ok=True)
objs=[]
for f in src:
 o=f.replace('/','_')+'.o';p=next((d/o for d in roots if (d/o).exists()),roots[0]/o)
 if (f in ('src/main.c','src/gui_x11.c','src/multiplayer/zt_mp_mode.c','src/multiplayer/zt_mp_hud.c') and '--tests-only' not in sys.argv) or not p.exists():
  p=roots[0]/o;subprocess.run([cc,*flags,'-c',f,'-o',str(p)],check=True)
 objs.append(str(p))
binary='zt_pc' if cc=='gcc' else 'zt_pc_clang'
subprocess.run([cc,*objs,*rest,'-o','build/'+binary],check=True);subprocess.run(['cp','build/'+binary,binary],check=True)
exclude=('src_main.c.o','src_gui_x11.c.o','src_multiplayer_zt_mp_mode.c.o')
for test in ('r487_mp_inventory','r487_mp_feedback','r486_mp_selection','r485_mp_jump','r484_mp_analog'):
 subprocess.run([cc,*flags,'tests/test_'+test+'.c',*[o for o in objs if not o.endswith(exclude)],*rest,'-o',f'build/{test}_{cc}'],check=True)
print('PASS build',cc)
# R486 regression reference: exact archived host mode and HUD sources, with
# the same unchanged game and engine objects.
ref=roots[0]/'zt_mp_hud_r486_reference.o'
subprocess.run([cc,*flags,'-Isrc/multiplayer','-x','c','-c','verification/r487/zt_mp_hud_r486_reference.h','-o',str(ref)],check=True)
subprocess.run([cc,*flags,'-Isrc/multiplayer','-DR486_REFERENCE','tests/test_r487_mp_inventory.c',*[o for o in objs if not o.endswith(exclude+('src_multiplayer_zt_mp_hud.c.o',))],str(ref),*rest,'-o',f'build/r487_inventory_reference_{cc}'],check=True)
