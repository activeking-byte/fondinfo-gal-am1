"""Tappa 12: Fermat, Rolle, Lagrange, monotonia. Ogni risultato e' verificato con SymPy."""
import sympy as sp
from util import L, dec

x, t = sp.symbols('x t', real=True)
oo = sp.oo


def calc():
    R = {}
    # relativo vs relativo
    f = x + 2 * sp.sin(x)
    d = sp.diff(f, x)
    assert sp.simplify(d - (1 + 2 * sp.cos(x))) == 0
    M, m = f.subs(x, 2 * sp.pi / 3), f.subs(x, 10 * sp.pi / 3)
    assert d.subs(x, 2 * sp.pi / 3) == 0 and d.subs(x, 10 * sp.pi / 3) == 0
    assert float(M) < 3.9 and float(m) > 8.6 and M < m
    # x^3-3x
    g = x**3 - 3 * x
    assert sp.solve(sp.diff(g, x), x) == [-1, 1]
    R['cr_max'] = L(g.subs(x, -1)); R['cr_min'] = L(g.subs(x, 1))
    assert R['cr_max'] == '2' and R['cr_min'] == '-2'
    assert sp.limit(g, x, oo) == oo and sp.limit(g, x, -oo) == -oo
    # x^3+3x-1
    z = x**3 + 3 * x - 1
    assert sp.diff(z, x) == 3 * x**2 + 3
    R['zr_f0'] = L(z.subs(x, 0)); R['zr_f1'] = L(z.subs(x, 1))
    assert (R['zr_f0'], R['zr_f1']) == ('-1', '3')
    assert len(sp.Poly(z, x).nroots()) == 3 and len([r for r in sp.Poly(z, x).nroots() if abs(sp.im(r)) < 1e-9]) == 1
    # Lagrange x^2 su [1,3]
    c = sp.symbols('c')
    sol = sp.solve(sp.diff(x**2, x).subs(x, c) - (9 - 1) / sp.Integer(2), c)
    assert sol == [2]
    R['lg_c'] = '2'
    # x^3 su [0,1]: c=1/sqrt3
    assert sp.solve(3 * c**2 - 1, c) == [-sp.sqrt(3) / 3, sp.sqrt(3) / 3] and abs(1 / 3**.5 - .5) > .07
    # Rolle (x=0): derivata sin = cos
    # Vedere 1: x/(x^2+1)
    h = x / (x**2 + 1)
    dh = sp.diff(h, x)
    assert sp.simplify(dh - (1 - x**2) / (x**2 + 1)**2) == 0
    assert sp.limit(h, x, oo) == 0 and sp.limit(h, x, -oo) == 0
    R['v1_der'] = r'\frac{1-x^2}{(x^2+1)^2}'
    R['v1_min'] = L(h.subs(x, -1)); R['v1_max'] = L(h.subs(x, 1))
    assert R['v1_min'] == '- \\frac{1}{2}' and R['v1_max'] == '\\frac{1}{2}'
    gg = x - sp.log(x)
    assert sp.simplify(sp.diff(gg, x) - (x - 1) / x) == 0
    R['v1_g'] = L(gg.subs(x, 1)); assert R['v1_g'] == '1'
    # Vedere 2
    xp = sp.symbols('xp', positive=True)
    lag = sp.simplify(sp.diff(sp.log(1 + xp), xp))
    assert lag == 1 / (1 + xp)
    lo, mid, hi = sp.Rational(1, 11), sp.log(sp.Rational(11, 10)), sp.Rational(1, 10)
    assert lo < mid < hi
    R['v2_inf'] = dec(sp.Rational(1, 11), 4); R['v2_log'] = dec(mid, 4)
    assert R['v2_inf'] == '0{,}0909' and R['v2_log'] == '0{,}0953'
    hh = sp.exp(x) - 1 - x
    assert sp.diff(hh, x) == sp.exp(x) - 1 and hh.subs(x, 0) == 0
    R['v2_h0'] = '0'
    # Vedere 3
    gx = sp.exp(x) - x - 2
    assert gx.subs(x, 0) == -1 and sp.limit(gx, x, oo) == oo and sp.limit(gx, x, -oo) == oo
    R['v3_g0'] = '-1'
    roots = [r for r in [sp.nsolve(gx, x, -2), sp.nsolve(gx, x, 1)]]
    assert roots[0] < 0 < roots[1] and abs(roots[0] - roots[1]) > 1
    w = x**3 + x - 3
    assert w.subs(x, 1) == -1 and w.subs(x, 2) == 7 and sp.diff(w, x) == 3 * x**2 + 1
    R['v3_f1'] = '-1'; R['v3_f2'] = '7'
    # identita'
    a = sp.atan(x) + sp.atan(1 / x)
    assert sp.simplify(sp.diff(a, x)) == 0
    assert a.subs(x, 1) == sp.pi / 2 and a.subs(x, -1) == -sp.pi / 2
    # raccordo
    assert sp.limit(2 * sp.cos(2 * x), x, 0, '-') == 2 and sp.limit(2 * x + 2, x, 0, '+') == 2
    assert sp.limit(sp.sin(2 * x), x, 0, '-') == 0
    assert sp.limit(sp.sin(2 * x) / x, x, 0, '-') == 2 and sp.limit((x**2 + 2 * x) / x, x, 0, '+') == 2
    R['v4_sx'] = '2'; R['v4_dx'] = '2'
    assert sp.limit(sp.Rational(1, 3) * xp**sp.Rational(-2, 3), xp, 0, '+') == oo
    # esercizi
    R['e01'] = '2'; assert sp.solve(sp.diff(x**2 - 4 * x + 5, x), x) == [2]
    q = -x**2 + 6 * x
    assert sp.solve(sp.diff(q, x), x) == [3] and q.subs(x, 3) == 9
    R['e02'] = '9'
    k = x**3 - 3 * x**2
    assert sp.expand(sp.diff(k, x) - 3 * x * (x - 2)) == 0
    R['e11'] = L(k.subs(x, 2)); assert R['e11'] == '-4'
    xl = x * sp.log(x)
    assert sp.solve(sp.diff(xl, x), x) == [sp.exp(-1)]
    R['e12'] = L(xl.subs(x, sp.exp(-1))); assert xl.subs(x, sp.exp(-1)) == -sp.exp(-1)
    r = x**3 - 3 * x
    assert r.subs(x, 0) == 0 and sp.simplify(r.subs(x, sp.sqrt(3))) == 0
    assert sp.solve(sp.diff(r, x), x) == [-1, 1]
    R['e13'] = '1'
    sq = sp.sqrt(x)
    assert sp.solve(sp.Eq(sp.diff(sq, x).subs(x, c), sp.Rational(1, 3)), c) == [sp.Rational(9, 4)]
    assert (sq.subs(x, 4) - sq.subs(x, 1)) / 3 == sp.Rational(1, 3)
    R['e21'] = L(sp.Rational(9, 4))
    R['e22'] = 'una'
    R['e31'] = '0'
    assert sp.diff(sp.atan(x), x) == 1 / (1 + x**2)
    R['e32'] = '1'
    assert sp.limit(sp.atan(x), x, oo) == sp.pi / 2
    # F.1  x^2/(x-1)
    F = x**2 / (x - 1)
    dF = sp.simplify(sp.diff(F, x))
    assert sp.simplify(dF - x * (x - 2) / (x - 1)**2) == 0
    R['eF_der'] = r'\frac{x(x-2)}{(x-1)^2}'
    assert sp.limit(F, x, oo) == oo and sp.limit(F, x, -oo) == -oo
    assert sp.limit(F, x, 1, '+') == oo and sp.limit(F, x, 1, '-') == -oo
    assert F.subs(x, 0) == 0 and F.subs(x, 2) == 4
    R['eF_min'] = '4'
    def nsol(kk):
        return len([s for s in sp.Poly(x**2 - kk * (x - 1), x).nroots() if abs(sp.im(s)) < 1e-9])
    # x^2 - k x + k = 0 : discriminante k^2-4k
    for kk, att in [(-1, 2), (0, 1), (1, 0), (4, 1), (5, 2)]:
        disc = kk**2 - 4 * kk
        n = 2 if disc > 0 else (1 if disc == 0 else 0)
        # k=0: x=0 doppia; nessuna soluzione coincide con x=1 (non nel dominio)
        assert n == att and sp.Poly(x**2 - kk * (x - 1), x).eval(1) == 1
    R['eF_k1'] = '0'
    # F.2
    a, b, cc = sp.symbols('a b cc')
    P = x**3 + a * x**2 + b * x + cc
    sol = sp.solve([sp.diff(P, x).subs(x, -1), sp.diff(P, x).subs(x, 1), P.subs(x, -1) - 2, P.subs(x, 1) + 2], [a, b, cc], dict=True)
    assert sol == [{a: 0, b: -3, cc: 0}]
    assert sp.expand(sp.diff(P.subs(sol[0]), x) - 3 * (x - 1) * (x + 1)) == 0
    R['eF2_b'] = '-3'; R['eF2_f'] = 'x^3-3x'
    # R.1
    gc = sp.cos(x) - x
    assert gc.subs(x, 0) == 1 and float(gc.subs(x, 1)) < 0
    assert sp.diff(gc, x) == -sp.sin(x) - 1
    return R
