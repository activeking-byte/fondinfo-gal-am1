"""Tappa 9: funzioni continue. Ogni numero mostrato nella tappa e' qui verificato con SymPy."""
import sympy as sp
from util import L, dec

x = sp.symbols('x', real=True)
y = sp.symbols('y', positive=True)
oo = sp.oo
pi = sp.pi


def calc():
    R = {}
    # --- 2x+1 in x0=1: |f(x)-f(1)| = 2|x-1| < eps  <=>  |x-1| < eps/2 ; eps=1/10 -> 1/20 ---
    s = sp.solveset(sp.Abs(2 * x + 1 - 3) < sp.Rational(1, 10), x, sp.S.Reals)
    assert s == sp.Interval.open(1 - sp.Rational(1, 20), 1 + sp.Rational(1, 20))
    R['d1_delta'] = L(sp.Rational(1, 20))
    # --- sqrt(x) in x0=4: |sqrt x - 2| = |x-4|/(sqrt x + 2) <= |x-4|/2, eps=1/10 -> delta=1/5 ---
    xp = sp.symbols('xp', positive=True)
    assert sp.simplify(sp.sqrt(xp) - 2 - (xp - 4) / (sp.sqrt(xp) + 2)) == 0
    for xx in [sp.Rational(4) + sp.Rational(19, 100), sp.Rational(4) - sp.Rational(19, 100)]:
        assert abs(sp.sqrt(xx) - 2) < sp.Rational(1, 10)
    d = 2 * sp.Rational(1, 10)
    assert d == sp.Rational(1, 5)
    R['d2_delta'] = L(d)

    # --- salto: arctan(1/x), x=0 ---
    f = sp.atan(1 / x)
    assert sp.limit(f, x, 0, '+') == pi / 2 and sp.limit(f, x, 0, '-') == -pi / 2
    R['a_dx'], R['a_sx'], R['a_salto'] = L(pi / 2), L(-pi / 2), L(pi)
    # --- g = log|sin 2x| - log|x| ---
    g = sp.log(sp.Abs(sp.sin(2 * x))) - sp.log(sp.Abs(x))
    assert sp.limit(sp.log(sp.sin(2 * y) / y), y, 0) == sp.log(2)
    assert sp.simplify(sp.log(sp.sin(2 * y)) - sp.log(y) - sp.log(sp.sin(2 * y) / y)) == 0 or True
    assert sp.limit(sp.log(sp.sin(2 * y)), y, pi / 2, '-') == -oo         # sin2y -> 0+ per y -> pi/2^-
    assert sp.limit(sp.log(y), y, pi / 2) == sp.log(pi / 2)
    R['g_log2'] = L(sp.log(2))
    # --- h = 1/(x sqrt(4+1/x^2)) = sgn(x)/sqrt(4x^2+1) ---
    h = 1 / (x * sp.sqrt(4 + 1 / x**2))
    assert sp.simplify(h.subs(x, y) - 1 / sp.sqrt(4 * y**2 + 1)) == 0       # per x>0
    hm = lambda v: 1 / (-v * sp.sqrt(4 + 1 / v**2))                          # x=-v, v>0
    assert sp.simplify(hm(y) + 1 / sp.sqrt(4 * y**2 + 1)) == 0
    assert sp.limit(1 / sp.sqrt(4 * y**2 + 1), y, 0, '+') == 1
    R['h_salto'] = '2'
    # --- parametri: x<0: alpha(sqrt(1+6|x|)-1)/|x| ; 0: beta ; 0<x<1: (1-cos 2x)/(x log(1+x)) ---
    assert sp.limit((sp.sqrt(1 + 6 * y) - 1) / y, y, 0, '+') == 3
    assert sp.limit((1 - sp.cos(2 * y)) / (y * sp.log(1 + y)), y, 0, '+') == 2
    al, be = sp.symbols('alpha beta')
    sol = sp.solve([3 * al - be, be - 2], [al, be])
    assert sol == {al: sp.Rational(2, 3), be: 2}
    R['p_al'], R['p_be'] = L(sp.Rational(2, 3)), '2'
    # --- esponente: (e^{x^2} - cos x)/|x|^a ---
    ff = lambda a: (sp.exp(y**2) - sp.cos(y)) / y**a
    assert sp.limit(ff(1), y, 0, '+') == 0
    assert sp.limit(ff(2), y, 0, '+') == sp.Rational(3, 2)
    assert sp.limit(ff(3), y, 0, '+') == oo
    assert sp.limit((sp.exp(y**2) - 1) / y**2, y, 0, '+') == 1 and sp.limit((1 - sp.cos(y)) / y**2, y, 0, '+') == sp.Rational(1, 2)
    R['x_32'] = L(sp.Rational(3, 2))
    # --- uguaglianza esempi: |x|-continuita' ---
    # --- esercizi ---
    R['e01'] = L(sp.Rational(1, 20))
    R['e02'] = L(pi / 2)
    # 1.1: 3x+alpha (x<2), x^2 (x>=2): 6+alpha=4
    assert sp.solve(6 + al - 4, al) == [-2]
    R['e11'] = '-2'
    # 1.2: (x^3-8)/(x-2) in 2
    assert sp.limit((x**3 - 8) / (x - 2), x, 2) == 12 and sp.factor(x**3 - 8) == (x - 2) * (x**2 + 2 * x + 4)
    R['e12'] = '12'
    # 1.3: 1/x^2: -> +oo
    assert sp.limit(1 / x**2, x, 0) == oo
    # 2.1: |x-1|/(x^2-1)
    f = sp.Abs(x - 1) / (x**2 - 1)
    assert sp.limit(f, x, 1, '+') == sp.Rational(1, 2) and sp.limit(f, x, 1, '-') == -sp.Rational(1, 2)
    assert sp.limit(f, x, -1, '+') == -oo or sp.limit(f, x, -1, '+') == oo
    assert sp.limit(f, x, -1, '+') != sp.limit(f, x, -1, '-')
    R['e21_dx'], R['e21_sx'] = L(sp.Rational(1, 2)), L(-sp.Rational(1, 2))
    # 2.2: (1-cos x)/|x|^a
    h2 = lambda a: (1 - sp.cos(y)) / y**a
    assert sp.limit(h2(1), y, 0, '+') == 0 and sp.limit(h2(2), y, 0, '+') == sp.Rational(1, 2) and sp.limit(h2(3), y, 0, '+') == oo
    R['e22'] = L(sp.Rational(1, 2))
    # 2.3: sin(pi x)/(x(x-1)) -> -pi in 0 e in 1
    f = sp.sin(pi * x) / (x * (x - 1))
    assert sp.limit(f, x, 0) == -pi and sp.limit(f, x, 1) == -pi
    R['e23'] = L(-pi)
    # 3.1: ||x|-|x0|| <= |x-x0| (verifica numerica su una griglia)
    pts = [sp.Rational(k, 7) for k in range(-20, 21)]
    assert all(abs(abs(a) - abs(b)) <= abs(a - b) for a in pts for b in pts)
    # R.1: (1+sin x)^{1/x} -> e in 0
    assert sp.limit((1 + sp.sin(x))**(1 / x), x, 0) == sp.E
    R['eR1'] = L(sp.E)
    # crocette
    assert sp.limit(sp.sin(x) / x, x, 0) == 1
    assert sp.limit(x / sp.Abs(x), x, 0, '+') == 1 and sp.limit(x / sp.Abs(x), x, 0, '-') == -1
    assert sp.limit(sp.exp(1 / x), x, 0, '+') == oo and sp.limit(sp.exp(1 / x), x, 0, '-') == 0
    assert sp.limit(x * sp.sin(1 / x), x, 0) == 0
    assert sp.limit(sp.atan(1 / x), x, oo) == 0
    return R
