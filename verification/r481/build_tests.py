import pathlib,shlex,subprocess,sys,concurrent.futures
cc=sys.argv[1]
line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line); j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];root=pathlib.Path(f'build/r481_objects_{cc}');root.mkdir(exist_ok=True)
def compile(f):
 o=root/(f.replace('/','_')+'.o');
 if not o.exists():subprocess.run([cc,*flags,'-c',f,'-o',str(o)],check=True)
 return str(o)
with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool: objs=list(pool.map(compile,[x for x in src if x not in ('src/main.c','src/gui_x11.c')]))
for t in ('parallel_overlay','wall_perf','scene_replay'):
 test='tests/test_r472_scene_replay.c' if t=='scene_replay' else f'tests/test_r481_{t}.c'
 exclude=() if t=='parallel_overlay' else ('new_multiplayer_zt_mp_mode.c.o',)
 extra=[]
 if t=='wall_perf':
  exclude+=('src_native_window3d_r176.c.o',)
  extra=['tests/r481_wall_reference.c']
 subprocess.run([cc,*flags,test,*extra,*[o for o in objs if not o.endswith(exclude)],*rest,'-o',f'build/r481_{t}_{cc}'],check=True)
print('PASS tests linked',cc)
