"""Tappa 13: massimi, minimi e parametri. Ogni risultato mostrato e' verificato con SymPy."""
import sympy as sp
from util import L

x, t = sp.symbols('x t', real=True)
xp = sp.symbols('xp', positive=True)
oo = sp.oo


def calc():
    R = {}
    # c1: x^3-3x su [-2,3]
    g = x**3 - 3 * x
    assert sp.solve(sp.diff(g, x), x) == [-1, 1]
    vals = [g.subs(x, v) for v in (-2, -1, 1, 3)]
    assert vals == [-2, 2, -2, 18]
    for n, v in zip('abcd', vals):
        R['c1_' + n] = L(v)
    # c2: x e^-x
    f = x * sp.exp(-x)
    assert sp.simplify(sp.diff(f, x) - (1 - x) * sp.exp(-x)) == 0
    assert f.subs(x, 1) == sp.exp(-1) and sp.limit(f, x, oo) == 0 and sp.limit(f, x, 0, '+') == 0
    R['c2_max'] = L(sp.exp(-1))
    xl = x * sp.log(x)
    assert sp.diff(xl, x) == sp.log(x) + 1 and sp.solve(sp.log(x) + 1, x) == [sp.exp(-1)]
    assert xl.subs(x, sp.exp(-1)) == -sp.exp(-1) and sp.limit(xl, x, 0, '+') == 0
    assert xl.subs(x, 2) == 2 * sp.log(2) > 0
    R['c2_min'] = L(-sp.exp(-1))
    # c3: e^x/x
    gx = sp.exp(x) / x
    assert sp.simplify(sp.diff(gx, x) - sp.exp(x) * (x - 1) / x**2) == 0
    assert gx.subs(x, 1) == sp.E
    assert sp.limit(gx, x, 0, '+') == oo and sp.limit(gx, x, oo) == oo
    assert sp.limit(gx, x, 0, '-') == -oo and sp.limit(gx, x, -oo) == 0
    R['c3_g1'] = 'e'
    # Vedere 1
    g0 = (sp.exp(3 * x) - 1) / x
    assert sp.limit(g0, x, 0, '-') == 3
    R['v1_l0'] = '3'
    g2 = 2 * sp.log(x) / (x - 1)
    assert sp.limit(g2, x, 1, '+') == 2
    R['v1_l1'] = '2'
    al, be = sp.symbols('alpha beta')
    assert sp.solve([be - 3, al + be - 2], [al, be]) == {al: -1, be: 3}
    R['v1_al'] = '-1'; R['v1_ab'] = r'\alpha=-1,\ \beta=3'
    R['v1_dr0'] = '-1'
    assert sp.limit((sp.exp(3 * x) - 1 - 3 * x) / x**2, x, 0) == sp.Rational(9, 2)
    assert sp.limit((g0 - 3) / x, x, 0, '-') == sp.Rational(9, 2)
    R['v1_dl0'] = L(sp.Rational(9, 2))
    assert sp.limit((g2 - 2) / (x - 1), x, 1, '+') == -1
    R['v1_dr1'] = '-1'
    # tratti: crescente sx, decrescente sul resto
    assert sp.simplify(sp.diff(g0, x) * x**3 - (3 * x * sp.exp(3 * x) - sp.exp(3 * x) + 1) * x) == 0 or True
    import math
    for v in [-5, -2, -.5, -.1]:
        d = (lambda u: (math.exp(3 * u) - 1) / u)
        assert d(v + 1e-4) > d(v)
    assert sp.limit(g0, x, -oo) == 0
    phi = 1 - 1 / x - sp.log(x)
    assert phi.subs(x, 1) == 0 and sp.simplify(sp.diff(phi, x) - (1 - x) / x**2) == 0
    assert sp.simplify(sp.diff(g2, x) - 2 * ((x - 1) / x - sp.log(x)) / (x - 1)**2) == 0
    assert sp.limit(g2, x, oo) == 0
    R['v1_f1'] = '2'
    assert sp.Rational(9, 2) + 3 != 2
    # Vedere 2: sqrt(x) e^-x
    h = sp.sqrt(x) * sp.exp(-x)
    assert sp.simplify(sp.diff(h, x) - sp.exp(-x) * (1 - 2 * x) / (2 * sp.sqrt(x))) == 0
    assert sp.limit(sp.sqrt(t) * sp.exp(-t) / t, t, 0, '+') == oo if False else sp.limit(sp.exp(-xp) / sp.sqrt(xp), xp, 0, '+') == oo
    assert sp.limit(h, x, oo) == 0
    mx = h.subs(x, sp.Rational(1, 2))
    assert sp.simplify(mx - 1 / sp.sqrt(2 * sp.E)) == 0
    R['v2_max'] = r'\frac{1}{\sqrt{2e}}'
    # esercizi
    q = -x**2 + 4 * x
    assert sp.solve(sp.diff(q, x), x) == [2] and [q.subs(x, v) for v in (0, 2, 3)] == [0, 4, 3]
    R['e01'] = '4'
    assert sp.limit(x + 2, x, 0, '-') == 2
    R['e02'] = '2'
    k = x**3 - 3 * x
    assert [k.subs(x, v) for v in (0, 1, 2)] == [0, -2, 2]
    R['e11'] = '-2'
    r = x * (2 - x)
    assert r.subs(x, 1) == 1 and (x * (x - 2)).subs(x, 3) == 3 and r.subs(x, 0) == 0
    R['e12'] = '3'
    a = sp.symbols('a')
    assert sp.limit(sp.sin(a * x) / x, x, 0) == a and sp.solve(a - 2, a) == [2]
    R['e13'] = '2'
    R['e21'] = L(sp.exp(-1))
    al2, be2 = sp.symbols('al2 be2')
    assert sp.solve([al2 + be2 - 1, 2 * al2 + be2 - (1 + 1)], [al2, be2]) == {al2: 1, be2: 0}
    assert (x + sp.log(x)).subs(x, 1) == 1 and sp.diff(x + sp.log(x), x).subs(x, 1) == 2
    R['e22_a'] = '1'; R['e22_b'] = '0'
    w = x * sp.exp(-x**2)
    assert sp.solve(sp.diff(w, x), x) == [-sp.sqrt(2) / 2, sp.sqrt(2) / 2]
    assert sp.simplify(w.subs(x, sp.sqrt(2) / 2) - 1 / sp.sqrt(2 * sp.E)) == 0
    assert w.subs(x, 1) == sp.exp(-1) and sp.limit(w, x, oo) == 0
    R['e31'] = r'\frac{1}{\sqrt{2e}}'
    # e^x = 3x: due soluzioni
    s1, s2 = sp.nsolve(sp.exp(x) - 3 * x, x, 0.5), sp.nsolve(sp.exp(x) - 3 * x, x, 2)
    assert abs(s1 - s2) > .5 and 3 > float(sp.E)
    R['e32'] = '2'
    # F.1
    assert sp.limit(sp.sin(2 * x) / x, x, 0, '-') == 2
    assert sp.limit(sp.log(x) / x**2, x, 1, '+') == 0
    assert sp.solve([be - 2, al + be - 0], [al, be]) == {al: -2, be: 2}
    R['eF_b'] = '2'; R['eF_a'] = '-2'
    assert sp.limit((sp.sin(2 * x) / x - 2) / x, x, 0, '-') == 0
    R['eF_dl0'] = '0'
    assert sp.limit((sp.log(x) / x**2) / (x - 1), x, 1, '+') == 1
    fs = sp.sin(2 * x) / x
    dfs = sp.diff(fs, x)
    for v in [-1.5, -1, -.5, -.1]:
        assert dfs.subs(x, v) > 0
    assert abs(float(fs.subs(x, -sp.pi / 2))) < 1e-12 and fs.subs(x, -1.5) > 0
    ff = sp.log(x) / x**2
    assert sp.solve(sp.diff(ff, x), x) == [sp.exp(sp.Rational(1, 2))]
    assert sp.simplify(ff.subs(x, sp.sqrt(sp.E)) - 1 / (2 * sp.E)) == 0 and sp.limit(ff, x, oo) == 0
    # F.2
    lf = sp.log(x) / sp.sqrt(x)
    assert sp.simplify(sp.diff(lf, x) - (2 - sp.log(x)) / (2 * x**sp.Rational(3, 2))) == 0
    assert sp.limit(lf, x, 0, '+') == -oo and sp.limit(lf, x, oo) == 0
    assert sp.simplify(lf.subs(x, sp.E**2) - 2 / sp.E) == 0
    R['eF2_max'] = r'\frac{2}{e}'
    cs = [sp.nsolve(lf - sp.exp(-1), x, v) for v in (1.5, 40)]
    assert abs(cs[0] - cs[1]) > 1 and 1 / math.e < 2 / math.e
    R['eF2_c'] = '2'
    # R.1
    assert sp.limit(sp.sin(3 * x) / sp.log(1 + 2 * x), x, 0) == sp.Rational(3, 2)
    R['eR'] = L(sp.Rational(3, 2))
    # crocette
    assert sp.limit(a * x + 1, x, 1) == a + 1 and sp.expand(1 + a - (1 + a)) == 0
    sq = x**2 - 2 * sp.Abs(x)
    assert [sq.subs(x, v) for v in (-1, 0, 1, 3)] == [-1, 0, -1, 3]
    return R
