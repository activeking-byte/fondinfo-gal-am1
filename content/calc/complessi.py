"""Tappa 2: numeri complessi. Ogni risultato mostrato e' verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

I = sp.I
z, x, y = sp.symbols('z x y')
xr, yr = sp.symbols('xr yr', real=True)
th = sp.symbols('theta', real=True)


def eq(a, b):
    return sp.simplify(sp.expand_complex(sp.expand(a - b))) == 0


def calc():
    R = {}
    # algebrica
    assert sp.expand((1 + 2 * I) * (3 - I)) == 5 + 5 * I
    R['p1'] = L(5 + 5 * I)
    q = sp.simplify((3 + 4 * I) / (1 - 2 * I))
    assert sp.expand(q) == -1 + 2 * I
    assert sp.expand((3 + 4 * I) * (1 + 2 * I)) == -5 + 10 * I and sp.expand((1 - 2 * I) * (1 + 2 * I)) == 5
    R['q1'] = L(-1 + 2 * I)
    assert sp.simplify(1 / I) == -I
    assert I**2027 == -I and 2027 % 4 == 3
    assert [I**k for k in range(4)] == [1, I, -1, -I]
    assert sp.expand((2 - I) * (1 + 3 * I)) == 5 + 5 * I
    # coniugato, modulo
    assert sp.Abs(3 + 4 * I) == 5 and sp.Abs(3 - 4 * I) == 5
    assert sp.expand((3 + 4 * I) * sp.conjugate(3 + 4 * I)) == 25
    assert sp.simplify(sp.expand_complex(xr + I * yr) * sp.expand_complex(xr - I * yr) - (xr**2 + yr**2)) == 0
    assert sp.simplify(sp.expand_complex(1 / (xr + I * yr)) - (xr - I * yr) / (xr**2 + yr**2)) == 0
    assert sp.expand_complex(sp.Abs(sp.Rational(3) * (1 + I) * (2 - I))) == 3 * sp.sqrt(2) * sp.sqrt(5)
    # trigonometrica
    z1 = -1 + I
    assert sp.Abs(z1) == sp.sqrt(2) and sp.arg(z1) == sp.Rational(3, 4) * sp.pi
    z2 = 1 - sp.sqrt(3) * I
    assert sp.Abs(z2) == 2 and sp.arg(z2) == -sp.pi / 3
    assert sp.arg(-2) == sp.pi and sp.arg(-1 - I) == -3 * sp.pi / 4
    assert sp.atan(-1) == -sp.pi / 4          # arctan(y/x) da sola dice -pi/4 per -1+i: sbagliato
    assert sp.simplify(sp.sqrt(2) * (sp.cos(3 * sp.pi / 4) + I * sp.sin(3 * sp.pi / 4)) - z1) == 0
    assert sp.simplify(sp.expand_complex(2 * sp.exp(-I * sp.pi / 3)) - z2) == 0
    # Eulero
    assert sp.simplify(sp.exp(I * sp.pi) + 1) == 0
    assert sp.simplify(sp.expand_complex(sp.exp(I * th) * sp.exp(I * sp.pi / 2)) - sp.expand_complex(I * sp.exp(I * th))) == 0
    assert sp.simplify(sp.expand_complex(sp.exp(I * sp.pi / 2))) == I
    # de Moivre
    u = 2 * sp.exp(I * sp.pi / 3) * 3 * sp.exp(I * sp.pi / 6)
    assert sp.simplify(u - 6 * I) == 0
    assert sp.expand((1 + I)**8) == 16
    R['dm1'] = '16'
    assert sp.simplify(sp.expand((sp.sqrt(3) + I)**6) + 64) == 0
    R['dm2'] = '-64'
    a_, b_ = sp.symbols('a b', real=True)
    prod = (sp.cos(a_) + I * sp.sin(a_)) * (sp.cos(b_) + I * sp.sin(b_))
    assert sp.simplify(sp.expand_trig(sp.expand(prod - (sp.cos(a_ + b_) + I * sp.sin(a_ + b_)).expand(trig=True)))) == 0
    assert sp.simplify(sp.expand((1 + I) ** 2) - 2 * I) == 0
    # radici n-esime: (z+1)^3 = 8i
    ws = [2 * sp.exp(I * (sp.pi / 6 + 2 * k * sp.pi / 3)) for k in range(3)]
    want = [sp.sqrt(3) + I, -sp.sqrt(3) + I, -2 * I]
    for w, t in zip(ws, want):
        assert sp.simplify(sp.expand_complex(w) - t) == 0 and sp.simplify(sp.expand(t**3 - 8 * I)) == 0
    sol = sp.solve((z + 1)**3 - 8 * I, z)
    assert len(sol) == 3
    for t in want:
        assert any(sp.simplify(s - (t - 1)) == 0 for s in sol)
    R['w0'], R['w1'], R['w2'] = L(want[0]), L(want[1]), L(want[2])
    R['z0'], R['z1'], R['z2'] = L(want[0] - 1), L(want[1] - 1), L(want[2] - 1)
    # radici dell'unita' n=4,5 e somma nulla
    assert sp.simplify(sum(sp.exp(2 * I * sp.pi * k / 5) for k in range(5))) == 0 or abs(complex(sp.N(sum(sp.exp(2 * I * sp.pi * k / 5) for k in range(5))))) < 1e-12
    assert sorted(sp.solve(z**4 - 1, z), key=str) == sorted([1, -1, I, -I], key=str)
    # z^3 = conj z
    s3 = sp.solve([sp.re((xr + I * yr)**3 - (xr - I * yr)), sp.im((xr + I * yr)**3 - (xr - I * yr))], [xr, yr], dict=True)
    pts = {(d[xr], d[yr]) for d in s3}
    assert pts == {(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)}, pts
    # ex 2.1 z^2 = -3+4i
    assert sp.expand((1 + 2 * I)**2) == -3 + 4 * I
    assert {sp.simplify(s) for s in sp.solve(z**2 + 3 - 4 * I, z)} == {1 + 2 * I, -1 - 2 * I}
    # z^4 = -16
    s4 = sp.solve(z**4 + 16, z)
    assert len(s4) == 4 and all(sp.simplify(sp.expand(t**4 + 16)) == 0 for t in s4)
    for t in [sp.sqrt(2) + sp.sqrt(2) * I, -sp.sqrt(2) + sp.sqrt(2) * I, -sp.sqrt(2) - sp.sqrt(2) * I, sp.sqrt(2) - sp.sqrt(2) * I]:
        assert sp.simplify(sp.expand(t**4 + 16)) == 0
    # (z-i)^3 = -8
    for t in [1 + sp.sqrt(3) * I, -2, 1 - sp.sqrt(3) * I]:
        assert sp.simplify(sp.expand(t**3 + 8)) == 0
    R['e31a'], R['e31b'], R['e31c'] = L(1 + sp.sqrt(3) * I + I), L(-2 + I), L(1 - sp.sqrt(3) * I + I)
    # z^2 = 2 conj z : 0, 2, -1 +- sqrt3 i
    for t in [0, 2, -1 + sp.sqrt(3) * I, -1 - sp.sqrt(3) * I]:
        assert sp.simplify(sp.expand(t**2 - 2 * sp.conjugate(t))) == 0
    s32 = sp.solve([sp.re((xr + I * yr)**2 - 2 * (xr - I * yr)), sp.im((xr + I * yr)**2 - 2 * (xr - I * yr))], [xr, yr], dict=True)
    assert len(s32) == 4
    # luogo |z-1| = |z+i|  -> y = -x
    d = sp.expand((xr - 1)**2 + yr**2 - xr**2 - (yr + 1)**2)
    assert sp.simplify(d - (-2 * xr - 2 * yr)) == 0
    # |z-2|<=1 ecc: |z-1|=|z-3| -> x=2
    assert sp.expand((xr - 1)**2 - (xr - 3)**2) == 4 * xr - 8
    # F.1: u = -sqrt3 + i
    u = -sp.sqrt(3) + I
    assert sp.Abs(u) == 2 and sp.arg(u) == 5 * sp.pi / 6
    rts = [2**sp.Rational(1, 3) * sp.exp(I * (5 * sp.pi / 6 + 2 * k * sp.pi) / 3) for k in range(3)]
    for r in rts:
        assert abs(complex(sp.N(r**3 - u))) < 1e-12
    prodr = sp.N(rts[0] * rts[1] * rts[2])
    assert abs(complex(prodr - sp.N(u))) < 1e-12
    angs = [sp.Rational(5, 18) * sp.pi, sp.Rational(5, 18) * sp.pi + 2 * sp.pi / 3, sp.Rational(5, 18) * sp.pi + 4 * sp.pi / 3]
    assert [sp.simplify(a_) for a_ in angs] == [5 * sp.pi / 18, 17 * sp.pi / 18, 29 * sp.pi / 18]
    ims = [float(sp.im(sp.N(r))) for r in rts]
    assert max(ims) == ims[0]       # parte immaginaria massima: k=0 (5pi/18)
    R['f1_k0'] = '\\frac{5\\pi}{18}'
    # F.2: conj(z)^2 = i z -> 0, e^{-i pi/6}, i, e^{i 7pi/6}
    cand = [0, sp.exp(-I * sp.pi / 6), I, sp.exp(7 * I * sp.pi / 6)]
    for t in cand:
        assert abs(complex(sp.N(sp.conjugate(t)**2 - I * t))) < 1e-12
    s2 = sp.solve([sp.re((xr - I * yr)**2 - I * (xr + I * yr)), sp.im((xr - I * yr)**2 - I * (xr + I * yr))], [xr, yr], dict=True)
    assert len(s2) == 4
    assert sp.simplify(sp.expand_complex(sp.exp(-I * sp.pi / 6)) - (sp.sqrt(3) / 2 - I / 2)) == 0
    assert sp.simplify(sp.expand_complex(sp.exp(7 * I * sp.pi / 6)) - (-sp.sqrt(3) / 2 - I / 2)) == 0
    # ripasso
    assert sp.solveset(sp.Abs(x + 1) >= 2, x, sp.S.Reals) == sp.Union(sp.Interval(-sp.oo, -3), sp.Interval(1, sp.oo))
    # eq. di secondo grado a coefficienti reali: z^2+2z+5
    assert sp.solve(z**2 + 2 * z + 5, z) == [-1 - 2 * I, -1 + 2 * I]
    # esc: somma radici terze unita' = 0
    assert sp.simplify(sp.expand_complex(sum(sp.exp(2 * I * sp.pi * k / 3) for k in range(3)))) == 0
    assert sp.Abs(1 + I + (1 - I)) == 2 and sp.Abs(1 + I) + sp.Abs(1 - I) == 2 * sp.sqrt(2)
    return R
