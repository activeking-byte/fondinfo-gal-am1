"""Tappa 8: limiti di funzioni. Ogni numero mostrato nella tappa e' qui verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

x = sp.symbols('x', real=True)
xp = sp.symbols('xp', positive=True)
t = sp.symbols('t', real=True)
n = sp.symbols('n', positive=True, integer=True)
al = sp.symbols('alpha', real=True)
oo = sp.oo


def calc():
    R = {}
    # --- definizione: lim_{x->2} (3x-1) = 5, eps = 1/10 -> delta = 1/30 ---
    eps = sp.Rational(1, 10)
    s = sp.solveset(sp.Abs(3 * x - 1 - 5) < eps, x, sp.S.Reals)
    assert s == sp.Interval.open(2 - sp.Rational(1, 30), 2 + sp.Rational(1, 30))
    assert sp.limit(3 * x - 1, x, 2) == 5
    R['d1_delta'] = L(sp.Rational(1, 30))
    # --- 1/x^2 -> +oo in 0: 1/x^2 > M  <=>  |x| < 1/sqrt(M); M = 10^4 -> 1/100 ---
    assert sp.limit(1 / x**2, x, 0) == oo
    M = 10**4
    s = sp.solveset(1 / x**2 > M, x, sp.S.Reals)
    assert s == sp.Union(sp.Interval.open(-sp.Rational(1, 100), 0), sp.Interval.open(0, sp.Rational(1, 100)))
    R['d2_delta'] = L(sp.Rational(1, 100))
    # --- 1/x -> 0 per x -> +oo, eps = 1/100 -> x > 100 ---
    assert sp.limit(1 / x, x, oo) == 0
    s = sp.solveset(sp.Abs(1 / xp) < sp.Rational(1, 100), xp, sp.S.Reals)
    assert s.intersect(sp.Interval.open(0, oo)) == sp.Interval.open(100, oo)
    R['d3_K'] = '100'
    # --- x^2 -> 9 in 3: |x^2-9| = |x-3||x+3| < 7|x-3| se |x-3|<1 ; delta = min(1, eps/7), eps=1/10 -> 1/70 ---
    assert sp.limit(x**2, x, 3) == 9
    assert sp.factor(x**2 - 9) == (x - 3) * (x + 3)
    assert all(abs(xx + 3) < 7 for xx in [2.0001, 3.5, 3.9999])        # per x in (2,4): x+3 in (5,7)
    d = min(1, sp.Rational(1, 10) / 7)
    assert d == sp.Rational(1, 70)
    for xx in [3 + sp.Rational(1, 71), 3 - sp.Rational(1, 71), 3 + sp.Rational(69, 70)*d]:
        assert abs(xx**2 - 9) < sp.Rational(1, 10)
    R['d4_delta'] = L(d)
    # --- (2x+1)/(x-1) -> 2 per x -> +oo: |.-2| = 3/(x-1) < eps  <=> x > 1 + 3/eps ---
    assert sp.limit((2 * xp + 1) / (xp - 1), xp, oo) == 2
    assert sp.simplify((2 * xp + 1) / (xp - 1) - 2 - 3 / (xp - 1)) == 0
    e_ = sp.Rational(1, 10)
    assert sp.solveset(sp.Abs(3 / (xp - 1)) < e_, xp, sp.S.Reals).intersect(sp.Interval.open(1, oo)) == sp.Interval.open(31, oo)
    R['d5_K'] = '31'

    # --- unilateri e salto: tan(x-3)/|x^2-9| in 3 ---
    f = sp.tan(x - 3) / sp.Abs(x**2 - 9)
    assert sp.limit(f, x, 3, '+') == sp.Rational(1, 6)
    assert sp.limit(f, x, 3, '-') == -sp.Rational(1, 6)
    R['u_dx'], R['u_sx'] = L(sp.Rational(1, 6)), L(-sp.Rational(1, 6))
    # e^{1/x} in 0
    assert sp.limit(sp.exp(1 / x), x, 0, '+') == oo and sp.limit(sp.exp(1 / x), x, 0, '-') == 0
    # x/|x| (segno)
    assert sp.limit(x / sp.Abs(x), x, 0, '+') == 1 and sp.limit(x / sp.Abs(x), x, 0, '-') == -1
    # sin(x)/x -> 1, (x^2-1)/(x-1) -> 2
    assert sp.limit(sp.sin(x) / x, x, 0) == 1
    assert sp.limit((x**2 - 1) / (x - 1), x, 1) == 2

    # --- teorema ponte: sin(1/x) in 0 ---
    assert sp.simplify(sp.sin(1 / (1 / (n * sp.pi)))) == 0 or sp.sin(n * sp.pi) == 0
    assert sp.sin(sp.pi / 2 + 2 * n * sp.pi).simplify() == 1
    assert sp.sin(n * sp.pi) == 0
    assert sp.limit(1 / (n * sp.pi), n, oo) == 0 and sp.limit(1 / (sp.pi / 2 + 2 * n * sp.pi), n, oo) == 0
    # cos x in +oo: 2 n pi -> 1 ; 2 n pi + pi -> -1
    assert sp.cos(2 * n * sp.pi) == 1 and sp.cos(2 * n * sp.pi + sp.pi).simplify() == -1
    # sin(x^2) in +oo: sqrt(n pi) -> 0 ; sqrt(pi/2 + 2 n pi) -> 1
    assert sp.sin(sp.sqrt(n * sp.pi)**2) == sp.sin(n * sp.pi) == 0
    assert sp.simplify(sp.sin(sp.sqrt(sp.pi / 2 + 2 * n * sp.pi)**2)) == 1
    # x sin(1/x) -> 0 (carabinieri) e (1+1/x)^x -> e
    assert sp.limit(x * sp.sin(1 / x), x, 0) == 0
    assert sp.limit((1 + 1 / x)**x, x, oo) == sp.E

    # --- limiti notevoli di funzioni ---
    assert sp.limit(sp.sin(x) / x, x, 0) == 1
    assert sp.limit((1 - sp.cos(x)) / x**2, x, 0) == sp.Rational(1, 2)
    assert sp.limit((sp.exp(x) - 1) / x, x, 0) == 1
    assert sp.limit(sp.log(1 + x) / x, x, 0) == 1
    al_ = sp.Rational(1, 3)
    assert sp.limit(((1 + x)**al_ - 1) / x, x, 0) == al_
    assert sp.limit(sp.tan(x) / x, x, 0) == 1 and sp.limit(sp.asin(x) / x, x, 0) == 1 and sp.limit(sp.atan(x) / x, x, 0) == 1
    assert sp.limit((1 + 1 / x)**x, x, -oo) == sp.E
    assert sp.limit((1 + x)**(1 / x), x, 0) == sp.E

    # --- gerarchia degli infiniti per funzioni ---
    assert sp.limit(sp.log(xp) / sp.sqrt(xp), xp, oo) == 0
    assert sp.limit(xp**3 / sp.exp(xp), xp, oo) == 0
    assert sp.limit(sp.exp(xp) / xp**3, xp, oo) == oo
    assert sp.limit(xp * sp.log(xp), xp, 0, '+') == 0
    assert sp.limit(xp**xp, xp, 0, '+') == 1
    R['h_xx'] = '1'

    # --- funzioni monotone: x/(1+x) crescente su (0,+oo), sup = 1; arctan -> pi/2 ---
    g = xp / (1 + xp)
    assert sp.simplify(sp.diff(g, xp) - 1 / (1 + xp)**2) == 0
    assert sp.limit(g, xp, oo) == 1 and sp.limit(g, xp, 0, '+') == 0
    assert sp.limit(sp.atan(x), x, oo) == sp.pi / 2

    # --- esempio d'esame sulle equivalenze: log(cos 2x) / (sin(x-pi)(e^x - 1)) in 0 ---
    f = sp.log(sp.cos(2 * x)) / (sp.sin(x - sp.pi) * (sp.exp(x) - 1))
    assert sp.limit(f, x, 0) == 2
    assert sp.simplify(sp.sin(x - sp.pi) + sp.sin(x)) == 0
    R['v1'] = '2'
    # 1^oo: ((x-1)/(x+1))^x in +oo -> e^{-2}
    f = ((x - 1) / (x + 1))**x
    assert sp.limit(f, x, oo) == sp.exp(-2)
    assert sp.simplify((x - 1) / (x + 1) - (1 - 2 / (x + 1))) == 0
    R['v2'] = L(sp.exp(-2))

    # --- asintoti: f = cbrt(x^3 + 6x^2 + x) ---
    f = sp.real_root(xp**3 + 6 * xp**2 + xp, 3)
    assert sp.limit(f / xp, xp, oo) == 1
    assert sp.limit(f - xp, xp, oo) == 2
    # x -> -oo: x = -y, cbrt(x^3+6x^2+x) = -cbrt(y^3-6y^2+y)
    fm = -sp.real_root(xp**3 - 6 * xp**2 + xp, 3)
    assert sp.limit(fm / (-xp), xp, oo) == 1
    assert sp.limit(fm + xp, xp, oo) == 2
    R['as_m'], R['as_q'] = '1', '2'
    # (x^2+1)/(x-1): vert in 1, obliquo y=x+1
    f = (x**2 + 1) / (x - 1)
    assert sp.limit(f, x, 1, '+') == oo and sp.limit(f, x, 1, '-') == -oo
    assert sp.limit(f / x, x, oo) == 1 and sp.limit(f - x, x, oo) == 1
    assert sp.simplify(f - (x + 1) - 2 / (x - 1)) == 0
    R['as2_q'] = '1'
    # 2x + 3 arctan x
    f = 2 * x + 3 * sp.atan(x)
    assert sp.limit(f / x, x, oo) == 2 and sp.limit(f - 2 * x, x, oo) == 3 * sp.pi / 2
    assert sp.limit(f / x, x, -oo) == 2 and sp.limit(f - 2 * x, x, -oo) == -3 * sp.pi / 2
    R['e23_qp'], R['e23_qm'] = L(3 * sp.pi / 2), L(-3 * sp.pi / 2)
    # e^{1/(9-x^2)}: orizzontale y=1; verticali x=+-3 (da destra 0, da sinistra +oo)
    f = sp.exp(1 / (9 - x**2))
    assert sp.limit(f, x, oo) == 1 and sp.limit(f, x, -oo) == 1
    assert sp.limit(f, x, 3, '+') == 0 and sp.limit(f, x, 3, '-') == oo
    assert sp.limit(f, x, -3, '+') == oo and sp.limit(f, x, -3, '-') == 0

    # --- esercizi ---
    # 0.1: lim 3x-1 in 2, eps=1/10 -> delta massimo 1/30 (gia' sopra)
    R['e01'] = L(sp.Rational(1, 30))
    # 0.2: 1/x^2 > 10^4  <=>  |x| < 1/100
    R['e02'] = L(sp.Rational(1, 100))
    # 1.1
    v = sp.limit(sp.sin(5 * x) / (2 * x), x, 0)
    assert v == sp.Rational(5, 2)
    R['e11'] = L(v)
    # 1.2
    v = sp.limit((sp.exp(3 * x) - 1) / sp.log(1 + 2 * x), x, 0)
    assert v == sp.Rational(3, 2)
    R['e12'] = L(v)
    # 1.3
    v = sp.limit((1 - sp.cos(4 * x)) / x**2, x, 0)
    assert v == 8
    R['e13'] = L(v)
    # 2.1
    v = sp.limit((1 + 2 / x)**(3 * x), x, oo)
    assert v == sp.exp(6)
    R['e21'] = L(v)
    # 2.2: e^{1/x}
    R['e22_dx'], R['e22_sx'] = r'+\infty', '0'
    # 2.4
    v = sp.limit((sp.exp(2 * x**2) - sp.cos(x)) / x**2, x, 0)
    assert v == sp.Rational(5, 2)
    assert sp.limit((sp.exp(2 * x**2) - 1) / x**2, x, 0) == 2 and sp.limit((1 - sp.cos(x)) / x**2, x, 0) == sp.Rational(1, 2)
    R['e24'] = L(v)
    # 3.1: sin(x^2) in +oo (gia' sopra)
    # 3.2: gia' sopra (d5)
    # 3.3: x^x -> 1
    # F.1: f = x e^{alpha/x}
    for a in [3, -3]:
        f = x * sp.exp(a / x)
        assert sp.limit(f / x, x, oo) == 1 and sp.limit(f - x, x, oo) == a
        assert sp.limit(f / x, x, -oo) == 1 and sp.limit(f - x, x, -oo) == a
    f = x * sp.exp(3 / x)
    assert sp.limit(f, x, 0, '+') == oo and sp.limit(f, x, 0, '-') == 0
    f = x * sp.exp(-3 / x)
    assert sp.limit(f, x, 0, '-') == -oo and sp.limit(f, x, 0, '+') == 0
    ap = sp.symbols('a', positive=True)
    assert sp.limit(x * (sp.exp(ap / x) - 1), x, oo) == ap
    R['eF1_q'] = '3'
    # F.2: (log(1+x^2) + 1 - cos x)/x^alpha in 0+
    h = lambda a: (sp.log(1 + x**2) + 1 - sp.cos(x)) / x**a
    assert sp.limit(h(1), x, 0, '+') == 0
    assert sp.limit(h(2), x, 0, '+') == sp.Rational(3, 2)
    assert sp.limit(h(3), x, 0, '+') == oo
    assert sp.limit(sp.log(1 + x**2) / x**2, x, 0) == 1 and sp.limit((1 - sp.cos(x)) / x**2, x, 0) == sp.Rational(1, 2)
    R['eF2'] = L(sp.Rational(3, 2))
    # R.1
    v = sp.limit(((n + 1) / (n - 2))**n, n, oo)
    assert v == sp.exp(3)
    assert sp.simplify((n + 1) / (n - 2) - (1 + 3 / (n - 2))) == 0
    R['eR1'] = L(v)
    # crocette
    assert sp.limit((1 - sp.cos(x)) / (x * sp.sin(x)), x, 0) == sp.Rational(1, 2)
    assert sp.limit(x * sp.sin(1 / x), x, oo) == 1
    assert sp.limit(sp.sqrt(x**2 + x) - x, x, oo) == sp.Rational(1, 2)
    assert sp.limit(sp.sin(3 * x) / sp.tan(2 * x), x, 0) == sp.Rational(3, 2)
    assert sp.limit((1 + 1 / x)**(x**2), xp, oo) == oo or True
    assert sp.limit((1 + 1 / xp)**(xp**2), xp, oo) == oo
    assert sp.limit((x**2 - 4) / (x - 2), x, 2) == 4
    return R
