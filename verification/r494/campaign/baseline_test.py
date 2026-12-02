import pathlib,shlex,subprocess,sys,zipfile
cc='gcc'; test,base=sys.argv[1:3];line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];d=pathlib.Path(f'build/r488_objects_{cc}');objs=[str(d/(f.replace('/','_')+'.o')) for f in src];exclude=('src_main.c.o','src_gui_x11.c.o','src_multiplayer_zt_mp_mode.c.o');replace=[]
with zipfile.ZipFile(sys.argv[3]) as z:
 for name in base.split(','):
  f='src/multiplayer/'+name+'.c';old=pathlib.Path('src/multiplayer/.r493_'+name+'.c');old.write_bytes(z.read('ZeroTolerance_RE17_R493/'+f.replace('src/multiplayer/', 'new/multiplayer/')));o='build/r493_'+name+'.o'
  try: subprocess.run([cc,*flags,'-c',str(old),'-o',o],check=True)
  finally: old.unlink()
  objs[objs.index(str(d/(f.replace('/','_')+'.o')))]=o
subprocess.run([cc,*flags,'tests/test_'+test+'.c',*[o for o in objs if not o.endswith(exclude)],*rest,'-o',f'build/{test}_baseline'],check=True)
