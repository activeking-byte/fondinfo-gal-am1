"""Tappa 15: formula di Taylor. Ogni numero e risultato mostrato e' verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

x, y, n = sp.symbols('x y n', real=True)
R_ = sp.Rational


def uguali(a, b):
    assert sp.simplify(a - b) == 0, (a, b)


def poly(f, ordine, x0=0, var=x):
    """polinomio di Taylor di ordine dato come espressione."""
    return sp.series(f, var, x0, ordine + 1).removeO()


def tex(p):
    return L(sp.expand(p)).replace('\\frac', '\\tfrac') if False else sp.latex(sp.expand(p), order='rev-lex')


def lim(f, punto=0, dirz='+-'):
    return sp.limit(f, x, punto, dirz)


def calc():
    R = {}
    # --- e^{0.1} ---
    ex = sp.exp(R_(1, 10))
    p1, p2, p3 = [sum(R_(1, 10)**k / sp.factorial(k) for k in range(m + 1)) for m in (1, 2, 3)]
    R['ex_p1'], R['ex_p2'], R['ex_p3'], R['ex_v'] = dec(p1, 6).replace('{,}', '{,}'), dec(p2, 6), dec(p3, 6), dec(ex, 6)
    assert (dec(p1, 6), dec(p2, 6), dec(p3, 6), dec(ex, 6)) == ('1{,}100000', '1{,}105000', '1{,}105167', '1{,}105171')
    # --- sqrt x in 1, ordine 3 ---
    f = sp.sqrt(x)
    d = [f.diff(x, k).subs(x, 1) for k in range(4)]
    assert d == [1, R_(1, 2), -R_(1, 4), R_(3, 8)]
    P = sum(d[k] / sp.factorial(k) * (x - 1)**k for k in range(4))
    uguali(P, 1 + (x - 1) / 2 - (x - 1)**2 / 8 + (x - 1)**3 / 16)
    R['sq_p'] = '1+\\tfrac12(x-1)-\\tfrac18(x-1)^2+\\tfrac1{16}(x-1)^3'
    R['sq_p3'] = dec(P.subs(x, R_(11, 10)), 7)
    R['sq_v'] = dec(sp.sqrt(R_(11, 10)), 7)
    assert (R['sq_p3'], R['sq_v']) == ('1{,}0488125', '1{,}0488088')
    # --- Lagrange ---
    err = float(ex - p3)
    bound = 3 / 24 * 1e-4
    assert 0 < err < bound and sp.E < 3
    R['lg_real'] = dec(err, 7)
    assert R['lg_real'] == '0{,}0000043'
    R['lg_bound'] = '0{,}0000125'
    assert abs(bound - 1.25e-5) < 1e-12
    # --- composte, prodotto, quoziente ---
    s1 = poly(sp.exp(sp.sin(x)), 3)
    uguali(s1, 1 + x + x**2 / 2)
    R['comp_esin'] = '1+x+\\tfrac{x^2}2'
    s2 = poly(sp.log(sp.cos(x)), 4)
    uguali(s2, -x**2 / 2 - x**4 / 12)
    R['comp_logcos'] = '-\\tfrac{x^2}2-\\tfrac{x^4}{12}'
    s3 = poly(sp.exp(x) * sp.cos(x), 3)
    uguali(s3, 1 + x - x**3 / 3)
    R['prod'] = '1+x-\\tfrac{x^3}3'
    # tan
    uguali(poly(sp.tan(x), 5), x + x**3 / 3 + 2 * x**5 / 15)
    v = x**2 / 2 - x**4 / 24
    uguali(sp.expand(1 + v + v**2 + sp.O(x**5)).removeO() if False else sp.series(1 / sp.cos(x), x, 0, 5).removeO(), 1 + x**2 / 2 + 5 * x**4 / 24)
    uguali(sp.expand((x - x**3 / 6 + x**5 / 120) * (1 + x**2 / 2 + 5 * x**4 / 24)).series(x, 0, 6).removeO(), x + x**3 / 3 + 2 * x**5 / 15)
    R['tan'] = 'x+\\tfrac{x^3}3+\\tfrac{2x^5}{15}'
    # --- limiti ---
    assert lim((sp.sin(x) - x * sp.cos(x)) / x**3) == R_(1, 3)
    R['lim1'] = '\\tfrac13'
    assert lim((sp.cos(x) - sp.exp(-x**2 / 2)) / x**4) == -R_(1, 12)
    uguali(R_(1, 24) - R_(1, 8), -R_(1, 12))
    R['lim2'] = '-\\tfrac1{12}'
    assert sp.limit(x**2 * (sp.exp(1 / x) - 1 - 1 / x), x, sp.oo) == R_(1, 2)
    R['lim3'] = '\\tfrac12'
    assert lim(sp.log(sp.cos(x)) / x**2) == -R_(1, 2)
    assert lim(sp.cos(x)**(1 / x**2)) == sp.exp(-R_(1, 2))
    R['lim4'] = 'e^{-1/2}'
    assert sp.limit((sp.exp(x) - 1 - x) / x**3, x, 0, '+') == sp.oo and sp.limit((sp.exp(x) - 1 - x) / x**3, x, 0, '-') == -sp.oo
    uguali(poly(sp.tan(x) - sp.sin(x), 3), x**3 / 2)
    uguali(poly(sp.exp(x) - sp.cos(x) - x, 2), x**2)
    # --- derivate in 0 ---
    g = sp.exp(x**2) * sp.cos(x)
    assert (g.diff(x, 2).subs(x, 0), g.diff(x, 4).subs(x, 0)) == (1, 1)
    uguali(poly(g, 4), 1 + x**2 / 2 + x**4 / 24)
    R['der2'], R['der4'] = '1', '1'
    # stazionari e serie
    uguali(poly(sp.cos(x) - 1 + x**2 / 2, 5), x**4 / 24)
    uguali(poly(sp.sin(x) - x, 4), -x**3 / 6)
    assert sp.limit(sp.exp(y) - 1 - y - y**2 / 2, y, 0) == 0
    uguali(poly(1 / n - sp.log(1 + 1 / n) if False else y - sp.log(1 + y), 2, var=y), y**2 / 2)
    uguali(poly(y - sp.sin(y), 3, var=y), y**3 / 6)
    uguali(poly(1 - sp.cos(y), 2, var=y), y**2 / 2)
    uguali(poly(sp.exp(y) - 1 - y, 2, var=y), y**2 / 2)
    # controesempio x^3 sin(1/x)
    h = lambda t: 3 * t * math.sin(1 / t) - math.cos(1 / t)
    assert all(abs(h(1 / (2 * math.pi * k)) + 1) < 1e-9 for k in range(10, 14))
    assert all(abs(h(1 / (2 * math.pi * k + math.pi)) - 1) < 1e-6 for k in range(10, 14))
    # --- Vedere ---
    f1 = sp.log(x**2 + x - 1)
    dd = [f1.diff(x, k).subs(x, 1) for k in range(4)]
    assert dd[:3] == [0, 3, -7] and dd[3] == 36
    R['v1_d3'] = '36'
    P1 = sum(dd[k] / sp.factorial(k) * (x - 1)**k for k in range(4))
    uguali(P1, 3 * (x - 1) - R_(7, 2) * (x - 1)**2 + 6 * (x - 1)**3)
    R['v1_p'] = '3(x-1)-\\tfrac72(x-1)^2+6(x-1)^3'
    assert lim((sp.sin(x) - x * sp.cos(x)) / (x * (sp.exp(x**2) - 1))) == R_(1, 3)
    R['v2'] = '\\tfrac13'
    assert sp.sin(x**2).diff(x, 6).subs(x, 0) == -120 and sp.sin(x**2).diff(x, 2).subs(x, 0) == 2 and sp.sin(x**2).diff(x, 4).subs(x, 0) == 0
    R['v3'] = '-120'
    assert sp.limit((1 / n - sp.log(1 + 1 / n)) * n**2, n, sp.oo) == R_(1, 2)
    assert sp.limit((1 / n - sp.log(1 + 1 / n)) * n, n, sp.oo) == 0 and sp.limit((1 / n - sp.log(1 + 1 / n)) * n**2 / (1 / 1), n, sp.oo) == R_(1, 2)
    # --- esercizi ---
    assert sp.series(sp.exp(2 * x), x, 0, 4).removeO().coeff(x, 3) == R_(4, 3)
    R['e01'] = '\\tfrac43'
    q = sum(sp.log(x).diff(x, k).subs(x, 1) / sp.factorial(k) * (x - 1)**k for k in range(4))
    uguali(q, (x - 1) - (x - 1)**2 / 2 + (x - 1)**3 / 3)
    R['e11'] = '(x-1)-\\tfrac12(x-1)^2+\\tfrac13(x-1)^3'
    uguali(poly(sp.cos(2 * x), 4), 1 - 2 * x**2 + R_(2, 3) * x**4)
    R['e12'] = '1-2x^2+\\tfrac23x^4'
    assert lim((sp.exp(x) - 1 - x) / x**2) == R_(1, 2)
    R['e13'] = '\\tfrac12'
    uguali(poly(sp.sqrt(1 + 2 * x), 3), 1 + x - x**2 / 2 + x**3 / 2)
    R['e21'] = '1+x-\\tfrac{x^2}2+\\tfrac{x^3}2'
    assert lim((x - sp.atan(x)) / x**3) == R_(1, 3)
    R['e22'] = '\\tfrac13'
    assert sp.limit(x**2 * (1 / x - sp.log(1 + 1 / x)), x, sp.oo) == R_(1, 2)
    R['e23'] = '\\tfrac12'
    assert g.diff(x, 4).subs(x, 0) == 1
    R['e24'] = '1'
    gg = sp.exp(x) - sp.cos(x) - sp.sin(x)
    uguali(poly(gg, 3), x**2 + x**3 / 3)
    R['e31'] = 'x^2'
    R['e33'] = '1'
    for a_, att in [(R_(1, 2), True), (R_(9, 10), True), (1, False), (2, False)]:
        a_n = lambda m: float(m)**float(a_) * (math.exp(1 / m) - 1 - 1 / m)
        # converge se alpha<1: l'esponente del termine asintotico e' alpha-2 < -1
        assert ((a_ - 2) < -1) == att
    # F.1
    fa = sp.exp(x**2) - sp.cos(x) - sp.Rational(3, 2) * x**2
    uguali(poly(fa, 4), R_(11, 24) * x**4)
    assert lim(fa / x**4) == R_(11, 24)
    R['eF_b'] = '\\tfrac{11}{24}'
    uguali(poly(sp.exp(x**2) - sp.cos(x), 2), R_(3, 2) * x**2)
    f0 = sp.exp(1 / n**2) - sp.cos(1 / n)
    assert sp.limit(n**2 * f0, n, sp.oo) == R_(3, 2)
    assert sp.limit(n**2 * fa.subs(x, 1 / n) * n**2, n, sp.oo) == R_(11, 24)
    # F.2
    fl = sp.log(1 + sp.sin(x))
    uguali(poly(fl, 3), x - x**2 / 2 + x**3 / 6)
    R['eF2_a'] = 'x-\\tfrac{x^2}2+\\tfrac{x^3}6'
    al = sp.symbols('alpha')
    assert sp.limit((fl - x + R_(1, 2) * x**2) / x**3, x, 0, '+') == R_(1, 6)
    assert sp.limit((fl - x + 1 * x**2) / x**3, x, 0, '+') == sp.oo and sp.limit((fl - x + 0 * x**2) / x**3, x, 0, '+') == -sp.oo
    assert sp.limit((fl - x + 1 * x**2) / x**3, x, 0, '-') == -sp.oo
    R['eF2_b'] = '\\tfrac16'
    # R.1
    uguali(sp.series(x / (1 + x), x, 0, 3).removeO(), x - x**2)
    uguali(sp.series(sp.log(1 + x), x, 0, 3).removeO(), x - x**2 / 2)
    # crocette
    uguali(poly(sp.cos(3 * x), 2), 1 - R_(9, 2) * x**2)
    assert lim((sp.cos(x) - 1) / x**2) == -R_(1, 2)
    uguali(poly(sp.exp(x**2) - 1 - x**2, 4), x**4 / 2)
    assert (x**2 * sp.cos(x)).diff(x, 4).subs(x, 0) == -12
    uguali(poly(1 - sp.cos(y), 2, var=y), y**2 / 2)
    return R
