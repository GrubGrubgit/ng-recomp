"""parity_check.py: engine wall snaps vs tracer frame snaps.
Usage: parity_check.py ENG_SNAP TR_SNAP [--ram-max N]
Rule (E1): engine wall W matches tracer frame W+1.
Records are 4160B: 2048 RAM + 2048 VRAM + 64 trailer,
wall/frame number at trailer[46:48] LE.
Exit 0 iff VRAM diffs are 0 on every compared wall and RAM diffs
stay within --ram-max (default 2, the E1 stack-page phase budget).
"""
import sys
R = 4160
def load(p):
    d = open(p, 'rb').read()
    assert len(d) % R == 0, p
    return d
def wno(d, i):
    return d[i * R + 4096 + 46] | (d[i * R + 4096 + 47] << 8)
def main():
    a = sys.argv[1:]
    eng, tr = a[0], a[1]
    rmax = int(a[a.index('--ram-max') + 1]) if '--ram-max' in a else 2
    E, T = load(eng), load(tr)
    ne, nt = len(E) // R, len(T) // R
    em = {}
    for j in range(ne):
        em[wno(E, j)] = j
    n = 0
    badv = 0
    maxr = 0
    worst = None
    for i in range(nt):
        f = wno(T, i)
        if f == 0 or f - 1 not in em:
            continue
        j = em[f - 1]
        e, t = E[j * R:j * R + 4096], T[i * R:i * R + 4096]
        dr = sum(1 for x, y in zip(e[:2048], t[:2048]) if x != y)
        dv = sum(1 for x, y in zip(e[2048:4096], t[2048:4096]) if x != y)
        n += 1
        if dv:
            badv += 1
        if dr > maxr:
            maxr, worst = dr, f
        print('fr%5d wall%-5d ram=%d vram=%d' % (f, f - 1, dr, dv))
    ok = (badv == 0 and maxr <= rmax)
    print('compared=%d vram_bad=%d ram_max=%d(at fr %s) ram_allow=%d %s'
          % (n, badv, maxr, worst, rmax, 'PASS' if ok else 'FAIL'))
    return 0 if ok else 1
sys.exit(main())
