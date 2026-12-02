import pathlib,shlex,subprocess,sys
cc=sys.argv[1];line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x);cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];d=pathlib.Path(f'build/r498_objects_{cc}');d.mkdir(exist_ok=True)
objs=[]
for f in src:
 p=d/(f.replace('/','_')+'.o');objs.append(str(p))
 if not p.exists() or p.stat().st_mtime<max(pathlib.Path(f).stat().st_mtime, max(pathlib.Path(q).stat().st_mtime for q in ('new/multiplayer/zt_mp_combat.h','new/multiplayer/zt_multiplayer.h','new/multiplayer/zt_mp_lifecycle.h'))):subprocess.run([cc,*flags,'-c',f,'-o',str(p)],check=True)
if '--objects' in sys.argv:sys.exit(0)
if '--test' in sys.argv:
 name=sys.argv[sys.argv.index('--test')+1];exclude=('src_main.c.o','src_gui_x11.c.o','new_multiplayer_zt_mp_mode.c.o') if name not in ('r498_native_successor','r495_native_region') else ('src_main.c.o','src_gui_x11.c.o')
 testobjs=[o for o in objs if not o.endswith(exclude)]
 suffix=''
 if '--baseline' in sys.argv:
  testobjs=[f'build/r502_actor_pool_{cc}.o' if o.endswith('new_multiplayer_zt_mp_actor_pool.c.o') else o for o in testobjs];suffix='_baseline'
 subprocess.run([cc,*flags,'tests/test_'+name+'.c',*testobjs,*rest,'-o',f'build/{name}_{cc}{suffix}'],check=True)
else:
 binary='zt_pc' if cc=='gcc' else 'zt_pc_clang';subprocess.run([cc,*objs,*rest,'-o','build/'+binary],check=True);subprocess.run(['cp','build/'+binary,binary],check=True)
