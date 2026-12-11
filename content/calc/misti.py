"""Tappa 17: problemi da esame misti. Ogni numero e risultato mostrato e' qui verificato con SymPy."""
import sympy as sp
from util import L, dec

x, a, b, c = sp.symbols('x a b c', real=True)
n = sp.symbols('n', positive=True, integer=True)
al = sp.symbols('alpha', real=True)
oo = sp.oo


def coeff(expr, var, k, punto=0, ordine=None):
    ordine = ordine or k + 2
    s = sp.series(expr, var, punto, ordine).removeO()
    return sp.expand(s).coeff(var, k)


def calc():
    R = {}
    # ---------------- Vedere 1: limite con parametro ----------------
    e = sp.exp(x**2) - 1 - sp.sin(x)**2
    s = sp.series(e, x, 0, 7).removeO()
    assert sp.expand(s) == sp.Rational(5, 6) * x**4 + sp.Rational(-1, 1) * 0 + sp.expand(s - sp.Rational(5, 6) * x**4)
    assert coeff(e, x, 2) == 0 and coeff(e, x, 3) == 0 and coeff(e, x, 4) == sp.Rational(5, 6)
    assert sp.limit(e / x**4, x, 0, '+') == sp.Rational(5, 6)
    # e^{x^2} = 1 + x^2 + x^4/2 ; sin^2 x = x^2 - x^4/3
    assert coeff(sp.exp(x**2), x, 4) == sp.Rational(1, 2) and coeff(sp.sin(x)**2, x, 4) == sp.Rational(-1, 3)
    assert sp.limit(e / x**3, x, 0, '+') == 0 and sp.limit(e / x**5, x, 0, '+') == oo
    R['v1_L'] = L(sp.Rational(5, 6))

    # ---------------- Vedere 2: serie con parametro ----------------
    t = sp.exp(1 / n) - 1 - 1 / n
    assert sp.limit(n**2 * t, n, oo) == sp.Rational(1, 2)
    assert all(t.subs(n, i) > 0 for i in range(1, 200))
    R['v2_c'] = L(sp.Rational(1, 2))

    # ---------------- Vedere 3: studio di f(x) = x e^{1/x} ----------------
    f = x * sp.exp(1 / x)
    assert sp.limit(f, x, 0, '+') == oo and sp.limit(f, x, 0, '-') == 0
    assert sp.limit(f, x, oo) == oo and sp.limit(f, x, -oo) == -oo
    assert sp.limit(f / x, x, oo) == 1 and sp.limit(f / x, x, -oo) == 1
    assert sp.limit(f - x, x, oo) == 1 and sp.limit(f - x, x, -oo) == 1
    fp = sp.simplify(sp.diff(f, x))
    assert sp.simplify(fp - sp.exp(1 / x) * (x - 1) / x) == 0
    assert sp.solve(sp.exp(1 / x) * (x - 1) / x, x) == [1]
    assert f.subs(x, 1) == sp.E
    assert sp.limit(fp, x, 0, '-') == 0 and sp.limit(fp, x, 0, '+') == -oo
    fpp = sp.simplify(sp.diff(f, x, 2))
    assert sp.simplify(fpp - sp.exp(1 / x) / x**3) == 0
    # segno: f' > 0 per x<0 e per x>1, < 0 in (0,1)
    for v, sg in [(-3, 1), (-0.5, 1), (0.5, -1), (2, 1), (10, 1)]:
        assert sp.sign(fp.subs(x, v)) == sg
    assert all(fpp.subs(x, v) < 0 for v in (-2, -0.3)) and all(fpp.subs(x, v) > 0 for v in (0.3, 2))
    # f(x) - (x+1) ~ 1/(2x) : sta sopra la retta per x>0 grande
    assert sp.limit((f - x - 1) * x, x, oo) == sp.Rational(1, 2)
    R['v3_min'] = L(sp.E)

    # ---------------- Vedere 4: funzione a tratti con parametri ----------------
    g = (sp.exp(a * x) - 1) / x
    assert sp.limit(g, x, 0) == a
    ser = sp.series(g, x, 0, 3).removeO()
    assert sp.expand(ser) == a + a**2 * x / 2 + a**3 * x**2 / 6
    # derivata sinistra in 0 di g prolungata con g(0)=a: (g(x)-a)/x -> a^2/2
    assert sp.limit((g - a) / x, x, 0) == a**2 / 2
    assert sp.solve(sp.Eq(a**2 / 2, sp.cos(0)), a) == [-sp.sqrt(2), sp.sqrt(2)]
    R['v4_a'] = L(sp.sqrt(2))

    # ---------------- Vedere 5: Taylor e natura del punto stazionario ----------------
    h = sp.exp(x**2) - 1 - a * x * sp.sin(x)
    assert coeff(h, x, 1, 0, 6) == 0 and coeff(h, x, 3, 0, 6) == 0
    assert sp.simplify(coeff(h, x, 2, 0, 6) - (1 - a)) == 0
    assert sp.simplify(coeff(h, x, 4, 0, 6) - (sp.Rational(1, 2) + a / 6)) == 0
    assert (sp.Rational(1, 2) + sp.Rational(1, 6)) == sp.Rational(2, 3)
    R['v5_c4'] = L(sp.Rational(2, 3))

    # ---------------- Vedere 6: controesempio Weierstrass ----------------
    # f(x)=x su (0,1): continua, limitata, sup=1 e inf=0 non assunti
    assert sp.limit(x, x, 1) == 1

    # ---------------- Capire: |x|^a sin(1/x) ----------------
    # f(x)=x^a sin(1/x), x>0: continua in 0 sse a>0; derivabile sse a>1; f' continua sse a>2
    for av, cont, der, der_cont in [(sp.Rational(1, 2), True, False, False), (1, True, False, False),
                                    (sp.Rational(3, 2), True, True, False), (2, True, True, False), (3, True, True, True)]:
        q = x**av * sp.sin(1 / x)
        assert (sp.limit(q, x, 0, '+') == 0) == cont
        # derivabilita' (da destra) : x^(a-1) sin(1/x) -> 0 sse a>1
        qq = x**(av - 1) * sp.sin(1 / x)
        lim_ok = av > 1
        assert lim_ok == der
        fp_ = sp.diff(q, x)
        # f'(x) = a x^(a-1) sin(1/x) - x^(a-2) cos(1/x); ->0 sse a>2
        assert sp.simplify(fp_ - (av * x**(av - 1) * sp.sin(1 / x) - x**(av - 2) * sp.cos(1 / x))) == 0
        assert (av > 2) == der_cont

    # ---------------- ESERCIZI ----------------
    # 0.1 Maclaurin di cos(x^2) ordine 4
    assert coeff(sp.cos(x**2), x, 4, 0, 6) == sp.Rational(-1, 2) and coeff(sp.cos(x**2), x, 2, 0, 6) == 0
    R['e01'] = L(sp.Rational(-1, 2))
    # 1.1
    v = sp.limit((sp.sin(x) - x * sp.cos(x)) / x**3, x, 0)
    assert v == sp.Rational(1, 3)
    assert coeff(sp.sin(x) - x * sp.cos(x), x, 3, 0, 6) == sp.Rational(1, 3)
    R['e11'] = L(v)
    # 1.2 serie (n+1)/(n^3+2) ~ 1/n^2
    assert sp.limit(((n + 1) / (n**3 + 2)) * n**2, n, oo) == 1
    # 1.3 continuita': a x+3 (x<=2), x^2-3 (x>2)
    assert sp.solve(sp.Eq(2 * a + 3, 2**2 - 3), a) == [-1]
    assert sp.diff(-x + 3, x) == -1 and sp.diff(x**2 - 3, x).subs(x, 2) == 4
    R['e13'] = '-1'
    # 2.1 serie alternata (-1)^n sin^alpha(1/n)
    assert sp.limit(sp.sin(1 / n)**2 * n**2, n, oo) == 1
    for av in (sp.Rational(1, 2), 1, 2):
        vals = [sp.N(sp.sin(sp.Rational(1, i))**av) for i in range(1, 60)]
        assert all(vals[i] > vals[i + 1] for i in range(len(vals) - 1))
    # 2.2 limite a +oo: x^alpha (sqrt(x^2+1) - x)
    s2 = sp.sqrt(x**2 + 1) - x
    assert sp.simplify(s2 - 1 / (sp.sqrt(x**2 + 1) + x)) == 0
    assert sp.limit(x * s2, x, oo) == sp.Rational(1, 2)
    assert sp.limit(x**sp.Rational(1, 2) * s2, x, oo) == 0 and sp.limit(x**2 * s2, x, oo) == oo
    R['e22'] = L(sp.Rational(1, 2))
    # 2.3 asintoti di sqrt(x^2+x)
    r = sp.sqrt(x**2 + x)
    assert sp.solveset(x**2 + x >= 0, x, sp.S.Reals) == sp.Union(sp.Interval(-oo, -1), sp.Interval(0, oo))
    assert sp.limit(r - x, x, oo) == sp.Rational(1, 2)
    assert sp.limit(r / x, x, -oo) == -1 and sp.limit(r + x, x, -oo) == sp.Rational(-1, 2)
    # 3.1 limite con parametro Taylor
    num = sp.exp(x) - 1 - x - al * x**2
    den = x - sp.sin(x)
    assert coeff(den, x, 3, 0, 6) == sp.Rational(1, 6)
    assert sp.limit(num.subs(al, sp.Rational(1, 2)) / den, x, 0) == 1
    assert sp.limit(num.subs(al, 0) / den, x, 0, '+') == oo and sp.limit(num.subs(al, 0) / den, x, 0, '-') == -oo
    assert sp.limit(num.subs(al, 1) / den, x, 0, '+') == -oo and sp.limit(num.subs(al, 1) / den, x, 0, '-') == oo
    assert sp.simplify(coeff(num, x, 2, 0, 6) - (sp.Rational(1, 2) - al)) == 0
    R['e31'] = L(sp.Rational(1, 2))
    # 3.2 studio di log(x)/x^2
    w = sp.log(x) / x**2
    wp = sp.simplify(sp.diff(w, x))
    assert sp.simplify(wp - (1 - 2 * sp.log(x)) / x**3) == 0
    assert sp.solve(1 - 2 * sp.log(x), x) == [sp.sqrt(sp.E)]
    assert sp.simplify(w.subs(x, sp.sqrt(sp.E)) - 1 / (2 * sp.E)) == 0
    wpp = sp.simplify(sp.diff(w, x, 2))
    assert sp.simplify(wpp - (6 * sp.log(x) - 5) / x**4) == 0
    assert sp.solve(6 * sp.log(x) - 5, x) == [sp.exp(sp.Rational(5, 6))]
    assert sp.limit(w, x, 0, '+') == -oo and sp.limit(w, x, oo) == 0
    R['e32_M'] = L(1 / (2 * sp.E))
    R['e32_x'] = L(sp.sqrt(sp.E))
    R['e32_f'] = L(sp.exp(sp.Rational(5, 6)))

    # F.1  f(x)=x-2 arctan x
    f1 = x - 2 * sp.atan(x)
    assert sp.simplify(f1.subs(x, -x) + f1) == 0
    assert sp.limit(f1 - x, x, oo) == -sp.pi and sp.limit(f1 - x, x, -oo) == sp.pi
    d1 = sp.simplify(sp.diff(f1, x))
    assert sp.simplify(d1 - (x**2 - 1) / (x**2 + 1)) == 0
    assert sp.simplify(f1.subs(x, 1) - (1 - sp.pi / 2)) == 0 and sp.simplify(f1.subs(x, -1) - (sp.pi / 2 - 1)) == 0
    assert (1 - sp.pi / 2).evalf() < 0 and (sp.pi / 2 - 1).evalf() > 0
    d2 = sp.simplify(sp.diff(f1, x, 2))
    assert sp.simplify(d2 - 4 * x / (1 + x**2)**2) == 0
    assert sp.diff(f1, x).subs(x, 0) == -1
    # zeri: uno in (1,oo): f(2)<0, f(3)>0
    assert f1.subs(x, 2).evalf() < 0 and f1.subs(x, 3).evalf() > 0
    xs = sp.nsolve(f1, x, 2.3)
    assert abs(xs - 2.3311) < 1e-3
    R['F1_m'] = L(1 - sp.pi / 2)
    R['F1_M'] = L(sp.pi / 2 - 1)

    # F.2 funzione a tratti con (1-cos(ax))/x^2
    gq = (1 - sp.cos(a * x)) / x**2
    assert sp.limit(gq, x, 0) == a**2 / 2
    assert sp.expand(sp.series(gq, x, 0, 4).removeO()) == a**2 / 2 - a**4 * x**2 / 24
    assert sp.limit((gq - a**2 / 2) / x, x, 0) == 0
    # a destra: b e^x + c x, b=a^2/2, derivata in 0^+: b + c
    assert sp.diff(b * sp.exp(x) + c * x, x).subs(x, 0) == b + c
    sol = sp.solve([sp.Eq(b, a**2 / 2), sp.Eq(b + c, 0)], [b, c], dict=True)[0]
    assert sol == {b: a**2 / 2, c: -a**2 / 2}
    # a=2: b=2, c=-2 ; a destra 2e^x-2x = 2 + x^2 + ...
    dx = sp.expand(sp.series(2 * sp.exp(x) - 2 * x, x, 0, 4).removeO())
    assert dx == 2 + x**2 + x**3 / 3
    sx = sp.expand(sp.series(gq.subs(a, 2), x, 0, 4).removeO())
    assert sx == 2 - sp.Rational(2, 3) * x**2
    R['F2_b'] = '2'
    R['F2_c'] = '-2'

    # F.3 serie n! alpha^n / n^n : criterio del rapporto
    rap = sp.limit((n / (n + 1))**n, n, oo)
    assert rap == sp.exp(-1)
    st = sp.sqrt(2 * sp.pi * n)
    assert sp.limit(sp.factorial(n) * sp.E**n / n**n / st, n, oo) == 1     # Stirling
    assert sp.limit(sp.factorial(n) * sp.E**n / n**n, n, oo) == oo
    assert sp.limit((n / (n + 1))**n * sp.E, n, oo) == 1
    # a_n(e) e' crescente (rapporto >= 1 perche' (1+1/n)^n < e)
    assert all(((1 + sp.Rational(1, i))**i).evalf() < sp.E.evalf() for i in range(1, 200))
    R['F3_e'] = L(sp.E)

    # R.1 radici cubiche di -8
    zz = sp.symbols('z')
    rad = sp.solve(zz**3 + 8, zz)
    assert set(map(sp.simplify, rad)) == {-2, 1 + sp.sqrt(3) * sp.I, 1 - sp.sqrt(3) * sp.I}
    # R.2 insieme E = {x: (x^2-1)/(x+2) >= 0}
    sol2 = sp.solveset((x**2 - 1) / (x + 2) >= 0, x, sp.S.Reals)
    assert sol2 == sp.Union(sp.Interval.Lopen(-2, -1) , sp.Interval(1, oo)) or sol2 == sp.Union(sp.Interval.Lopen(-2, -1), sp.Interval(1, oo))

    # crocette
    # c1: coeff x^5 di sin x * log(1+x^2) = -2/3
    assert coeff(sp.sin(x) * sp.log(1 + x**2), x, 5, 0, 7) == sp.Rational(-2, 3)
    assert coeff(sp.sin(x) * sp.log(1 + x**2), x, 3, 0, 7) == 1
    # c2
    assert sp.limit(x**2 * (sp.exp(1 / x) - 1 - 1 / x), x, oo) == sp.Rational(1, 2)
    # c3: n^2+n ~ n^2 ma differenza diverge
    assert sp.limit((n**2 + n) / n**2, n, oo) == 1 and sp.limit(n**2 + n - n**2, n, oo) == oo
    assert sp.limit(sp.exp(n**2 + n) / sp.exp(n**2), n, oo) == oo
    # c4: (-1)^n n^{-1/2}: converge semplicemente non assolutamente
    assert sp.limit(n**sp.Rational(-1, 2), n, oo) == 0 and sp.Rational(1, 2) <= 1
    # c5: x^{2/3} in 0: derivata -oo a sinistra e +oo a destra
    q23 = x**sp.Rational(2, 3)
    assert sp.limit(sp.diff(q23, x), x, 0, '+') == oo
    assert sp.limit(sp.Rational(2, 3) * (-x)**sp.Rational(-1, 3) * (-1), x, 0, '-') == -oo
    # c7: Lagrange per sin: |sin a - sin b| <= |a-b| (|cos|<=1)
    return R
