"""Tappa 10: teoremi sulle funzioni continue. Ogni numero mostrato nella tappa e' qui verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

x = sp.symbols('x', real=True)
y = sp.symbols('y', real=True)
oo = sp.oo
pi = sp.pi


def bisezione(f, a, b, n):
    out = []
    for _ in range(n):
        m = (a + b) / 2
        if f(a) * f(m) <= 0:
            b = m
        else:
            a = m
        out.append((a, b))
    return out


def calc():
    R = {}
    # --- bisezione di x^3 - x - 1 su [1,2] ---
    f = lambda t: t**3 - t - 1
    assert f(sp.Integer(1)) == -1 and f(sp.Integer(2)) == 5
    passi = bisezione(f, sp.Integer(1), sp.Integer(2), 3)
    assert passi == [(1, sp.Rational(3, 2)), (sp.Rational(5, 4), sp.Rational(3, 2)), (sp.Rational(5, 4), sp.Rational(11, 8))]
    assert f(sp.Rational(3, 2)) == sp.Rational(7, 8)
    assert f(sp.Rational(5, 4)) == -sp.Rational(19, 64)
    assert f(sp.Rational(11, 8)) == sp.Rational(115, 512) and f(sp.Rational(11, 8)) > 0
    root = sp.nsolve(x**3 - x - 1, x, 1.3)
    assert 1.32 < root < 1.33 and 1.25 < root < 1.375
    R['b_f15'], R['b_f125'], R['b_f1375'] = L(sp.Rational(7, 8)), L(-sp.Rational(19, 64)), L(sp.Rational(115, 512))
    # lunghezza dopo n passi: (b-a)/2^n
    assert (passi[2][1] - passi[2][0]) == sp.Rational(1, 8)
    R['b_len3'] = L(sp.Rational(1, 8))
    # --- cos x = x in [0,1] ---
    g = sp.cos(x) - x
    assert g.subs(x, 0) == 1 and g.subs(x, 1) == sp.cos(1) - 1 and float(g.subs(x, 1)) < 0
    root = sp.nsolve(sp.cos(x) - x, x, 0.7)
    assert 0.73 < root < 0.75
    # --- x^3 + x : crescente, immagine [0,10] su [0,2] ---
    h = x**3 + x
    assert h.subs(x, 0) == 0 and h.subs(x, 2) == 10
    assert sp.simplify(sp.diff(h, x) - (3 * x**2 + 1)) == 0 and sp.solveset(3 * x**2 + 1 <= 0, x, sp.S.Reals) == sp.S.EmptySet
    assert sp.limit(h, x, oo) == oo and sp.limit(h, x, -oo) == -oo
    assert h.subs(x, 1) == 2 and h.subs(x, 5) == 130
    R['v_10'] = '10'
    # k = 5: soluzione in (1,2): h(1)=2 < 5 < h(2)=10
    sol = sp.nsolve(x**3 + x - 5, x, 1.5)
    assert 1 < sol < 2
    # --- x^2 - 2x su [0,3]: completando il quadrato (x-1)^2 - 1, min -1 in 1, max 3 in 3 ---
    q = x**2 - 2 * x
    assert sp.expand((x - 1)**2 - 1 - q) == 0
    assert q.subs(x, 1) == -1 and q.subs(x, 3) == 3 and q.subs(x, 0) == 0
    assert all(q.subs(x, sp.Rational(k, 10)) <= 3 and q.subs(x, sp.Rational(k, 10)) >= -1 for k in range(0, 31))
    R['w_min'], R['w_max'] = '-1', '3'
    # --- x^3 - 3x + 1: tre zeri ---
    c = x**3 - 3 * x + 1
    vals = {k: c.subs(x, k) for k in [-2, -1, 0, 1, 2]}
    assert vals == {-2: -1, -1: 3, 0: 1, 1: -1, 2: 3}
    assert len(sp.real_roots(c)) == 3
    assert c.subs(x, sp.Rational(3, 2)) == -sp.Rational(1, 8) and c.subs(x, 2) == 3
    R['c_15'] = L(-sp.Rational(1, 8))
    R['c_n'] = '3'
    # --- x^4 - 4x^2 + 1: quattro zeri ---
    p = x**4 - 4 * x**2 + 1
    pts = [sp.Rational(-2), sp.Rational(-3, 2), sp.Rational(-1), sp.Rational(-1, 2), sp.Rational(0), sp.Rational(1, 2), sp.Rational(1), sp.Rational(3, 2), sp.Rational(2)]
    sg = [sp.sign(p.subs(x, t)) for t in pts]
    assert sg == [1, -1, -1, 1, 1, 1, -1, -1, 1]
    assert len(sp.real_roots(p)) == 4
    R['q_n'] = '4'
    # --- punto fisso di cos su [0,1]: cos(1) > 0 ---
    assert float(sp.cos(1)) > 0 and float(sp.cos(1)) < 1 and 0.54 < float(sp.cos(1)) < 0.55
    # --- polinomio di grado dispari: x^5 + 3x^2 - 7 ha uno zero (esempio) ---
    r = x**5 + 3 * x**2 - 7
    assert r.subs(x, 0) == -7 and r.subs(x, 2) == 32 + 12 - 7
    assert any(abs(sp.im(z)) < 1e-9 for z in sp.Poly(r, x).nroots())
    # --- inversa di f su [0,1) U [2,3]: f(x)=x, x-1 ; g(y)=y (y<1), y+1 (1<=y<=2) ---
    assert sp.Integer(2) - 1 == 1 and sp.Integer(3) - 1 == 2
    # --- esercizi ---
    R['e01'] = '-1'
    R['e02'] = L(sp.Rational(3, 2))
    R['e12'] = '10'
    R['e13'] = '-1'
    R['e21'] = '4'
    # R.1: (e^{2x}-1)/x -> 2
    assert sp.limit((sp.exp(2 * x) - 1) / x, x, 0) == 2
    R['eR1'] = '2'
    return R
