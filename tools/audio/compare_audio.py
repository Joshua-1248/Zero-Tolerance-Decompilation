#!/usr/bin/env python3
"""R164: compare a native WAV capture with a reference capture of the same
original sequence (raw s16 stereo at the reference rate, or WAV).  Aligns the
two by cross-correlating 10 ms energy envelopes, then reports the level ratio,
envelope correlation and the log-spectral distance per second.
usage: compare_audio.py native.wav reference.(wav|raw) [ref_rate]"""
import sys, wave, numpy as np
def load(path, rate=None):
    if path.endswith('.wav'):
        w = wave.open(path); rate = w.getframerate()
        d = np.frombuffer(w.readframes(w.getnframes()), dtype='<i2')
    else:
        d = np.frombuffer(open(path, 'rb').read(), dtype='<i2')
    d = d.reshape(-1, 2).astype(np.float64)
    return d, rate
nat, nr = load(sys.argv[1])
ref, rr = load(sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 44100)
def resample(x, r_from, r_to):
    n = int(len(x) * r_to / r_from)
    t = np.arange(n) * r_from / r_to
    return np.stack([np.interp(t, np.arange(len(x)), x[:, c]) for c in (0, 1)], 1)
ref = resample(ref, rr, nr)
win = nr // 100
def env(x):
    m = (x[:, 0] + x[:, 1]) / 2
    k = len(m) // win
    return np.sqrt((m[:k * win].reshape(k, win) ** 2).mean(1) + 1e-9)
en, er = env(nat), env(ref)
L = min(len(en), len(er))
best = (-2, 0)
for lag in range(-400, 401):
    a = en[max(0, lag):L + min(0, lag)]; b = er[max(0, -lag):L - max(0, lag)]
    n = min(len(a), len(b))
    if n < 100: continue
    c = np.corrcoef(np.log(a[:n]), np.log(b[:n]))[0, 1]
    if c > best[0]: best = (c, lag)
c, lag = best
print('alignment: native leads by %d ms, log-envelope correlation %.3f' % (-lag * 10, c))
s = -lag * win
if s > 0: nat2, ref2 = nat[s:], ref
else: nat2, ref2 = nat, ref[-s:]
n = min(len(nat2), len(ref2)); nat2, ref2 = nat2[:n], ref2[:n]
rn, rf = np.sqrt((nat2 ** 2).mean()), np.sqrt((ref2 ** 2).mean())
print('rms native %.0f reference %.0f ratio %.2f' % (rn, rf, rn / max(rf, 1)))
sec = nr
for i in range(n // sec):
    a = (nat2[i*sec:(i+1)*sec, 0] + nat2[i*sec:(i+1)*sec, 1]) / 2
    b = (ref2[i*sec:(i+1)*sec, 0] + ref2[i*sec:(i+1)*sec, 1]) / 2
    A = np.abs(np.fft.rfft(a * np.hanning(len(a)))); B = np.abs(np.fft.rfft(b * np.hanning(len(b))))
    # 1/3-octave band levels 60 Hz .. 12 kHz
    f = np.fft.rfftfreq(len(a), 1 / nr); edges = 60 * 2 ** (np.arange(0, 23) / 3)
    la = []; lb = []
    for lo, hi in zip(edges[:-1], edges[1:]):
        m = (f >= lo) & (f < hi)
        la.append(10 * np.log10((A[m] ** 2).sum() + 1)); lb.append(10 * np.log10((B[m] ** 2).sum() + 1))
    la, lb = np.array(la), np.array(lb)
    off = np.median(la - lb)
    print('  second %2d: rms %6.0f / %6.0f  band-spectrum distance %.1f dB (after %.1f dB gain), band corr %.3f'
          % (i, np.sqrt((a**2).mean()), np.sqrt((b**2).mean()), np.abs(la - lb - off).mean(), off, np.corrcoef(la, lb)[0, 1]))
