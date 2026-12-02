import pathlib,shlex,subprocess,sys
cc=sys.argv[1]; baseline=len(sys.argv)>2 and sys.argv[2]=='baseline'
line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];root=pathlib.Path(f'build/r481_objects_{cc}');out=pathlib.Path(f'build/r482_objects_{cc}');out.mkdir(exist_ok=True)
if not baseline:
 for f in ('src/native_window3d_r176.c','src/main.c','src/gui_x11.c'):
  subprocess.run([cc,*flags,'-c',f,'-o',str(out/(f.replace('/','_')+'.o'))],check=True)
objs=[]
for f in src:
 if baseline and f in ('src/main.c','src/gui_x11.c'):continue
 o=f.replace('/','_')+'.o'; p=out/o if (out/o).exists() else root/o
 if not p.exists():subprocess.run([cc,*flags,'-c',f,'-o',str(p)],check=True)
 objs.append(str(p))
if not baseline:
 binary='zt_pc' if cc=='gcc' else 'zt_pc_clang'
 subprocess.run([cc,*objs,*rest,'-o','build/'+binary],check=True)
 subprocess.run(['cp','build/'+binary,binary],check=True)
ref='tests/r481_wall_reference.c'
if baseline:
 p=out/'baseline_reference.c';p.write_text(pathlib.Path(ref).read_text().replace('../src/native_window3d_r176.c','../../verification/r482/r481_window.c'));ref=str(p)
exclude=('src_main.c.o','src_gui_x11.c.o','src_multiplayer_zt_mp_mode.c.o','src_native_window3d_r176.c.o')
subprocess.run([cc,*flags,'tests/test_r482_wall_perf.c',ref,*[o for o in objs if not o.endswith(exclude)],*rest,'-o',f'build/r482_wall_{"baseline_" if baseline else ""}{cc}'],check=True)
if not baseline:
 subprocess.run([cc,*flags,'tests/test_r481_parallel_overlay.c',*[o for o in objs if not o.endswith(('src_main.c.o','src_gui_x11.c.o'))],*rest,'-o',f'build/r482_parallel_{cc}'],check=True)
print('PASS build',cc,'baseline' if baseline else 'R482')
