import ctypes as C,sys
from pathlib import Path
l=C.CDLL('/usr/lib/x86_64-linux-gnu/libLLVM-19.so')
for s in ['TargetInfo','Target','TargetMC','Disassembler']:getattr(l,'LLVMInitializeM68k'+s)()
l.LLVMCreateDisasmCPU.restype=C.c_void_p;l.LLVMCreateDisasmCPU.argtypes=[C.c_char_p,C.c_char_p,C.c_void_p,C.c_int,C.c_void_p,C.c_void_p];d=l.LLVMCreateDisasmCPU(b'm68k-unknown-elf',b'M68000',None,0,None,None);assert d
l.LLVMDisasmInstruction.restype=C.c_size_t;l.LLVMDisasmInstruction.argtypes=[C.c_void_p,C.c_void_p,C.c_uint64,C.c_uint64,C.c_char_p,C.c_size_t]
r=Path('/mnt/data/private_zt_roms/Beyond Zero Tolerance (Prototype).bin').read_bytes();a,b=map(lambda x:int(x,16),sys.argv[1:]);buf=C.create_string_buffer(256)
while a<b:
 n=l.LLVMDisasmInstruction(d,r[a:a+16],16,a,buf,256);print(f'{a:06x}: {r[a:a+(n or 2)].hex():16} {buf.value.decode() if n else "???"}');a+=n or 2
