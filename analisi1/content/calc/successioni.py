"""Tappa 4: successioni e limiti. Ogni numero mostrato nella tappa e' qui verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

n = sp.symbols('n', positive=True, integer=True)
k = sp.symbols('k', positive=True, integer=True)
oo = sp.oo


def primo_n(cond, nmax=100000):
    """Il piu' piccolo n >= 1 oltre il quale la condizione resta vera (controllo diretto)."""
    N = 1
    for i in range(1, nmax):
        if not cond(i):
            N = i + 1
    return N


def calc():
    R = {}
    # --- n/(n+1) -> 1, tolleranze 1/100 e 1/1000 ---
    a = n / (n + 1)
    assert sp.limit(a, n, oo) == 1
    assert sp.simplify(a - 1 + 1 / (n + 1)) == 0
    N = primo_n(lambda i: sp.Rational(1, i + 1) < sp.Rational(1, 100))
    N3 = primo_n(lambda i: sp.Rational(1, i + 1) < sp.Rational(1, 1000))
    assert (N, N3) == (100, 1000)
    assert sp.Rational(99, 100) == 1 - sp.Rational(1, 100)     # a_99 e' a distanza esattamente 1/100
    R['n1_N'], R['n1_N3'] = str(N), str(N3)
    # numeri citati nel testo
    assert min(i for i in range(1, 10**4) if i * i > 1000) == 32
    assert min(i for i in range(1, 10**4) if i * i > 10**6) == 1001
    assert min(i for i in range(1, 10**4) if all(j * j > 100 * j for j in range(i, i + 50))) == 101

    # --- verifica con la definizione: (2n+1)/(n+3) -> 2, eps = 1/10 ---
    a = (2 * n + 1) / (n + 3)
    assert sp.limit(a, n, oo) == 2
    assert sp.simplify(a - 2 + 5 / (n + 3)) == 0
    N = primo_n(lambda i: sp.Rational(5, i + 3) < sp.Rational(1, 10))
    assert N == 48
    assert sp.Rational(5, 47 + 3) == sp.Rational(1, 10) and sp.Rational(5, 48 + 3) < sp.Rational(1, 10)
    R['v1_N'] = str(N)

    # --- esempi di algebra dei limiti ---
    e1 = (3 * n**2 - n + 1) / (n**2 + 5)
    assert sp.limit(e1, n, oo) == 3
    R['lim1'] = L(sp.limit(e1, n, oo))
    e2 = sp.sqrt(n**2 + n) - n
    assert sp.limit(e2, n, oo) == sp.Rational(1, 2)
    assert sp.simplify(e2 - n / (sp.sqrt(n**2 + n) + n)) == 0
    R['lim2'] = L(sp.limit(e2, n, oo))
    # n^2/(n+5) -> +oo: n^2 = (n+5)(n-5)+25
    assert sp.simplify(n**2 / (n + 5) - (n - 5) - 25 / (n + 5)) == 0 and sp.limit(n**2 / (n + 5), n, oo) == oo

    # --- ricorrenza sqrt(2 + a_n), a_1 = 1 ---
    x = [None, 1.0]
    for i in range(2, 22):
        x.append(math.sqrt(2 + x[-1]))
    assert all(x[i] < 2 and x[i + 1] >= x[i] for i in range(1, 20))
    L_ = sp.symbols('L')
    sol = sp.solve(L_**2 - L_ - 2, L_)
    assert sorted(sol) == [-1, 2]
    R['ric_a2'], R['ric_a3'], R['ric_a4'] = dec(x[2]), dec(x[3]), dec(x[4])
    assert abs(x[2] - math.sqrt(3)) < 1e-12 and R['ric_a2'] == '1{,}732'
    R['ric_L'] = '2'
    # a_{n+1}=2a_n+1, a_1=1 diverge
    y = 1
    for i in range(60):
        y = 2 * y + 1
    assert y > 10**15

    # --- (-1)^n n/(n+1): sottosuccessioni ---
    assert sp.limit(2 * k / (2 * k + 1), k, oo) == 1
    assert sp.limit(-(2 * k + 1) / (2 * k + 2), k, oo) == -1
    R['sp_pari'], R['sp_dispari'] = '1', '-1'

    # --- esercizi ---
    # 0.1
    N = primo_n(lambda i: sp.Rational(1, i) < sp.Rational(1, 1000))
    assert N == 1001
    R['e01_N'] = str(N)
    # 1.1
    v = sp.limit((5 * n**3 - 2 * n + 1) / (2 * n**3 + n**2), n, oo)
    assert v == sp.Rational(5, 2)
    R['e11'] = L(v)
    # 1.2
    v = sp.limit(sp.sqrt(n**2 + 3 * n) - n, n, oo)
    assert v == sp.Rational(3, 2)
    assert sp.simplify(sp.sqrt(n**2 + 3 * n) - n - 3 * n / (sp.sqrt(n**2 + 3 * n) + n)) == 0
    R['e12'] = L(v)
    # 1.3
    assert sp.limit(1 / (n**2 + 1), n, oo) == 0
    assert all(abs(math.cos(i)) / (i * i + 1) <= 1 / (i * i + 1) for i in range(1, 1000))
    # 2.1
    v = sp.limit((3**n - 2**n) / (3**n + 1), n, oo)
    assert v == 1
    R['e21'] = L(v)
    # 2.2
    assert sp.limit((2 * k + 1) / (2 * k), k, oo) == 1 and sp.limit(-(2 * k + 2) / (2 * k + 1), k, oo) == -1
    R['e22_p'], R['e22_d'] = '1', '-1'
    # 2.3
    t = sp.sqrt(n**2 + 1) - sp.sqrt(n**2 - 1)
    assert sp.limit(t, n, oo) == 0
    assert sp.simplify(t - 2 / (sp.sqrt(n**2 + 1) + sp.sqrt(n**2 - 1))) == 0
    R['e23'] = '0'
    # 3.1
    assert sp.simplify((n**2 + 1) - (n + 1) * (n - 1)) == 2
    assert sp.limit((n**2 + 1) / (n + 1), n, oo) == oo
    # 3.2 (metodo di Erone)
    a_ = sp.symbols('a', positive=True)
    f = (a_ + 2 / a_) / 2
    assert sp.simplify(f**2 - 2 - (a_**2 - 2)**2 / (4 * a_**2)) == 0
    assert sp.simplify(f - a_ - (2 - a_**2) / (2 * a_)) == 0
    z = sp.Integer(2)
    for i in range(40):
        z2 = (z + 2 / z) / 2
        assert z2 <= z and z2 >= sp.sqrt(2)
        z = z2
        z = sp.nsimplify(float(z), rational=True) if i > 4 else z
    assert abs(float(z) - math.sqrt(2)) < 1e-9
    assert sp.solve(L_ - (L_ + 2 / L_) / 2, L_) == [-sp.sqrt(2), sp.sqrt(2)] or set(sp.solve(L_ - (L_ + 2 / L_) / 2, L_)) == {-sp.sqrt(2), sp.sqrt(2)}
    R['e32'] = L(sp.sqrt(2))
    # F.1
    x = [None, 1.0]
    for i in range(2, 22):
        x.append(math.sqrt(6 + x[-1]))
    assert all(1 <= x[i] < 3 and x[i + 1] >= x[i] for i in range(1, 20))
    assert sorted(sp.solve(L_**2 - L_ - 6, L_)) == [-2, 3]
    R['eF_L'] = '3'
    # F.2: (alpha^n + 2^n)/(alpha^n + 1)
    al = sp.symbols('alpha', positive=True)
    for val, att in [(sp.Rational(1, 2), oo), (1, oo), (sp.Rational(3, 2), oo), (2, 2), (3, 1), (5, 1)]:
        v = sp.limit((val**n + 2**n) / (val**n + 1), n, oo)
        assert v == att, (val, v)
    assert sp.limit((0**n + 2**n) / (0**n + 1), n, oo) == oo
    assert sp.simplify((2**n + 2**n) / (2**n + 1) - 2 / (1 + 2**(-n))) == 0
    R['eF2_2'] = '2'
    # R.1
    x_ = sp.symbols('x', real=True)
    sol = sp.solveset(sp.log(x_**2 - 5) < 1, x_, sp.S.Reals)
    assert sol == sp.Union(sp.Interval.open(-sp.sqrt(5 + sp.E), -sp.sqrt(5)), sp.Interval.open(sp.sqrt(5), sp.sqrt(5 + sp.E)))
    return R
