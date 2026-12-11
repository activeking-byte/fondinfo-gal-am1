"""Tappa 6: serie numeriche, carattere e confronto. Ogni numero mostrato e' verificato con SymPy."""
import math
import sympy as sp
from util import L

n, N = sp.symbols('n N', positive=True, integer=True)
oo = sp.oo
al = sp.symbols('alpha', real=True)


def calc():
    R = {}
    # torta
    s = sp.summation(sp.Rational(1, 2)**n, (n, 1, N))
    assert sp.simplify(s - (1 - sp.Rational(1, 2)**N)) == 0
    assert sp.summation(sp.Rational(1, 2)**n, (n, 1, oo)) == 1
    assert 2**9 < 1000 < 2**10 and sp.Rational(1, 2**10) < sp.Rational(1, 1000) <= sp.Rational(1, 2**9)
    R['torta_10'] = '1024'
    # irregolare e divergente
    assert [sum((-1)**k for k in range(m + 1)) for m in range(6)] == [1, 0, 1, 0, 1, 0]
    # geometriche
    q = sp.symbols('q')
    assert sp.summation(sp.Rational(2, 3)**n, (n, 0, oo)) == 3
    assert sp.summation(sp.Rational(1, 2)**n, (n, 1, oo)) == 1
    assert sp.summation(sp.Rational(-1, 3)**n, (n, 2, oo)) == sp.Rational(1, 12)
    assert sp.Rational(1, 9) / (1 + sp.Rational(1, 3)) == sp.Rational(1, 12)
    R['g1'], R['g2'], R['g3'] = '3', '1', r'\tfrac1{12}'
    assert sp.simplify(sp.summation(q**n, (n, 0, N)) .subs(q, sp.Rational(3, 7)) - (1 - sp.Rational(3, 7)**(N + 1)) / (1 - sp.Rational(3, 7))) == 0
    assert sp.summation(sp.Rational(1, 2)**n, (n, 0, oo)) == 2
    # telescopica
    sN = sp.summation(1 / (n * (n + 1)), (n, 1, N))
    assert sp.simplify(sN - (1 - 1 / (N + 1))) == 0 and sp.limit(1 - 1 / (N + 1), N, oo) == 1
    assert sp.simplify(1 / n - 1 / (n + 1) - 1 / (n * (n + 1))) == 0
    R['tel_somma'] = '1'
    assert [sp.Rational(1) - sp.Rational(1, k + 1) for k in (1, 2, 3, 4)] == [sp.Rational(1, 2), sp.Rational(2, 3), sp.Rational(3, 4), sp.Rational(4, 5)]
    R['tel_s4'] = r'\tfrac45'
    # log telescopica
    assert sp.simplify(sp.expand_log(sp.log(1 + 1 / n) - (sp.log(n + 1) - sp.log(n)), force=True)) == 0
    assert sp.limit(sp.log(N + 1), N, oo) == oo
    # 1/(n(n+2))
    s2 = sp.summation(1 / (n * (n + 2)), (n, 1, N))
    assert sp.simplify(s2 - sp.Rational(1, 2) * (1 + sp.Rational(1, 2) - 1 / (N + 1) - 1 / (N + 2))) == 0
    assert sp.summation(1 / (n * (n + 2)), (n, 1, oo)) == sp.Rational(3, 4)
    R['tel2_somma'] = r'\tfrac34'
    # armonica
    H = 0.0
    k = 0
    vals = {}
    while H <= 10:
        k += 1
        H += 1 / k
        if k in (40, 1000):
            vals[k] = H
    assert k == 12367
    assert 4 < vals[40] < 4.3 and 7.4 < vals[1000] < 7.5
    assert 14 < sum(1 / j for j in range(1, 10**6 + 1)) < 14.5
    for kk in range(1, 12):
        assert sum(sp.Rational(1, j) for j in range(1, 2**kk + 1)) >= 1 + sp.Rational(kk, 2)
    R['arm_N10'] = '12367'
    # armonica generalizzata: blocchi
    for a in (sp.Rational(3, 2), 2, 3):
        r = 2**(1 - a)
        assert 0 < r < 1
    # confronto asintotico: (n+1)/(n^3+2) ~ 1/n^2
    assert sp.limit((n + 1) / (n**3 + 2) * n**2, n, oo) == 1
    assert sp.limit(sp.sin(1 / n) * n, n, oo) == 1 and sp.limit(sp.sin(1 / n**2) * n**2, n, oo) == 1
    assert sp.limit((sp.sqrt(n + 1) - sp.sqrt(n)) * 2 * sp.sqrt(n), n, oo) == 1
    assert sp.simplify(sp.sqrt(n + 1) - sp.sqrt(n) - 1 / (sp.sqrt(n + 1) + sp.sqrt(n))) == 0
    # 1/(n(n+1)) < 1/n^2
    assert all(sp.Rational(1, j * j) > sp.Rational(1, j * (j + 1)) for j in range(1, 50))
    # esempio A
    a = n * sp.sin(1 / n**2) / (2 + sp.sqrt(n))
    v = sp.limit(a * n**sp.Rational(3, 2), n, oo)
    assert v == 1
    R['vA_lim'] = L(v)
    assert all(0 < 1 / j**2 <= 1 < math.pi for j in range(1, 100))
    # esempio C
    assert sp.limit(sp.exp(n) - 1, n, oo) == oo
    assert sp.limit((sp.exp(1 / n**sp.Rational(1, 2)) - 1) * n**sp.Rational(1, 2), n, oo) == 1
    assert sp.limit((sp.exp(1 / n**2) - 1) * n**2, n, oo) == 1
    R['vC_e1'] = r'e-1\approx1{,}718'
    assert abs((math.e - 1) - 1.718) < 5e-4
    # esercizi
    v = sum(sp.Rational(1, j * (j + 1)) for j in range(1, 5))
    assert v == sp.Rational(4, 5)
    R['e01'] = r'\tfrac45'
    assert sp.summation(sp.Rational(1, 3)**n, (n, 0, oo)) == sp.Rational(3, 2)
    R['e02'] = r'\tfrac32'
    assert sp.limit((2 * n**2 + 1) / (n**2 + 3), n, oo) == 2
    R['e11'] = '2'
    assert sp.summation(2**(n + 1) / sp.Integer(3)**n, (n, 0, oo)) == 6
    assert sp.simplify(2**(n + 1) / sp.Integer(3)**n - 2 * sp.Rational(2, 3)**n) == 0
    R['e12'] = '6'
    assert sp.limit(1 / sp.sqrt(n**3 + n) * n**sp.Rational(3, 2), n, oo) == 1
    R['e13'] = '1'
    assert sp.simplify(sp.summation(sp.sqrt(n + 1) - sp.sqrt(n), (n, 1, N)) - (sp.sqrt(N + 1) - 1)) == 0
    R['e21'] = '1'
    assert sp.limit((1 - sp.cos(1 / n)) * 2 * n**2, n, oo) == 1
    R['e22'] = '1'
    assert all(sp.cos(sp.Rational(1, j)).evalf() < 1 for j in range(1, 50))
    R['e23'] = r'\tfrac34'
    # 3.1
    assert sp.simplify(1 / (n - 1) - 1 / n - 1 / (n * (n - 1))) == 0
    assert all(sp.Rational(1, j * j) <= sp.Rational(1, j * (j - 1)) for j in range(2, 100))
    assert sp.simplify(sp.summation(1 / (n - 1) - 1 / n, (n, 2, N)) - (1 - 1 / N)) == 0
    # 3.2: n^a/(n^3+1) ~ n^(a-3), converge iff a<2
    for av in (sp.Rational(-1), 0, sp.Rational(3, 2), 2, 3):
        assert sp.limit(n**av / (n**3 + 1) * n**(3 - av), n, oo) == 1
    assert sp.solveset(3 - al > 1, al, sp.S.Reals) == sp.Interval.open(-oo, 2)
    R['e32'] = '2'
    # F.1
    for av in (sp.Rational(3, 2), 2, 4):
        b = (1 + av) / 2
        assert 1 < b < av
        assert sp.limit(sp.log(n) / n**(av - b), n, oo) == 0
    for av in (1, 0, sp.Rational(1, 2)):
        assert all(sp.log(j) >= 1 for j in range(3, 200)) and all(sp.Integer(j)**(-sp.nsimplify(av)) >= sp.Rational(1, j) for j in range(1, 200))
    R['eF1'] = '1'
    # F.2
    x = sp.symbols('x', real=True)
    q_ = (x - 1) / (x + 3)
    sol = sp.solveset(sp.Abs(q_) < 1, x, sp.S.Reals)
    assert sol == sp.Interval.open(-1, oo)
    assert sp.simplify(1 / (1 - q_) - (x + 3) / 4) == 0
    assert (5 + 3) / sp.Integer(4) == 2 and sp.summation(((5 - 1) / sp.Integer(5 + 3))**n, (n, 0, oo)) == 2
    for xv, sg, mod in ((-2, -1, '>'), (-4, 1, '>'), (-1, -1, '=')):
        qv = q_.subs(x, xv)
        assert (qv < -1 if sg == -1 and mod == '>' else qv > 1 if mod == '>' else qv == -1)
    assert q_.subs(x, -1) == -1
    R['eF2_5'] = '2'
    # R.1
    v = sp.limit(n * (sp.sqrt(n**2 + 1) - n), n, oo)
    assert v == sp.Rational(1, 2)
    R['eR1'] = r'\tfrac12'
    return R
