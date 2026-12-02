/* The R324 disk encoder writes these exact field sizes, not struct padding.
 * The returned offset excludes the variable compiler tag and 32-byte ROM ID.
 * Kept in sync with native_quicksave_r320.c for diagnostic read-only parsing. */
#include "native_game_r158.h"
#include <stdio.h>
#define CPU_FIELDS(X) X(d) X(a) X(usp) X(x) X(n) X(z) X(v) X(cf) X(rom_len) X(fault) X(fault_pc) X(fault_info) X(last_pc) X(steps) X(step_limit) X(cycles) X(irq_at) X(imask) X(irq_level) X(in_irq) X(raster_at)
#define Z80_FIELDS(X) X(a) X(f) X(b) X(c) X(d) X(e) X(h) X(l) X(a_) X(f_) X(b_) X(c_) X(d_) X(e_) X(h_) X(l_) X(ix) X(iy) X(sp) X(pc) X(i) X(r) X(iff1) X(iff2) X(im) X(ei_delay) X(halted) X(t) X(until) X(int_until) X(bank) X(bank_shift) X(program) X(fault) X(fault_pc) X(fault_info)
int main(void){
#define C(f) +sizeof(((ZTCpu*)0)->f)
    size_t cpu=0 CPU_FIELDS(C);
#undef C
#define C(f) +sizeof(((ZTZ80*)0)->f)
    size_t z80=0 Z80_FIELDS(C);
#undef C
    printf("%zu\n",cpu+z80+offsetof(ZTNativeMenuVDP,dma_68k_reader)+sizeof(ZTNativeMenuVDP)-offsetof(ZTNativeMenuVDP,dma_fill_active));
    return 0;
}
