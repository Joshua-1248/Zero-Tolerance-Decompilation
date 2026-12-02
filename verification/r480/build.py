import pathlib,shlex,subprocess,sys
k=sys.argv[1];c=shlex.split(pathlib.Path(f'verification/r478/production-{k}.sh').read_text().splitlines()[0].split(' > ')[0]);j=c.index('-o');out=c[j+1];c=c[:j]+c[j+2:];files=[x for x in c if x.endswith('.c')];flags=[x for x in c[1:] if x not in files and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in c[1:] if x not in files and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];obj=pathlib.Path(f'verification/r479/objects-{k}.txt').read_text().splitlines();root=pathlib.Path(f'/tmp/r480_objs_{k}');root.mkdir(exist_ok=True)
for f in ('src/main.c','src/native_window3d_r176.c','src/gui_x11.c'):
 name=f.replace('/','_')+'.o';o=root/name;subprocess.run([k,*flags,'-c',f,'-o',str(o)],check=True);obj=[str(o) if x.endswith('/'+name) else x for x in obj]
subprocess.run([k,*obj,*rest,'-o',out,'-pthread'],check=True)
# Test includes implementation (and oracle), exclude duplicate production object, GUI and main.
allobj=obj[:]
obj=[x for x in obj if not x.endswith(('src_gui_x11.c.o','src_main.c.o','src_native_window3d_r176.c.o','src_multiplayer_zt_mp_mode.c.o'))]
subprocess.run([k,*flags,'tests/test_r480_wall_perf.c','tests/r480_wall_reference.c',*obj,*rest,'-o',f'build/r480_test_{k}','-pthread'],check=True)

obj=[x for x in allobj if not x.endswith(("src_gui_x11.c.o","src_main.c.o"))]
subprocess.run([k,*flags,"tests/test_r480_merge.c",*obj,*rest,"-o",f"build/r480_merge_{k}","-pthread"],check=True)
subprocess.run([k,*flags,"tests/test_r479_parallel_overlay.c",*obj,*rest,"-o",f"build/r480_parallel_{k}","-pthread"],check=True)
