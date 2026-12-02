import pathlib,shlex,subprocess,sys,os
cc=sys.argv[1]; root=pathlib.Path('build/r541-'+cc)
args=shlex.split(pathlib.Path('verification/r540/build-'+cc+'-command.txt').read_text());i=next(i for i,a in enumerate(args) if a.endswith('.c'));j=args.index('-o');flags=args[1:i];sources=[a for a in args[i:j] if a.endswith('.c')];other=[a for a in args[i:j] if not a.endswith('.c')];libs=args[j+2:];objs=[str(root/(s.replace('/','_')+'.o')) for s in sources if s!='src/main.c']
for test in sys.argv[2:]:
 o=root/(test+'.o');dest='build/'+test+'_'+cc
 subprocess.run([cc,*flags,'-c','tests/'+test+'.c','-o',str(o)],check=True)
 subprocess.run([cc,str(o),*objs,*other,'-o',dest,*libs],check=True)
 subprocess.run([dest,os.environ['BZT_3M']]+([os.environ['ZT_ROM']] if test=='test_r568_damage' else []),check=True)
