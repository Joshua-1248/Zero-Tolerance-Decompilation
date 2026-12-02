import pathlib,shlex,subprocess,sys
cc=sys.argv[1]
line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];roots=[pathlib.Path(f'build/r{r}_objects_{cc}') for r in (488,)];roots[0].mkdir(exist_ok=True)
objs=[]
for f in src:
 o=f.replace('/','_')+'.o';p=next((d/o for d in roots if (d/o).exists()),roots[0]/o)
 if (f in ('src/main.c','src/native_present_r158.c') and '--tests-only' not in sys.argv) or not p.exists():
  p=roots[0]/o;subprocess.run([cc,*flags,'-c',f,'-o',str(p)],check=True)
 objs.append(str(p))
binary='zt_pc' if cc=='gcc' else 'zt_pc_clang'
subprocess.run([cc,*objs,*rest,'-o','build/'+binary],check=True);subprocess.run(['cp','build/'+binary,binary],check=True)
exclude=('src_main.c.o','src_gui_x11.c.o','new_multiplayer_zt_mp_mode.c.o')
for test in ('r493_sp_weapon_snapshot','r492_sp_hd_flash','r491_sp_flash','r490_hd_dither','r489_hd_flash','r488_mp_feedback','r487_mp_inventory','r486_mp_selection','r485_mp_jump','r484_mp_analog'):
 subprocess.run([cc,*flags,'tests/test_'+test+'.c',*[o for o in objs if not o.endswith(exclude if test not in ('r492_sp_hd_flash','r493_sp_weapon_snapshot') else exclude[:2])],*rest,'-o',f'build/{test}_{cc}'],check=True)
# Link independent R493 object, renaming only its own exported definitions.
ref=pathlib.Path(f'build/r493_present_reference_{cc}.o')
subprocess.run([cc,*flags,'-c','verification/r494/r493_native_present_reference.c','-o',str(ref)],check=True)
syms=subprocess.check_output(['nm','-g','--defined-only',str(ref)],text=True)
rename=pathlib.Path(f'build/r494_reference_symbols_{cc}.txt')
rename.write_text(''.join(f'{l.split()[-1]} r493_old_{l.split()[-1]}\n' for l in syms.splitlines() if l.strip()))
subprocess.run(['objcopy','--redefine-syms='+str(rename),str(ref)],check=True)
subprocess.run([cc,*flags,'tests/test_r494_snapshot_reuse.c',str(ref),*[o for o in objs if not o.endswith(exclude[:2])],*rest,'-o',f'build/r494_snapshot_reuse_{cc}'],check=True)
print('PASS build',cc)

