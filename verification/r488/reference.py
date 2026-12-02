import pathlib,shlex,subprocess,sys
cc=sys.argv[1]
line=next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd=shlex.split(line);j=cmd.index('-o');cmd=cmd[:j]+cmd[j+2:];src=[x for x in cmd if x.endswith('.c')];flags=[x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))];roots=[pathlib.Path(f'build/r{r}_objects_{cc}') for r in (488,)];roots[0].mkdir(exist_ok=True)

objs=[str(roots[0]/(f.replace('/','_')+'.o')) for f in src]
exclude=('src_main.c.o','src_gui_x11.c.o','src_multiplayer_zt_mp_mode.c.o')
subprocess.run([cc,*flags,'-Isrc/multiplayer','-DR487_REFERENCE','tests/test_r488_mp_feedback.c',*[o for o in objs if not o.endswith(exclude)],*rest,'-o',f'build/r488_feedback_reference_{cc}'],check=True)
