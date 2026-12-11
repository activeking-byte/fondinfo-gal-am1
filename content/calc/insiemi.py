"""Tappa 1: numeri reali, disequazioni, estremi, induzione. Ogni risultato mostrato e' verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

x = sp.symbols('x', real=True)
a = sp.symbols('a', real=True)
n = sp.symbols('n', integer=True, positive=True)
k = sp.symbols('k', integer=True, positive=True)
R_ = sp.S.Reals
I = sp.Interval


def sol(cond, dominio=R_):
    return sp.solveset(cond, x, dominio)


def calc():
    R = {}

    # ---------- numeri: razionali, periodici, sqrt(2) ----------
    assert sp.Rational(1, 4) == sp.Rational(25, 100)
    assert sp.nsimplify(0.333333333333, rational=False) != 0
    assert sp.Rational(1, 7).evalf(14).__str__().startswith('0.14285714285714')
    # 0,999... = 1 : somma della serie geometrica 9/10 + 9/100 + ...
    assert sp.summation(9 * sp.Rational(1, 10)**k, (k, 1, sp.oo)) == 1
    s2 = sp.sqrt(2)
    assert s2.is_irrational is True
    assert sp.Rational(141, 100)**2 < 2 < sp.Rational(142, 100)**2
    assert sp.Rational(1414, 1000)**2 < 2 < sp.Rational(1415, 1000)**2
    R['q141'], R['q142'] = dec(1.41**2, 4), dec(1.42**2, 4)           # 1,9881  2,0164
    assert (R['q141'], R['q142']) == ('1{,}9881', '2{,}0164')
    # parita': p dispari => p^2 dispari
    kk = sp.symbols('kk', integer=True)
    assert sp.expand((2 * kk + 1)**2 - (2 * (2 * kk**2 + 2 * kk) + 1)) == 0
    # p^2 = 2 q^2 con p = 2m  => q^2 = 2 m^2
    m_ = sp.symbols('m')
    assert sp.expand((2 * m_)**2 / 2 - 2 * m_**2) == 0
    # nessuna soluzione di p^2 = 2 q^2 in interi positivi piccoli
    assert not any(p * p == 2 * q * q for p in range(1, 400) for q in range(1, 400))
    # sqrt(3) irrazionale e (3+sqrt3)/2 irrazionale
    assert sp.sqrt(3).is_irrational is True and ((3 + sp.sqrt(3)) / 2).is_irrational is True
    # 1/(x) per l'esempio sul periodo: nessun numero in A=(0,1) e' il piu' grande: (x+1)/2 > x
    assert sp.simplify((x + 1) / 2 - x - (1 - x) / 2) == 0
    assert sp.solveset(sp.Rational(1, 2) * (x + 1) > x, x, I.open(0, 1)) == I.open(0, 1)

    # ---------- valore assoluto ----------
    assert sol(sp.Abs(x - 3) < 2) == I.open(1, 5)
    assert sol(sp.Abs(x - 3) > 2) == sp.Union(I.open(-sp.oo, 1), I.open(5, sp.oo))
    assert sol(sp.Abs(x + 1) <= 3) == I(-4, 2)
    assert sp.sqrt((-3)**2) == 3 == abs(-3)
    # triangolare: esempio numerico x=-3, y=2
    assert abs(-3 + 2) == 1 and abs(-3) + abs(2) == 5
    assert abs(abs(-3) - abs(2)) == 1 and abs(-3 - 2) == 5
    # (|a|-|b|) <= |a-b| e |x-z| <= |x-y|+|y-z| verificati su una griglia
    g = [sp.Rational(i, 2) for i in range(-8, 9)]
    assert all(abs(p + q) <= abs(p) + abs(q) for p in g for q in g)
    assert all(abs(abs(p) - abs(q)) <= abs(p - q) for p in g for q in g)
    assert all(abs(p - r) <= abs(p - q) + abs(q - r) for p in g for q in g for r in g)
    # uguaglianza nella triangolare solo a segno concorde
    assert all((abs(p + q) == abs(p) + abs(q)) == (p * q >= 0) for p in g for q in g)
    # |2x-1| >= |x+3|  <=>  (2x-1)^2 >= (x+3)^2
    assert sp.factor((2 * x - 1)**2 - (x + 3)**2) == (x - 4) * (3 * x + 2)
    s_abs = sol(sp.Abs(2 * x - 1) >= sp.Abs(x + 3))
    assert s_abs == sp.Union(I(-sp.oo, -sp.Rational(2, 3)), I(4, sp.oo))
    R['abs_sol'] = L(s_abs)

    # ---------- regole per le disequazioni ----------
    assert sp.Rational(1, 2)**3 < sp.Rational(1, 2)**2 and 3 > 2
    assert (-3 < 2) and ((-3)**2 > 2**2)
    R['mezzo3'], R['mezzo2'] = L(sp.Rational(1, 8)), L(sp.Rational(1, 4))
    # fratta 1/(x-1) > 2  non equivale a 1 > 2(x-1)
    assert sol(1 / (x - 1) > 2) == I.open(1, sp.Rational(3, 2))
    assert sol(1 > 2 * (x - 1)) == I.open(-sp.oo, sp.Rational(3, 2))
    # parabola
    assert sol(x**2 - x - 6 > 0) == sp.Union(I.open(-sp.oo, -2), I.open(3, sp.oo))

    # ---------- esempio svolto 1: sqrt(3-2x-x^2) > x+1 ----------
    assert sol(3 - 2 * x - x**2 >= 0) == I(-3, 1)
    assert sol(sp.sqrt(3 - 2 * x - x**2) > x + 1, R_) == I.Ropen(-3, -1 + sp.sqrt(2))
    caso1 = I(-3, 1).intersect(I.open(-sp.oo, -1))            # x+1<0
    assert caso1 == I.Ropen(-3, -1)
    # x>=-1 : 3-2x-x^2 > (x+1)^2  <=>  x^2+2x-1 < 0
    assert sp.expand((3 - 2 * x - x**2) - (x + 1)**2 + 2 * (x**2 + 2 * x - 1)) == 0
    assert sol(x**2 + 2 * x - 1 < 0) == I.open(-1 - sp.sqrt(2), -1 + sp.sqrt(2))
    caso2 = I(-1, 1).intersect(I.open(-1 - sp.sqrt(2), -1 + sp.sqrt(2)))
    assert caso2 == I.Ropen(-1, -1 + sp.sqrt(2))
    assert caso1.union(caso2) == I.Ropen(-3, -1 + sp.sqrt(2))
    R['e1_sol'] = L(I.Ropen(-3, -1 + sp.sqrt(2)))
    R['e1_x'] = L(-1 + sp.sqrt(2))
    R['e1_dec'] = dec(math.sqrt(2) - 1)                         # 0,414
    assert R['e1_dec'] == '0{,}414'
    R['e1_r1'] = L(-1 - sp.sqrt(2))

    # ---------- esempio svolto 2: log_{1/3}(x^2-3) / (3^x - 1/sqrt3) > 0 ----------
    f2 = sp.log(x**2 - 3) / (-sp.log(3)) / (3**x - 1 / sp.sqrt(3))        # log_{1/3}(t) = -log t/log 3
    assert sp.simplify(sp.log(x**2 - 3, sp.Rational(1, 3)) - sp.log(x**2 - 3) / (-sp.log(3))) == 0
    assert sol(x**2 - 3 > 0) == sp.Union(I.open(-sp.oo, -sp.sqrt(3)), I.open(sp.sqrt(3), sp.oo))
    assert sol(x**2 - 3 < 1) == I.open(-2, 2)                                  # numeratore > 0
    assert sol(x**2 - 3 > 1) == sp.Union(I.open(-sp.oo, -2), I.open(2, sp.oo))   # numeratore < 0
    assert sp.simplify(3**sp.Rational(-1, 2) - 1 / sp.sqrt(3)) == 0
    d_ = sol(3**x > 1 / sp.sqrt(3))                                              # denominatore > 0
    assert d_.end == sp.oo and abs(sp.N(d_.start, 30) + sp.Rational(1, 2)) < 1e-25
    s2_ = sp.Union(I.open(-sp.oo, -2), I.open(sp.sqrt(3), 2))
    assert sol(sp.log(x**2 - 3, sp.Rational(1, 3)) / (3**x - 1 / sp.sqrt(3)) > 0) == s2_
    # controllo puntuale con numeri
    for t, atteso in [(-3, True), (-2.5, True), (-1.9, False), (1.5, False), (1.8, True), (1.99, True), (2.5, False), (2, False)]:
        if t * t - 3 > 0:
            v = float(sp.N(sp.log(t * t - 3, sp.Rational(1, 3)) / (3**sp.Float(t) - 1 / math.sqrt(3))))
            assert (v > 0) == atteso, (t, v)
    R['e2_sol'] = L(s2_)
    R['e2_s3'] = L(sp.sqrt(3))
    R['e2_dec'] = dec(math.sqrt(3))
    assert R['e2_dec'] == '1{,}732'

    # ---------- estremi: S = {1 - 1/n} ----------
    assert all(1 - sp.Rational(1, i) < 1 for i in range(1, 300))
    assert min(1 - sp.Rational(1, i) for i in range(1, 300)) == 0
    assert sp.limit(1 - 1 / n, n, sp.oo) == 1
    assert sol(1 - 1 / sp.Symbol('t', positive=True) > 1 - sp.Rational(1, 100), I(1, 10**4)) is not None
    # per eps = 1/100: n > 100 basta
    assert 1 - sp.Rational(1, 101) > 1 - sp.Rational(1, 100)
    R['sup_eps_N'] = '100'

    # ---------- Es.1: S = {a : log(x^2+2ax+3a) definita per ogni x} ----------
    q = x**2 + 2 * a * x + 3 * a
    disc = sp.discriminant(q, x)
    assert sp.expand(disc - 4 * (a**2 - 3 * a)) == 0
    Sa = sp.solveset(sp.Lt(a**2 - 3 * a, 0), a, R_)
    assert Sa == I.open(0, 3)
    for av in [sp.Rational(1, 10), 1, 2, sp.Rational(29, 10)]:
        assert all(q.subs(a, av).subs(x, t) > 0 for t in [sp.Rational(i, 4) for i in range(-40, 41)])
    for av in [0, 3, -1, 4]:
        assert any(q.subs(a, av).subs(x, t) <= 0 for t in [sp.Rational(i, 4) for i in range(-40, 41)])
    R['s1_D'] = L(4 * (a**2 - 3 * a))
    R['s1_sol'] = L(Sa)
    # variante con radice: >= 0 per ogni x  =>  [0,3]
    assert sp.solveset(sp.Le(a**2 - 3 * a, 0), a, R_) == I(0, 3)

    # ---------- Es.2: S = {x in Q : x >= 0, x^2 - 3 <= (3-x)(x+sqrt3)} ----------
    s3 = sp.sqrt(3)
    assert sp.factor(x**2 - 3, extension=s3) == (x - s3) * (x + s3)
    assert sp.expand((x - s3) - (3 - x) - (2 * x - 3 - s3)) == 0
    ss = (3 + s3) / 2
    assert sp.expand((x**2 - 3) - (3 - x) * (x + s3) - (x + s3) * (2 * x - 3 - s3)) == 0
    assert sol((x + s3) * (2 * x - 3 - s3) <= 0) == I(-s3, ss)
    Sr = I(-s3, ss).intersect(I(0, sp.oo))
    assert Sr == I(0, ss)
    assert sp.solve(2 * x - 3 - s3, x) == [ss]
    assert sp.simplify(2 * ss - 3 - s3) == 0
    R['s2_sup'] = L(ss)
    R['s2_dec'] = dec(float(ss))
    assert R['s2_dec'] == '2{,}366'
    assert ss.is_irrational is True

    # ---------- induzione ----------
    j = sp.symbols('j', integer=True, positive=True)
    assert sp.simplify(sp.summation(j, (j, 1, n)) - n * (n + 1) / 2) == 0
    assert sp.simplify(n * (n + 1) / 2 + (n + 1) - (n + 1) * (n + 2) / 2) == 0
    q_ = sp.symbols('q')
    assert sp.simplify((1 - q_**(n + 1)) / (1 - q_) + q_**(n + 1) - (1 - q_**(n + 2)) / (1 - q_)) == 0
    assert sp.expand((1 - q_) * (1 + q_ + q_**2 + q_**3) - (1 - q_**4)) == 0
    # n^2+n+1 pari: passo vero, base falsa
    assert all((i * i + i + 1) % 2 == 1 for i in range(0, 50))
    assert all(((i + 1)**2 + (i + 1) + 1 - (i * i + i + 1)) % 2 == 0 for i in range(0, 50))
    # somma dei quadrati (Vedere)
    sq = n * (n + 1) * (2 * n + 1) / 6
    assert sp.simplify(sp.summation(j**2, (j, 1, n)) - sq) == 0
    assert sp.factor(sq + (n + 1)**2 - (n + 1) * (n + 2) * (2 * n + 3) / 6) == 0
    assert sp.expand(n * (2 * n + 1) + 6 * (n + 1) - (2 * n**2 + 7 * n + 6)) == 0
    assert sp.factor(2 * n**2 + 7 * n + 6) == (n + 2) * (2 * n + 3)
    R['somma_q'] = L(sq)
    R['somma_q5'] = str(sp.summation(j**2, (j, 1, 5)))
    assert R['somma_q5'] == '55' and sq.subs(n, 5) == 55
    # Bernoulli
    assert all((1 + xv)**nv >= 1 + nv * xv for xv in [sp.Rational(i, 4) for i in range(-4, 40)] for nv in range(0, 12))
    assert (1 + (-4))**3 < 1 + 3 * (-4)                       # x<-1: la disuguaglianza puo' fallire
    R['bern_c1'], R['bern_c2'] = str((1 - 4)**3), str(1 + 3 * (-4))
    assert (R['bern_c1'], R['bern_c2']) == ('-27', '-11')
    assert sp.expand((1 + n * x) * (1 + x) - (1 + (n + 1) * x + n * x**2)) == 0
    assert sp.Rational(101, 100)**100 >= 2 and 1 + 100 * sp.Rational(1, 100) == 2
    assert all((1 + sp.Rational(1, i))**i >= 2 for i in range(1, 60))
    assert sp.Rational(3, 1)**2 > 2 and (1 + 1)**1 == 2
    R['bern_1001'] = dec(float(sp.Rational(101, 100)**100), 3)
    assert R['bern_1001'] == '2{,}705'
    # (-1)^n * n/(n+1) non serve; esempio sum 2k-1
    assert sp.simplify(sp.summation(2 * j - 1, (j, 1, n)) - n**2) == 0
    assert sp.expand(n**2 + (2 * (n + 1) - 1) - (n + 1)**2) == 0
    # sum k*k! = (n+1)! - 1
    assert all(sum(i * sp.factorial(i) for i in range(1, nv + 1)) == sp.factorial(nv + 1) - 1 for nv in range(1, 15))
    assert sp.expand_func(sp.factorial(n + 1) - 1 + (n + 1) * sp.factorial(n + 1) - (sp.factorial(n + 2) - 1)).simplify() == 0

    # ---------- esercizi ----------
    # 0.1 sup (-1,3] = 3 ; 0.2 |x-2|<3
    assert sol(sp.Abs(x - 2) < 3) == I.open(-1, 5)
    # 1.1
    assert sol(x**2 - 5 * x + 6 <= 0) == I(2, 3)
    # 1.2
    assert sol(sp.Abs(3 * x - 2) < 4) == I.open(-sp.Rational(2, 3), 2)
    # 1.3 S=(-2,5] U {7}
    # 2.1
    f21 = (x + 3) / (x - 1) - 2 / (x + 1)
    assert sp.factor(sp.together(f21 - 1)) == sp.factor(2 * (x + 3) / ((x - 1) * (x + 1)))
    s21 = sol(f21 <= 1)
    assert s21 == sp.Union(I(-sp.oo, -3), I.open(-1, 1))
    R['e21'] = L(s21)
    # 2.2 = s_abs (esempio nel testo)
    # 2.3 {a: a x^2 + 2x + a > 0 per ogni x} = (1,+oo)
    for av in [2, sp.Rational(3, 2), 5]:
        assert all((av * t**2 + 2 * t + av) > 0 for t in [sp.Rational(i, 8) for i in range(-60, 61)])
    for av in [1, 0, sp.Rational(1, 2), -2]:
        assert any((av * t**2 + 2 * t + av) <= 0 for t in [sp.Rational(i, 8) for i in range(-60, 61)])
    assert sp.expand(sp.discriminant(a * x**2 + 2 * x + a, x) - 4 * (1 - a**2)) == 0
    assert sp.solveset(a > 0, a, R_).intersect(sp.solveset(1 - a**2 < 0, a, R_)) == I.open(1, sp.oo)
    # 3.1 x-1 > sqrt(5-x)
    s31 = sol(x - 1 > sp.sqrt(5 - x))
    assert s31 == I.Lopen((1 + sp.sqrt(17)) / 2, 5)
    assert sol(x**2 - x - 4 > 0) == sp.Union(I.open(-sp.oo, (1 - sp.sqrt(17)) / 2), I.open((1 + sp.sqrt(17)) / 2, sp.oo))
    assert (1 + math.sqrt(17)) / 2 > 2.56 and (1 + math.sqrt(17)) / 2 < 2.57
    R['e31'] = L(s31)
    R['e31_r'] = L((1 + sp.sqrt(17)) / 2)
    # 3.2 |x^2-4| < 3x
    s32 = sol(sp.Abs(x**2 - 4) < 3 * x)
    assert s32 == I.open(1, 4)
    assert sol(x**2 - 4 < 3 * x) == I.open(-1, 4) and sol(x**2 - 4 > -3 * x) == sp.Union(I.open(-sp.oo, -4), I.open(1, sp.oo))
    # 3.4 S = {n/(n+2)}
    assert sp.simplify(n / (n + 2) - (1 - 2 / (n + 2))) == 0
    assert min(sp.Rational(i, i + 2) for i in range(1, 500)) == sp.Rational(1, 3)
    assert all(sp.Rational(i, i + 2) < 1 for i in range(1, 500))
    assert sp.Rational(2, 2 + 199) < sp.Rational(1, 100) and sp.Rational(2, 2 + 198) == sp.Rational(1, 100)
    R['e34_min'] = L(sp.Rational(1, 3))
    # F.1: log2(x+3)/(|x|-2) <= 0
    fF = sp.log(x + 3, 2) / (sp.Abs(x) - 2)
    SF = sp.Union(I.open(-3, -2), I.open(-2, 2))
    chk = lambda t: (sp.log(t + 3, 2) / (abs(t) - 2))
    for t in [sp.Rational(i, 4) for i in range(-11, 20)]:
        if t == -2 or t == 2 or t <= -3:
            continue
        assert (chk(t) <= 0) == (t in SF), t
    assert sp.log(1, 2) == 0 and (sp.log(2 + 3 - 4, 2) == 0)
    assert sol(x + 3 <= 1, I.open(-3, sp.oo)) == I.Lopen(-3, -2)
    assert sol(x + 3 > 1) == I.open(-2, sp.oo)
    assert sol(sp.Abs(x) > 2) == sp.Union(I.open(-sp.oo, -2), I.open(2, sp.oo))
    assert sol(sp.Abs(x) < 2) == I.open(-2, 2)
    # T = S ∩ (-oo, 1] = (-3,-2) U (-2,1]
    TF = SF.intersect(I(-sp.oo, 1))
    assert TF == sp.Union(I.open(-3, -2), I.Lopen(-2, 1))
    # F.2 (1+1/n)^n >= 2, minimo 2 in n=1
    assert (1 + sp.Rational(1, 1))**1 == 2
    assert all((1 + sp.Rational(1, i))**i > 2 for i in range(2, 100))
    R['f2_a2'] = L((1 + sp.Rational(1, 2))**2)
    R['f2_a3'] = L((1 + sp.Rational(1, 3))**3)
    assert R['f2_a2'] == '\\frac{9}{4}' and R['f2_a3'] == '\\frac{64}{27}'
    # R.1 2^{2x} - 3*2^x + 2 < 0
    sR = sol(sp.Lt(4**x - 3 * 2**x + 2, 0))
    assert sR == I.open(0, 1)
    t_ = sp.symbols('t')
    assert sp.factor(t_**2 - 3 * t_ + 2) == (t_ - 1) * (t_ - 2)
    # crocette
    # c2: sqrt(x+2) > x  -> [-2,2)
    assert sol(sp.sqrt(x + 2) > x) == I.Ropen(-2, 2)
    # c3: |x-1| <= 3
    assert sol(sp.Abs(x - 1) <= 3) == I(-2, 4)
    # c6: S = {1+(-1)^n/n}
    Sv = [1 + sp.Rational((-1)**i, i) for i in range(1, 400)]
    assert max(Sv) == sp.Rational(3, 2) and min(Sv) == 0
    assert Sv[0] == 0 and Sv[1] == sp.Rational(3, 2)
    assert all(v < 1 for v in Sv[2::2]) and all(v > 1 for v in Sv[1::2])
    # c1: (0,1) U {2}: nessun calcolo; c5: sup in R di {q^2<2} e' sqrt2
    assert sol(x**2 < 2) == I.open(-s2, s2)
    # e4: razionali che approssimano sqrt2 per difetto 1,1.4,1.41,...
    ap = [sp.Rational(int(math.floor(math.sqrt(2) * 10**d)), 10**d) for d in range(0, 8)]
    assert all(r**2 < 2 for r in ap) and all(ap[i] < ap[i + 1] for i in range(7))
    return R
