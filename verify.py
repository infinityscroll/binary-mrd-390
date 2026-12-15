"""A lower bound from explicit codes, using simultaneous conjugacy invariants."""
from itertools import permutations
from pathlib import Path
if not __debug__: raise SystemExit("Run without -O")
I = 0x1041041
def table(a):
    out = [0]
    for j in range(0,25,5):
        b = (a>>j)&31
        out += [x^b for x in out]
    return out
def product(v,b):
    return v[b&31] | v[(b>>5)&31]<<5 | v[(b>>10)&31]<<10 | v[(b>>15)&31]<<15 | v[b>>20]<<20
def inverse(x):
    t = table(x)
    assert len(set(t)) == 32
    return sum(t.index(1<<j)<<(5*j) for j in range(5))
def tr(a):
    return (a&I).bit_count()&1
def signature(a,b):
    assert 0 < a < 2**25 and 0 < b < 2**25
    d = [0,I,a,a^I,b,b^I,a^b,a^b^I]
    result = []
    for x in range(1,8):
        r = table(inverse(d[x]))
        W = [product(r,y) for y in d]
        T = list(map(table,W))
        for y,z in permutations(range(1,8),2):
            if x in (y,z,y^z): continue
            u,v = W[y],W[z]
            uv = product(T[y],v)
            uuv = product(T[y],uv)
            uvv = product(table(uv),v)
            q = product(table(uuv),uvv)
            s = (tr(u),tr(v),tr(uv),tr(uuv),tr(uvv),tr(q),tr(product(T[y],q)),tr(product(T[z],q)))
            result.append(s)
    assert len(result) == 168
    return tuple(sorted(result))
if __name__ == '__main__':
    L = [tuple(map(int,l.split())) for l in Path('reps.txt').read_text().splitlines()]
    proofs = {signature(*p) for p in L}
    print('distinct trace profiles',len(proofs))
    assert len(L) == len(proofs) == 390
