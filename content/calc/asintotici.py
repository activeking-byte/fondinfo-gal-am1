"""Tappa 5: limiti notevoli, asintotici, o-piccolo, confronto tra infiniti. Ogni numero mostrato e' verificato con SymPy."""
import math
import mpmath as mp
import sympy as sp
from util import L, dec

n = sp.symbols('n', positive=True, integer=True)
oo = sp.oo
mp.mp.dps = 60


def num_lim(expr, atteso, ns=(10**6, 10**8), tol=1e-4):
    """Controllo numerico del limite: valuta l'espressione (SymPy) a n grandi con alta precisione."""
    f = sp.lambdify(n, expr, 'mpmath')
    for N in ns:
        v = f(mp.mpf(N))
        assert abs(v - mp.mpf(sp.N(atteso, 40))) < tol, (expr, N, v, atteso)


def lim_ok(expr, atteso, **kw):
    """Prova prima SymPy; in ogni caso conferma numericamente."""
    try:
        v = sp.limit(expr, n, oo)
        assert sp.simplify(v - atteso) == 0, (expr, v, atteso)
    except (NotImplementedError, TypeError, ValueError):
        pass
    num_lim(expr, atteso, **kw)


def calc():
    R = {}
    # --- asintotico: n^2+n ~ n^2 ma la differenza non tende a 0 ---
    a, b = n**2 + n, n**2
    assert sp.limit(a / b, n, oo) == 1 and sp.limit(a - b, n, oo) == oo
    assert (a / b).subs(n, 100) == sp.Rational(101, 100) and (a - b).subs(n, 100) == 100
    R['as_diff100'] = '100'
    # n^2+n con e^: e^{n^2+n}/e^{n^2}=e^n -> +oo
    assert sp.simplify(sp.exp(n**2 + n) / sp.exp(n**2) - sp.exp(n)) == 0 and sp.limit(sp.exp(n), n, oo) == oo
    # log: a=1+1/n, b=1+1/n^2, log a / log b ~ n -> +oo
    lg = sp.log(1 + 1 / n) / sp.log(1 + 1 / n**2)
    assert sp.limit(lg, n, oo) == oo
    num_lim(lg / n, 1)
    # somme: a=n+1, a'=n+2, b=b'=-n: a+b=1, a'+b'=2
    assert sp.limit((n + 1) / n, n, oo) == 1 and sp.limit((n + 2) / n, n, oo) == 1
    assert sp.simplify((n + 1 - n) / (n + 2 - n) - sp.Rational(1, 2)) == 0
    # (-1)^n: a_n = b_n = (-1)^n, a ~ b ma nessun limite (rapporto 1)
    # sqrt(n^2+n)-n non e' ~ n - n (=0): vale 1/2
    e = sp.sqrt(n**2 + n) - n
    assert sp.limit(e, n, oo) == sp.Rational(1, 2)
    assert sp.simplify(e - n / (sp.sqrt(n**2 + n) + n)) == 0
    R['rad_diff'] = L(sp.Rational(1, 2))
    # sqrt(n^2+n) ~ n
    assert sp.limit(sp.sqrt(n**2 + n) / n, n, oo) == 1
    # polinomio con coefficiente limitato
    lim_ok((2 * n**2 + (1 + sp.cos(n)) * n * sp.sqrt(n) - 6) / (2 * n**2), 1, ns=(10**6, 10**8), tol=2e-3)

    # avvertenza: n^3 (sin(1/n) - 1/n + 1/(3n^3)) -> 1/6, non 1/3
    assert sp.limit(n**3 * (sp.sin(1 / n) - 1 / n + 1 / (3 * n**3)), n, oo) == sp.Rational(1, 6)
    R['av_6'] = L(sp.Rational(1, 6))
    R['av_3'] = L(sp.Rational(1, 3))

    # --- Nepero ---
    a1 = lambda k: (1 + sp.Rational(1, k))**k
    assert a1(1) == 2 and a1(2) == sp.Rational(9, 4) and a1(3) == sp.Rational(64, 27)
    for k in range(1, 60):
        assert a1(k + 1) > a1(k) and a1(k) < 3
    assert sp.limit((1 + 1 / n)**n, n, oo) == sp.E
    # rapporto a_{n+1}/a_n = [1-1/(n+1)^2]^{n+1} (n+1)/n
    k = sp.symbols('k', positive=True)
    assert sp.simplify(((k + 2) * k) - ((k + 1)**2 - 1)) == 0
    assert sp.simplify((1 + 1 / (k + 1))**(k + 1) / (1 + 1 / k)**k
                       - (1 - 1 / (k + 1)**2)**(k + 1) * (k + 1) / k) == 0
    # Bernoulli: (1-1/(n+1)^2)^{n+1} >= 1-1/(n+1)
    for kk in range(1, 60):
        assert (1 - sp.Rational(1, (kk + 1)**2))**(kk + 1) >= 1 - sp.Rational(1, kk + 1)
    # k! >= 2^(k-1)
    assert all(sp.factorial(kk) >= 2**(kk - 1) for kk in range(1, 40))
    for N, nome in [(10, 'nep10'), (100, 'nep100'), (1000, 'nep1000')]:
        v = (1 + sp.Rational(1, N))**N
        R[nome] = dec(v, 4)
    assert R['nep10'] == '2{,}5937' and R['nep100'] == '2{,}7048' and R['nep1000'] == '2{,}7169'
    assert dec(sp.E, 3) == '2{,}718'
    R['nep3'] = dec(sp.Rational(64, 27), 3)
    assert R['nep3'] == '2{,}370'
    # (1+a/n)^n -> e^a
    for al in (3, -2, sp.Rational(1, 2)):
        assert sp.limit((1 + al / n)**n, n, oo) == sp.exp(al)

    # --- infiniti: valori citati ---
    assert 2**10 > 10**3 and all(2**i <= i**3 for i in range(10, 10) ) and 2**9 < 9**3
    assert min(i for i in range(1, 100) if all(2**j > j**3 for j in range(i, 200))) == 10
    assert min(i for i in range(1, 100) if all(sp.factorial(j) > 2**j for j in range(i, 60))) == 4
    assert sp.factorial(4) == 24 and 2**4 == 16
    assert min(i for i in range(1, 100) if all(3**j < sp.factorial(j) for j in range(i, 80))) == 7
    assert min(i for i in range(1, 100) if all(sp.factorial(j) > 10**j for j in range(i, 80))) == 25
    # rapporti
    x = sp.symbols('x', positive=True)
    assert sp.limit(((n / (n + 1))**n), n, oo) == sp.exp(-1)
    assert sp.limit(((n + 1)**10 / n**10) / 2, n, oo) == sp.Rational(1, 2)
    assert sp.limit(3 / (n + 1), n, oo) == 0
    # rapporto per n! 2^n / n^n
    an = sp.factorial(n) * 2**n / n**n
    r = sp.simplify(sp.combsimp(an.subs(n, n + 1) / an))
    assert sp.simplify(r - 2 * (n / (n + 1))**n) == 0
    assert sp.limit(2 * (n / (n + 1))**n, n, oo) == 2 / sp.E and 2 / sp.E < 1
    R['rap_2e'] = L(2 / sp.E)
    R['rap_2e_dec'] = dec(2 / sp.E, 2)
    assert R['rap_2e_dec'] == '0{,}74'
    # 3^n n!/n^n : rapporto -> 3/e > 1
    bn = 3**n * sp.factorial(n) / n**n
    r = sp.simplify(sp.combsimp(bn.subs(n, n + 1) / bn))
    assert sp.simplify(r - 3 * (n / (n + 1))**n) == 0
    assert sp.limit(3 * (n / (n + 1))**n, n, oo) == 3 / sp.E and 3 / sp.E > 1
    R['rap_3e'] = L(3 / sp.E)
    assert dec(3 / sp.E, 2) == '1{,}10'
    R['rap_3e_dec'] = '1{,}10'
    # rapporto per 1/n, n
    assert sp.limit((1 / (n + 1)) / (1 / n), n, oo) == 1 and sp.limit((n + 1) / n, n, oo) == 1

    # --- Stirling: log n! ~ n log n  (controllo numerico su mpmath) ---
    for N in (10**3, 10**6):
        v = mp.loggamma(N + 1) / (N * mp.log(N))
        assert abs(v - 1) < 0.2 if N == 10**3 else abs(v - 1) < 0.1
    assert abs(mp.loggamma(10**9 + 1) / (10**9 * mp.log(10**9)) - 1) < 0.06
    # armonica ~ log n
    h = mp.harmonic(10**6)
    assert abs(h / mp.log(10**6) - 1) < 0.05

    # --- 1^infty: cos(1/n)^{n^2} ---
    c1 = sp.cos(1 / n)**(n**2)
    lim_ok(c1, sp.exp(-sp.Rational(1, 2)), ns=(10**3, 10**4), tol=1e-6)
    R['c_1inf'] = L(sp.exp(-sp.Rational(1, 2)))
    # ((n^2+1)/(n^2+n))^n -> e^{-1}
    c2 = ((n**2 + 1) / (n**2 + n))**n
    lim_ok(c2, sp.exp(-1))
    assert sp.simplify((n**2 + 1) / (n**2 + n) - 1 - (1 - n) / (n**2 + n)) == 0
    R['c2_1inf'] = L(sp.exp(-1))
    # (1+3/n)^n, e((n+1)/(n+3))^{2n}
    assert sp.simplify((n + 1) / (n + 3) - 1 + 2 / (n + 3)) == 0
    lim_ok(((n + 1) / (n + 3))**(2 * n), sp.exp(-4))
    R['e22'] = L(sp.exp(-4))
    R['e12'] = L(sp.exp(3))
    assert sp.limit((1 + 3 / n)**n, n, oo) == sp.exp(3)
    # c3 crocetta (1+2/n)^{3n}
    assert sp.limit((1 + 2 / n)**(3 * n), n, oo) == sp.exp(6)
    # procedure b log(1+a): n^2 * (-1/(2n^2))
    assert sp.limit(n**2 * sp.log(sp.cos(1 / n)), n, oo) == -sp.Rational(1, 2)

    # --- esempio A svolto ---
    A = sp.log(1 + 3 / n**2) * sp.atan(n) / (sp.sin(2 / n) * (sp.sqrt(1 + 1 / n) - 1))
    lim_ok(A, 3 * sp.pi / 2, ns=(10**4, 10**6), tol=1e-3)
    R['A'] = L(3 * sp.pi / 2)
    assert sp.limit(sp.atan(n), n, oo) == sp.pi / 2
    assert sp.limit((sp.sqrt(1 + 1 / n) - 1) * n, n, oo) == sp.Rational(1, 2)
    # esempio qq tuo: n(sqrt(1+4/n)-1) -> 2
    assert sp.limit(n * (sp.sqrt(1 + 4 / n) - 1), n, oo) == 2
    R['t1'] = '2'
    # sqrt(n^2+3n)-n -> 3/2
    assert sp.limit(sp.sqrt(n**2 + 3 * n) - n, n, oo) == sp.Rational(3, 2)
    R['t2'] = L(sp.Rational(3, 2))
    # n! 2^n/n^n -> 0
    lim_ok(an, 0, ns=(200, 400), tol=1e-20)
    # qq tuo: n^{10}/1.01^n? (non usato). ok.

    # --- esercizi ---
    # 0.1
    assert sp.limit(n * sp.sin(3 / n), n, oo) == 3
    R['e01'] = '3'
    # 0.2
    assert sp.limit(n**2 * (1 - sp.cos(1 / n)), n, oo) == sp.Rational(1, 2)
    R['e02'] = L(sp.Rational(1, 2))
    # 1.1
    assert sp.limit(n * sp.log(1 + 2 / n), n, oo) == 2
    R['e11'] = '2'
    # 1.3
    lim_ok((n**2 + n * sp.sin(n)) / (2 * n**2 + 1), sp.Rational(1, 2), ns=(10**6, 10**8))
    R['e13'] = L(sp.Rational(1, 2))
    # 2.1: (n^3 2^n + 3^n)/(3^n + n!) -> 0
    e21 = (n**3 * 2**n + 3**n) / (3**n + sp.factorial(n))
    f = sp.lambdify(n, e21, 'mpmath')
    assert abs(f(mp.mpf(300))) < 1e-30
    assert sp.limit((n**3 * 2**n) / 3**n, n, oo) == 0
    assert sp.limit(3**n / sp.factorial(n), n, oo) == 0
    assert sp.limit((n**3 * (sp.Rational(2, 3))**n), n, oo) == 0
    R['e21'] = '0'
    # 2.3: 3^n n!/n^n -> +oo : per lim rapporto > 1; controllo numerico
    g = lambda m: mp.mpf(3)**m * mp.factorial(m) / mp.mpf(m)**m
    assert g(1000) > g(500) > g(100) > g(50) > 1 and g(1000) > 10**10
    R['e23'] = r'+\infty'
    # 3.1: n^2+n ~ n^2
    # 3.2: sqrt(n) C(2n,n)/4^n -> 1/sqrt(pi)
    ce = sp.sqrt(n) * sp.binomial(2 * n, n) / 4**n
    f = sp.lambdify(n, ce, 'mpmath')
    for N in (10**3, 10**5):
        v = mp.sqrt(N) * mp.exp(mp.loggamma(2 * N + 1) - 2 * mp.loggamma(N + 1)) / mp.mpf(4)**N
        assert abs(v - 1 / mp.sqrt(mp.pi)) < 1e-4
    # stirling composto: (2n)!/(n!)^2 ~ 4^n / sqrt(pi n)
    st = lambda m: sp.exp(-m) * m**m * sp.sqrt(2 * sp.pi * m)
    comp = sp.simplify(st(2 * n) / st(n)**2)
    assert sp.simplify(comp - 4**n / sp.sqrt(sp.pi * n)) == 0
    R['e32'] = L(1 / sp.sqrt(sp.pi))
    # F.1: n^alpha (sqrt(n^2+1)-n) log(1+3/n)
    for al, att in [(1, 0), (2, sp.Rational(3, 2)), (3, oo), (sp.Rational(5, 2), oo)]:
        v = sp.limit(n**al * (sp.sqrt(n**2 + 1) - n) * sp.log(1 + 3 / n), n, oo)
        assert v == att, (al, v)
    assert sp.simplify(sp.sqrt(n**2 + 1) - n - 1 / (sp.sqrt(n**2 + 1) + n)) == 0
    assert sp.limit((sp.sqrt(n**2 + 1) - n) * 2 * n, n, oo) == 1
    R['F1_2'] = L(sp.Rational(3, 2))
    # F.2: (cbrt(1+2/n^3)-1) arctan n / (sin(1/n) log(1+1/n^2))
    F2 = ((1 + 2 / n**3)**sp.Rational(1, 3) - 1) * sp.atan(n) / (sp.sin(1 / n) * sp.log(1 + 1 / n**2))
    lim_ok(F2, sp.pi / 3, ns=(10**3, 10**5), tol=1e-3)
    R['F2'] = L(sp.pi / 3)
    # R.1: n + (-1)^n sqrt(n) -> +oo
    assert sp.limit(n - sp.sqrt(n), n, oo) == oo
    assert all(m + (-1)**m * math.sqrt(m) >= m - math.sqrt(m) for m in range(1, 1000))
    # crocette
    assert sp.limit(sp.log(1 + 3 / n) / sp.sin(2 / n), n, oo) == sp.Rational(3, 2)
    assert sp.limit(sp.log(n) / sp.sqrt(n), n, oo) == 0
    assert sp.limit(sp.factorial(n) / 2**n, n, oo) == oo
    assert sp.limit(2**n / n**10, n, oo) == oo
    # 3.1: e^{n^2+n} / e^{n^2}
    # 1.2 log n! ~ n log n: log(e^{-n} n^n sqrt(2 pi n)) / (n log n)
    ln_ = -n + n * sp.log(n) + sp.log(2 * sp.pi * n) / 2
    assert sp.limit(ln_ / (n * sp.log(n)), n, oo) == 1
    return R
