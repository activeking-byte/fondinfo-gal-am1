"""Tappa 7: rapporto, radice, serie alternate, convergenza assoluta. Ogni numero e' verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

n, N = sp.symbols('n N', positive=True, integer=True)
oo = sp.oo
al = sp.symbols('alpha', real=True)
x = sp.symbols('x', real=True)


def rapporto(a):
    return sp.simplify(sp.combsimp(a.subs(n, n + 1) / a))


def calc():
    R = {}
    # rapporto: 2^n/n!
    a = 2**n / sp.factorial(n)
    assert sp.simplify(sp.combsimp(a.subs(n, n + 1) / a) - 2 / (n + 1)) == 0
    assert sp.limit(2 / (n + 1), n, oo) == 0
    assert all(sp.Rational(2, k + 1) <= sp.Rational(2, 3) for k in range(2, 50))
    R['e01'] = '0'
    # (n!)^2/(2n)!
    a = sp.factorial(n)**2 / sp.factorial(2 * n)
    r = sp.simplify(sp.combsimp(a.subs(n, n + 1) / a))
    assert sp.simplify(r - (n + 1)**2 / ((2 * n + 2) * (2 * n + 1))) == 0
    assert sp.limit(r, n, oo) == sp.Rational(1, 4)
    R['rap1'] = r'\tfrac14'
    # 3^n n!/n^n
    a = 3**n * sp.factorial(n) / n**n
    r = sp.simplify(sp.combsimp(a.subs(n, n + 1) / a))
    assert sp.simplify(r - 3 * (n / (n + 1))**n) == 0
    assert sp.limit(3 * (n / (n + 1))**n, n, oo) == 3 / sp.E
    assert 1.10 < float(3 / sp.E) < 1.11 and sp.E < 3
    R['rap2_dec'] = '1{,}10'
    a = 2**n * sp.factorial(n) / n**n
    assert sp.limit(2 * (n / (n + 1))**n, n, oo) == 2 / sp.E and 0.73 < float(2 / sp.E) < 0.74
    R['rap3_dec'] = '0{,}74'
    # radice
    assert sp.limit(n / (2 * n + 1), n, oo) == sp.Rational(1, 2)
    assert sp.limit(n**(1 / n) / 3, n, oo) == sp.Rational(1, 3)
    assert sp.limit(sp.exp(-n), n, oo) == 0
    assert sp.limit(2 * n / (n + 1), n, oo) == 2
    assert sp.limit((n / (3 * n + 1)), n, oo) == sp.Rational(1, 3)
    R['e02'] = r'\tfrac13'
    assert sp.limit(sp.factorial(n) / n**n, n, oo) == 0
    assert sp.limit((n / (n + 1))**n, n, oo) == 1 / sp.E
    # a_n = 1/sqrt(n) + (-1)^n/n
    f = lambda k: 1 / math.sqrt(k) + (-1)**k / k
    assert all(f(k) >= 0 for k in range(1, 500)) and abs(f(3) - 0.2440) < 1e-3 and f(4) == 0.75 and f(3) < f(4)
    # alternata 1/n^2
    s4 = 1 - sp.Rational(1, 4) + sp.Rational(1, 9) - sp.Rational(1, 16)
    assert s4 == sp.Rational(115, 144)
    s5 = s4 + sp.Rational(1, 25)
    assert abs(float(s4) - 0.7986) < 5e-5 and abs(float(s5) - 0.8386) < 5e-5
    S = sum((-1)**(k + 1) / k**2 for k in range(1, 200001))
    assert float(s4) < S < float(s5)
    R['alt_s4'], R['alt_s4_dec'], R['alt_s5_dec'] = r'\tfrac{115}{144}', '0{,}7986', '0{,}8386'
    # stima
    Nmin = min(k for k in range(1, 100) if sp.Rational(1, (k + 1)**2) < sp.Rational(1, 50))
    assert Nmin == 7
    R['stima_N'] = '7'
    assert min(k for k in range(1, 1000) if sp.Rational(1, k + 1) < sp.Rational(1, 100)) == 100
    # monotonia n/(n^2+1)
    assert sp.expand(n * ((n + 1)**2 + 1) - (n + 1) * (n**2 + 1)) == n**2 + n - 1
    assert all(sp.Rational(k + 1, (k + 1)**2 + 1) <= sp.Rational(k, k**2 + 1) for k in range(1, 200))
    # esempio parametrico
    q = al / (al + 2)
    for v in (-0.5, 0, 1, 7):
        assert abs(q.subs(al, v)) < 1
    for v in (-1.5, -1.9):
        assert q.subs(al, v) < -1
    for v in (-2.5, -3, -10):
        assert q.subs(al, v) > 1
    assert q.subs(al, -1) == -1
    assert sp.expand((al + 2)**2 - al**2) == 4 * al + 4
    assert sp.limit((n / (n**2 + 1))**(1 / n), n, oo) == 1
    assert sp.limit(n / (n**2 + 1) * n, n, oo) == 1
    # esercizi
    assert sp.limit(3 / (n + 1), n, oo) == 0
    R['e11'] = '0'
    assert sp.limit(n / (n + 2), n, oo) == 1 and all(sp.Rational(1, k + 3) <= sp.Rational(1, k + 2) for k in range(1, 100))
    R['e13'] = '10'
    assert min(k for k in range(1, 100) if sp.Rational(1, (k + 1)**2) < sp.Rational(1, 100)) == 10
    a = sp.factorial(2 * n) / sp.factorial(n)**2
    r = sp.simplify(sp.combsimp(a.subs(n, n + 1) / a))
    assert sp.limit(r, n, oo) == 4 and sp.simplify(r - 2 * (2 * n + 1) / (n + 1)) == 0
    R['e21'] = '4'
    assert sp.limit(n * sp.log(1 + 1 / n), n, oo) == 1
    assert all(math.log(1 + 1 / (k + 1)) < math.log(1 + 1 / k) for k in range(1, 100))
    assert all(abs(math.sin(k)) / k**2 <= 1 / k**2 for k in range(1, 1000))
    assert all((1 / k) <= abs((-1)**k / k + 1 / k**1.5) * 1 + 1 / k**1.5 + 1e-15 for k in range(1, 500))
    assert all(1 / math.sqrt(k) == ((-1)**k / math.sqrt(k)) * (-1)**k for k in range(1, 50))
    # F.1
    r = 5 * (n / (n + 1))**n
    assert sp.limit(al * (n / (n + 1))**n, n, oo) == al / sp.E
    assert all((1 + sp.Rational(1, k))**k < sp.E for k in range(1, 100))
    R['eF1'] = 'e'
    # F.2
    for av in (sp.Rational(-1, 2), -2):
        assert sp.limit(1 / (n**av + 1), n, oo) == 1
    assert sp.limit(1 / (n**sp.Rational(1, 2) + 1) * n**sp.Rational(1, 2), n, oo) == 1
    assert sp.limit(1 / (n**2 + 1) * n**2, n, oo) == 1
    R['eF2'] = '0'
    # R.1
    s = sp.summation(1 / (n**2 - 1), (n, 2, oo))
    assert s == sp.Rational(3, 4)
    assert sp.simplify(1 / (n**2 - 1) - sp.Rational(1, 2) * (1 / (n - 1) - 1 / (n + 1))) == 0
    R['eR1'] = r'\tfrac34'
    # 3.1 controesempio
    assert all(((-1)**k / math.sqrt(k)) * (-1)**k == 1 / math.sqrt(k) for k in range(1, 20))
    # controesempio e.2 / q: (-1)^n/2^n
    assert sp.summation(sp.Rational(-1, 2)**n, (n, 0, oo)) == sp.Rational(2, 3) and sp.summation(sp.Rational(1, 2)**n, (n, 0, oo)) == 2
    # c.3 rapporto n^2/2^n
    assert sp.limit(((n + 1)**2 / 2**(n + 1)) / (n**2 / 2**n), n, oo) == sp.Rational(1, 2)
    return R
