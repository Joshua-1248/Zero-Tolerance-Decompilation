#include "native_sound_chips_r164.h"
#include <math.h>
#include <string.h>

/* ------------------------------------------------------------- tables */
static uint16_t logsin_tab[256];   /* -log2(sin) * 256, quarter wave */
static uint16_t exp_tab[256];      /* (2^(-x/256))*1024 mantissa, as on the chip */
static int tables_ready;
static void build_tables(void) {
    if(tables_ready) return;
    for(int i = 0; i < 256; i++) {
        double s = sin(((double)i + 0.5) * 3.14159265358979323846 / 512.0);
        logsin_tab[i] = (uint16_t)lround(-log(s) / log(2.0) * 256.0);
        exp_tab[i] = (uint16_t)lround((pow(2.0, (double)(255 - i) / 256.0) - 1.0) * 1024.0);
    }
    tables_ready = 1;
}
/* Detune (DT1) table in phase-increment units, indexed [keycode][dt&3]. */
static const uint8_t dt_tab[32][4] = {
    {0,0,1,2},{0,0,1,2},{0,0,1,2},{0,0,1,2},{0,1,2,2},{0,1,2,3},{0,1,2,3},{0,1,2,3},
    {0,1,2,4},{0,1,3,4},{0,1,3,4},{0,1,3,5},{0,2,4,5},{0,2,4,6},{0,2,4,6},{0,2,5,7},
    {0,2,5,8},{0,3,6,8},{0,3,6,9},{0,3,7,10},{0,4,8,11},{0,4,8,12},{0,4,9,13},{0,5,10,14},
    {0,5,11,16},{0,6,12,17},{0,6,13,19},{0,7,14,20},{0,8,16,22},{0,8,16,22},{0,8,16,22},{0,8,16,22}};
/* EG increment patterns per rate (8 steps), standard OPN behaviour. */
/* LFO: samples per LFO step, and PM/AM shapes. */
static const uint8_t lfo_period[8] = {108, 77, 71, 67, 62, 44, 8, 5};
static const uint8_t lfo_am_shift[4] = {8, 3, 1, 0};

/* ------------------------------------------------------------- YM2612 */
static unsigned keycode(uint16_t fnum, uint8_t block) {
    unsigned f11 = (fnum >> 10) & 1u, f10 = (fnum >> 9) & 1u, f9 = (fnum >> 8) & 1u, f8 = (fnum >> 7) & 1u;
    unsigned n4 = f11, n3 = (f11 & (f10 | f9 | f8)) | ((f11 ^ 1u) & f10 & f9 & f8);
    return (unsigned)(block << 2) | (n4 << 1) | n3;
}
static void op_update_inc(ZTYM2612 *y, ZTYMCh *c, unsigned opi, int ci) {
    ZTYMOp *o = &c->op[opi];
    uint16_t fnum = c->fnum; uint8_t block = c->block; unsigned kc = c->kc;
    if(ci == 2 && y->ch3_mode && opi < 3) {   /* ch3 special: S1,S2,S3 own freq (S4 uses ch) */
        static const int map[3] = {1, 0, 2};  /* op S1<-A9, S3<-A8, S2<-AA */
        int k = map[opi];
        fnum = y->ch3_fnum[k]; block = y->ch3_block[k]; kc = y->ch3_kc[k];
    }
    {
        int32_t base = (int32_t)(((uint32_t)fnum << block) >> 1);
        int32_t d = dt_tab[kc][o->dt & 3u];
        if(o->dt & 4u) d = -d;
        base = (base + d) & 0x1FFFF;
        o->inc = o->mul ? (uint32_t)base * o->mul : (uint32_t)base >> 1;
        o->inc &= 0xFFFFFu;
    }
}
static void ch_update(ZTYM2612 *y, int ci) {
    ZTYMCh *c = &y->ch[ci];
    c->kc = (uint8_t)keycode(c->fnum, c->block);
    for(unsigned i = 0; i < 4; i++) op_update_inc(y, c, i, ci);
}
void zt_ym_reset(ZTYM2612 *y) {
    build_tables();
    memset(y, 0, sizeof *y);
    for(int c = 0; c < 6; c++) {
        y->ch[c].pan = 0xC0;
        for(int o = 0; o < 4; o++) { y->ch[c].op[o].att = 0x3FF; y->ch[c].op[o].state = 3; }
    }
}
static unsigned op_rks(const ZTYMOp *o, unsigned kc) { return kc >> (3u - o->ks); }
static void key_on(ZTYMOp *o, unsigned kc, int on) {
    if(on && !o->key) {
        o->phase = 0; o->state = 0; o->ssg_inv = 0;
        if(2u * o->ar + op_rks(o, kc) >= 62u) { o->att = 0; o->state = 1; }
    } else if(!on && o->key) {
        o->state = 3;
        if(o->ssg & 8u && o->ssg_inv) { o->att = (uint16_t)((0x200u - o->att) & 0x3FFu); o->ssg_inv = 0; }
    }
    o->key = (uint8_t)on;
}
void zt_ym_write(ZTYM2612 *y, unsigned port, uint8_t v) {
    unsigned part = (port >> 1) & 1u;
    if(!(port & 1u)) { y->addr[part] = v; return; }
    {
        unsigned r = y->addr[part];
        if(part == 0 && r < 0x30u) {
            switch(r) {
            case 0x22: y->lfo_en = (v >> 3) & 1u; y->lfo_freq = v & 7u; if(!y->lfo_en) y->lfo_cnt = 0; break;
            case 0x27: y->ch3_mode = (v & 0xC0u) != 0; for(unsigned o = 0; o < 4; o++) op_update_inc(y, &y->ch[2], o, 2); break;
            case 0x28: {
                unsigned cn = v & 7u, ci;
                if((cn & 3u) == 3u) break;
                ci = (cn & 3u) + ((cn & 4u) ? 3u : 0u);
                /* key bits: 4=S1 5=S2 6=S3 7=S4 ; storage op[0]=S1 op[1]=S3 op[2]=S2 op[3]=S4 */
                key_on(&y->ch[ci].op[0], y->ch[ci].kc, (v >> 4) & 1u);
                key_on(&y->ch[ci].op[2], y->ch[ci].kc, (v >> 5) & 1u);
                key_on(&y->ch[ci].op[1], y->ch[ci].kc, (v >> 6) & 1u);
                key_on(&y->ch[ci].op[3], y->ch[ci].kc, (v >> 7) & 1u);
                break; }
            case 0x2A: y->dac = v; break;
            case 0x2B: y->dac_en = (v >> 7) & 1u; break;
            default: break;
            }
            return;
        }
        if(r < 0x30u) return;
        {
            unsigned chn = r & 3u, ci = chn + part * 3u;
            if(chn == 3u) return;
            if(r < 0xA0u) {
                /* slot order in register map: +0 S1, +4 S3, +8 S2, +C S4 -> op[0..3] */
                ZTYMOp *o = &y->ch[ci].op[(r >> 2) & 3u];
                switch(r & 0xF0u) {
                case 0x30: o->dt = (v >> 4) & 7u; o->mul = v & 15u; op_update_inc(y, &y->ch[ci], (r >> 2) & 3u, (int)ci); break;
                case 0x40: o->tl = v & 0x7Fu; break;
                case 0x50: o->ks = v >> 6; o->ar = v & 31u; break;
                case 0x60: o->am = v >> 7; o->dr = v & 31u; break;
                case 0x70: o->sr = v & 31u; break;
                case 0x80: o->sl = v >> 4; o->rr = v & 15u; break;
                case 0x90: o->ssg = v & 15u; break;
                default: break;
                }
                return;
            }
            switch(r & 0xFCu) {
            case 0xA0: y->ch[ci].fnum = (uint16_t)(((y->ch[ci].fnum_hi_latch & 7u) << 8) | v);
                       y->ch[ci].block = (uint8_t)((y->ch[ci].fnum_hi_latch >> 3) & 7u); ch_update(y, (int)ci); break;
            case 0xA4: y->ch[ci].fnum_hi_latch = v & 0x3Fu; break;
            case 0xA8: if(part == 0) { y->ch3_fnum[chn] = (uint16_t)(((y->ch3_latch[chn] & 7u) << 8) | v);
                           y->ch3_block[chn] = (uint8_t)((y->ch3_latch[chn] >> 3) & 7u);
                           y->ch3_kc[chn] = (uint8_t)keycode(y->ch3_fnum[chn], y->ch3_block[chn]);
                           for(unsigned o = 0; o < 4; o++) op_update_inc(y, &y->ch[2], o, 2); } break;
            case 0xAC: if(part == 0) y->ch3_latch[chn] = v & 0x3Fu; break;
            case 0xB0: y->ch[ci].fb = (v >> 3) & 7u; y->ch[ci].alg = v & 7u; break;
            case 0xB4: y->ch[ci].pan = v & 0xC0u; y->ch[ci].ams = (v >> 4) & 3u; y->ch[ci].fms = v & 7u; break;
            default: break;
            }
        }
    }
}

static const uint8_t eg_row[8][8] = {
    {0,1,0,1,0,1,0,1},{0,1,0,1,1,1,0,1},{0,1,1,1,0,1,1,1},{0,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1},{1,1,1,2,1,1,1,2},{1,2,1,2,1,2,1,2},{1,2,2,2,1,2,2,2}};
/* Envelope generator, run once per 3 output samples.  Rates 0..63 as
 * 2*R + key scale; below 48 the update is gated by the global counter
 * (shift 11..0), 48..59 use rows 4..7 scaled x1/x2/x4, 60..63 step by 8. */
static void eg_step(ZTYMOp *o, unsigned kc, uint32_t counter) {
    unsigned rate, inc;
    unsigned rks = op_rks(o, kc);
    switch(o->state) {
    case 0: rate = o->ar ? 2u * o->ar + rks : 0u; break;
    case 1: rate = o->dr ? 2u * o->dr + rks : 0u; break;
    case 2: rate = o->sr ? 2u * o->sr + rks : 0u; break;
    default: rate = 4u * o->rr + 2u + rks; break;
    }
    if(rate > 63u) rate = 63u;
    if(rate == 0u) return;
    if(rate < 48u) {
        unsigned shift = 11u - (rate >> 2);
        if(counter & ((1u << shift) - 1u)) return;
        inc = eg_row[rate & 3u][(counter >> shift) & 7u];
    } else if(rate < 60u) {
        inc = (unsigned)eg_row[4u + (rate & 3u)][counter & 7u] << ((rate >> 2) - 12u);
    } else {
        inc = 8u;
    }
    if(!inc) return;
    switch(o->state) {
    case 0:
        if(rate >= 62u) o->att = 0;
        else {
            int32_t a = (int32_t)o->att;
            a += ((int32_t)~(uint32_t)a * (int32_t)inc) >> 4;
            o->att = (uint16_t)(a < 0 ? 0 : a);
        }
        if(o->att == 0) o->state = 1;
        break;
    case 1: {
        unsigned sl = o->sl == 15u ? 0x3E0u : (unsigned)o->sl << 5;
        unsigned a = o->att + ((o->ssg & 8u) ? 4u * inc : inc);
        o->att = (uint16_t)(a > 0x3FFu ? 0x3FFu : a);
        if(o->att >= sl) o->state = 2;
        break; }
    default: {
        unsigned a = o->att + ((o->ssg & 8u) && o->state == 2 ? 4u * inc : inc);
        o->att = (uint16_t)(a > 0x3FFu ? 0x3FFu : a);
        break; }
    }
}

static void ssg_update(ZTYMOp *o) {
    if(!(o->ssg & 8u) || o->att < 0x200u || o->state == 3) return;
    if(o->ssg & 1u) {                 /* hold */
        if(o->ssg & 2u) o->ssg_inv = 1;
        o->att = 0x3FF; if(!(o->ssg & 2u)) o->ssg_inv = 0;
        if(o->ssg & 2u) o->att = 0;
        return;
    }
    if(o->ssg & 2u) o->ssg_inv ^= 1u; /* alternate */
    else o->phase = 0;
    o->state = 0;
    o->att = 0x3FF;
}

static int16_t op_out(const ZTYMOp *o, unsigned phase10, unsigned att_total) {
    unsigned p = phase10 & 0x3FFu, idx = p & 0x1FFu;
    unsigned l, m, out;
    if(idx & 0x100u) idx = 0x1FFu - idx;
    l = logsin_tab[idx & 0xFFu] + (att_total << 2);
    if(l >= 0x1A00u) return 0;
    m = exp_tab[l & 0xFFu] | 0x400u;
    out = (m << 2) >> (l >> 8);
    (void)o;
    return (int16_t)((p & 0x200u) ? -(int)out : (int)out);
}

void zt_ym_sample(ZTYM2612 *y, int32_t *outl, int32_t *outr) {
    int32_t L = 0, R = 0;
    unsigned am_val = 0, pm_step = 0;
    /* LFO */
    if(y->lfo_en) {
        if(++y->lfo_sub >= lfo_period[y->lfo_freq]) { y->lfo_sub = 0; y->lfo_cnt = (uint8_t)((y->lfo_cnt + 1u) & 127u); }
    }
    am_val = (y->lfo_cnt & 64u) ? (y->lfo_cnt & 63u) * 2u : (63u - (y->lfo_cnt & 63u)) * 2u;
    pm_step = y->lfo_cnt >> 2;           /* 32 steps */
    /* EG runs every 3 samples */
    if(++y->eg_timer >= 3u) {
        y->eg_timer = 0; y->eg_counter++;
        for(int c = 0; c < 6; c++) for(int o = 0; o < 4; o++) {
            ZTYMOp *op = &y->ch[c].op[o];
            unsigned kc = y->ch[c].kc;
            ssg_update(op);
            eg_step(op, kc, y->eg_counter);
        }
    }
    for(int ci = 0; ci < 6; ci++) {
        ZTYMCh *c = &y->ch[ci];
        int32_t o0, o1, o2, o3, mod, sum;
        unsigned att[4];
        unsigned ph[4];
        if(ci == 5 && y->dac_en) {
            sum = ((int32_t)y->dac - 128) * 64;
        } else {
            for(int i = 0; i < 4; i++) {
                ZTYMOp *op = &c->op[i];
                unsigned a = op->att;
                if((op->ssg & 8u) && op->ssg_inv && op->state != 3) a = (0x200u - a) & 0x3FFu;
                a += (unsigned)op->tl << 3;
                if(op->am && c->ams) a += am_val >> lfo_am_shift[c->ams];
                att[i] = a > 0x3FFu ? 0x3FFu : a;
                {
                    uint32_t inc = op->inc;
                    if(c->fms && y->lfo_en) {
                        /* vibrato: documented FMS depths in cents, triangle LFO
                         * (approximation of the chip's table-driven PM). */
                        static const double cents[8] = {0, 3.4, 6.7, 10, 14, 20, 40, 80};
                        int tri = (int)(pm_step & 15u); double sh;
                        if(pm_step & 8u) tri = 15 - (int)(pm_step & 15u) + 0;
                        tri = (int)((pm_step & 8u) ? (15u - (pm_step & 7u) - 8u) : (pm_step & 7u));
                        sh = cents[c->fms] * (double)tri / 7.0 * ((pm_step & 16u) ? -1.0 : 1.0);
                        inc = (uint32_t)((double)inc * pow(2.0, sh / 1200.0)) & 0xFFFFFu;
                    }
                    ph[i] = op->phase >> 10;
                    op->phase = (op->phase + inc) & 0xFFFFFu;
                }
            }
            /* op[0]=S1 op[1]=S3 op[2]=S2 op[3]=S4 */
            mod = c->fb ? (c->op[0].out[0] + c->op[0].out[1]) >> (10 - c->fb) : 0;
            o0 = op_out(&c->op[0], ph[0] + (unsigned)mod, att[0]);
            c->op[0].out[1] = c->op[0].out[0]; c->op[0].out[0] = (int16_t)o0;
            switch(c->alg) {
            case 0: o2 = op_out(0, ph[2] + (unsigned)(o0 >> 1), att[2]); o1 = op_out(0, ph[1] + (unsigned)(o2 >> 1), att[1]); o3 = op_out(0, ph[3] + (unsigned)(o1 >> 1), att[3]); sum = o3; break;
            case 1: o2 = op_out(0, ph[2], att[2]); o1 = op_out(0, ph[1] + (unsigned)((o0 + o2) >> 1), att[1]); o3 = op_out(0, ph[3] + (unsigned)(o1 >> 1), att[3]); sum = o3; break;
            case 2: o2 = op_out(0, ph[2], att[2]); o1 = op_out(0, ph[1] + (unsigned)(o2 >> 1), att[1]); o3 = op_out(0, ph[3] + (unsigned)((o0 + o1) >> 1), att[3]); sum = o3; break;
            case 3: o2 = op_out(0, ph[2] + (unsigned)(o0 >> 1), att[2]); o1 = op_out(0, ph[1], att[1]); o3 = op_out(0, ph[3] + (unsigned)((o2 + o1) >> 1), att[3]); sum = o3; break;
            case 4: o2 = op_out(0, ph[2] + (unsigned)(o0 >> 1), att[2]); o1 = op_out(0, ph[1], att[1]); o3 = op_out(0, ph[3] + (unsigned)(o1 >> 1), att[3]); sum = o2 + o3; break;
            case 5: o2 = op_out(0, ph[2] + (unsigned)(o0 >> 1), att[2]); o1 = op_out(0, ph[1] + (unsigned)(o0 >> 1), att[1]); o3 = op_out(0, ph[3] + (unsigned)(o0 >> 1), att[3]); sum = o2 + o1 + o3; break;
            case 6: o2 = op_out(0, ph[2] + (unsigned)(o0 >> 1), att[2]); o1 = op_out(0, ph[1], att[1]); o3 = op_out(0, ph[3], att[3]); sum = o2 + o1 + o3; break;
            default: o2 = op_out(0, ph[2], att[2]); o1 = op_out(0, ph[1], att[1]); o3 = op_out(0, ph[3], att[3]); sum = o0 + o2 + o1 + o3; break;
            }
            if(sum > 8191) sum = 8191;
            if(sum < -8192) sum = -8192;
        }
        /* 9-bit DAC: the YM2612 drops the 5 low bits of each channel. */
        sum = (int32_t)((uint32_t)sum & ~31u);
        c->out = sum;
        if(c->pan & 0x80u) L += sum;
        if(c->pan & 0x40u) R += sum;
    }
    *outl = L; *outr = R;
}

/* ------------------------------------------------------------- timers */
static void timer_advance(ZTYM2612 *y, double t) {
    int64_t now = (int64_t)t, d = now - y->timer_clock;
    if(d <= 0) return;
    y->timer_clock = now;
    if(y->timer_ctrl & 1u) {
        int64_t per = 1024 - y->ta_val; if(per <= 0) per = 1;
        y->ta_cnt -= d;
        while(y->ta_cnt <= 0) { y->ta_cnt += per; if(y->timer_ctrl & 4u) y->status |= 1u; }
    }
    if(y->timer_ctrl & 2u) {
        int64_t per = 16 * (256 - (int64_t)y->tb_val); if(per <= 0) per = 16;
        y->tb_cnt -= d;
        while(y->tb_cnt <= 0) { y->tb_cnt += per; if(y->timer_ctrl & 8u) y->status |= 2u; }
    }
}
void zt_ym_timer_write(ZTYM2612 *y, double t, unsigned port, uint8_t v, uint8_t *addr_latch) {
    unsigned part = (port >> 1) & 1u;
    timer_advance(y, t);
    if(!(port & 1u)) { addr_latch[part] = v; return; }
    if(part) return;
    switch(addr_latch[0]) {
    case 0x24: y->ta_val = (uint16_t)((y->ta_val & 3u) | ((unsigned)v << 2)); break;
    case 0x25: y->ta_val = (uint16_t)((y->ta_val & 0x3FCu) | (v & 3u)); break;
    case 0x26: y->tb_val = v; break;
    case 0x27: {
        uint8_t old = y->timer_ctrl;
        if((v & 1u) && !(old & 1u)) y->ta_cnt = 1024 - y->ta_val;
        if((v & 2u) && !(old & 2u)) y->tb_cnt = 16 * (256 - (int64_t)y->tb_val);
        if(v & 0x10u) y->status &= (uint8_t)~1u;
        if(v & 0x20u) y->status &= (uint8_t)~2u;
        y->timer_ctrl = v & 0x0Fu;
        break; }
    default: break;
    }
}
uint8_t zt_ym_status(ZTYM2612 *y, double t) {
    timer_advance(y, t);
    return y->status & 3u;
}

/* ------------------------------------------------------------- PSG */
void zt_psg_reset(ZTPSG *p) {
    memset(p, 0, sizeof *p);
    for(int i = 0; i < 4; i++) p->vol[i] = 15;
    p->lfsr = 0x8000;
}
void zt_psg_write(ZTPSG *p, uint8_t v) {
    if(v & 0x80u) {
        p->latch = (v >> 4) & 7u;
        if(p->latch & 1u) p->vol[p->latch >> 1] = v & 15u;
        else if((p->latch >> 1) < 3u) p->tone[p->latch >> 1] = (uint16_t)((p->tone[p->latch >> 1] & 0x3F0u) | (v & 15u));
        else { p->noise_ctl = v & 7u; p->lfsr = 0x8000; }
    } else {
        if(p->latch & 1u) p->vol[p->latch >> 1] = v & 15u;
        else if((p->latch >> 1) < 3u) p->tone[p->latch >> 1] = (uint16_t)((p->tone[p->latch >> 1] & 15u) | ((v & 0x3Fu) << 4));
        else { p->noise_ctl = v & 7u; p->lfsr = 0x8000; }
    }
}
/* 2 dB per step, max ~ 0.25 of one FM channel at full scale per channel. */
static const int16_t psg_vol[16] = {2048,1627,1292,1026,815,648,514,409,325,258,205,163,129,103,82,0};
int32_t zt_psg_tick(ZTPSG *p) {
    int32_t s = 0;
    for(int i = 0; i < 3; i++) {
        if(p->cnt[i]) p->cnt[i]--;
        if(!p->cnt[i]) { p->cnt[i] = p->tone[i] ? p->tone[i] : 1; if(p->tone[i] > 1) p->out[i] ^= 1u; else p->out[i] = 1; }
        s += p->out[i] ? psg_vol[p->vol[i]] : -psg_vol[p->vol[i]] * 0;
    }
    if(p->cnt[3]) p->cnt[3]--;
    if(!p->cnt[3]) {
        static const uint16_t nrate[3] = {0x10, 0x20, 0x40};
        unsigned r = p->noise_ctl & 3u;
        p->cnt[3] = r == 3u ? (p->tone[2] ? p->tone[2] : 1) : nrate[r];
        p->out[3] ^= 1u;
        if(p->out[3]) {   /* shift on rising edge */
            unsigned fb = (p->noise_ctl & 4u) ? ((p->lfsr & 1u) ^ ((p->lfsr >> 3) & 1u)) : (p->lfsr & 1u);
            p->lfsr = (uint16_t)((p->lfsr >> 1) | (fb << 15));
        }
    }
    s += (p->lfsr & 1u) ? psg_vol[p->vol[3]] : 0;
    return s;
}
