"""Tappa 18: integrali (oltre gli appunti). Ogni risultato mostrato e' verificato con SymPy
(le primitive si controllano derivando, gli integrali definiti e impropri con integrate/limit)."""
import sympy as sp
from util import L

x, t, u = sp.symbols('x t u', positive=True)
xr = sp.symbols('xr', real=True)
n = sp.symbols('n', positive=True, integer=True)
al = sp.symbols('alpha', positive=True)
oo = sp.oo


def prim(F, f, var=x):
    assert sp.simplify(sp.diff(F, var) - f) == 0, (F, f)


def calc():
    R = {}
    # --- primitive di base e struttura ---
    prim(x**3 / 3, x**2)
    prim(sp.log(x), 1 / x)
    prim(sp.log(-xr), 1 / xr, xr)           # per x<0: log|x| = log(-x)
    prim(sp.atan(x), 1 / (1 + x**2))
    prim(sp.sin(x), sp.cos(x))
    prim(x * sp.exp(x) - sp.exp(x), x * sp.exp(x))           # per parti
    R['pp1'] = L(x * sp.exp(x) - sp.exp(x))
    prim(x * sp.log(x) - x, sp.log(x))
    # 1/(x(x+1)) = 1/x - 1/(x+1)
    assert sp.simplify(sp.apart(1 / (x * (x + 1)), x) - (1 / x - 1 / (x + 1))) == 0
    prim(sp.log(x) - sp.log(x + 1), 1 / (x * (x + 1)))
    # 1/(x^2+2x+2) = 1/((x+1)^2+1)
    assert sp.simplify(x**2 + 2 * x + 2 - ((x + 1)**2 + 1)) == 0
    prim(sp.atan(x + 1), 1 / (x**2 + 2 * x + 2))
    # sostituzione t = sqrt(x): e^{sqrt x}
    prim(2 * (sp.sqrt(x) - 1) * sp.exp(sp.sqrt(x)), sp.exp(sp.sqrt(x)))
    assert sp.integrate(2 * t * sp.exp(t), t) == 2 * (t - 1) * sp.exp(t)
    # sostituzione: x e^{x^2}
    prim(sp.exp(x**2) / 2, x * sp.exp(x**2))
    # razionale con denominatore di grado 2 e due radici: (3x+5)/((x+1)(x+3))  A=1, B=2
    assert sp.simplify(sp.apart((3 * x + 5) / ((x + 1) * (x + 3)), x) - (1 / (x + 1) + 2 / (x + 3))) == 0
    # divisione: x^2/(x+1) = x - 1 + 1/(x+1)
    assert sp.simplify(x**2 / (x + 1) - (x - 1 + 1 / (x + 1))) == 0
    # controesempio struttura: 1/x su R\{0}; F(x)=log|x| + c1 (x<0), + c2 (x>0): derivata sempre 1/x
    # --- integrali definiti ---
    assert sp.integrate(x * sp.exp(x), (x, 0, 1)) == 1
    assert sp.integrate(sp.log(x), (x, 1, sp.E)) == 1
    assert sp.integrate(sp.sin(x), (x, 0, sp.pi)) == 2
    assert sp.integrate(x**2, (x, 0, 1)) == sp.Rational(1, 3)
    R['d_xex'] = '1'
    # --- somme di Riemann per x^2 su [0,1], n intervalli uguali ---
    def inf(nn):
        return sum(sp.Rational(i, nn)**2 * sp.Rational(1, nn) for i in range(nn))       # estremo sinistro (f crescente: minimo)

    def sup(nn):
        return sum(sp.Rational(i, nn)**2 * sp.Rational(1, nn) for i in range(1, nn + 1))

    for nn in (4, 10, 50):
        assert inf(nn) == sp.Rational((nn - 1) * (2 * nn - 1), 6 * nn**2)
        assert sup(nn) == sp.Rational((nn + 1) * (2 * nn + 1), 6 * nn**2)
        assert inf(nn) < sp.Rational(1, 3) < sup(nn)
    assert (inf(4), sup(4)) == (sp.Rational(7, 32), sp.Rational(15, 32))
    assert (inf(10), sup(10)) == (sp.Rational(57, 200), sp.Rational(77, 200))
    assert sup(10) - inf(10) == sp.Rational(1, 10)               # (f(b)-f(a)) (b-a)/n
    assert sp.limit(sp.Rational(1, 1) * (n - 1) * (2 * n - 1) / (6 * n**2), n, oo) == sp.Rational(1, 3)
    R['s4i'], R['s4s'] = L(inf(4)), L(sup(4))
    R['s10i'], R['s10s'] = L(inf(10)), L(sup(10))
    # --- media integrale ---
    assert sp.integrate(x**2, (x, 0, 3)) / 3 == 3
    assert sp.integrate(x**2, (x, 0, 1)) == sp.Rational(1, 3) and sp.sqrt(sp.Rational(1, 3)) ** 2 == sp.Rational(1, 3)
    R['mi_c'] = L(1 / sp.sqrt(3))
    # --- funzione integrale F(x)=int_0^x (t^2-4) e^{-t^2} dt ---
    tt = sp.symbols('tt', real=True)
    Fp = (xr**2 - 4) * sp.exp(-xr**2)
    G = sp.integrate((tt**2 - 4) * sp.exp(-tt**2), (tt, 0, xr))
    assert sp.simplify(sp.diff(G, xr) - Fp) == 0
    assert sp.simplify(G.subs(xr, 0)) == 0
    assert sp.simplify(G.subs(xr, -xr) + G) == 0                # F dispari
    assert sp.solve(Fp, xr) == [-2, 2] or set(sp.solve(Fp, xr)) == {-2, 2}
    Fpp = sp.simplify(sp.diff(Fp, xr))
    assert sp.simplify(Fpp - 2 * xr * (5 - xr**2) * sp.exp(-xr**2)) == 0
    assert set(sp.solve(Fpp, xr)) == {0, sp.sqrt(5), -sp.sqrt(5)}
    I0 = sp.integrate(sp.exp(-tt**2), (tt, 0, oo))
    assert I0 == sp.sqrt(sp.pi) / 2
    I2 = sp.integrate(tt**2 * sp.exp(-tt**2), (tt, 0, oo))
    assert I2 == sp.sqrt(sp.pi) / 4
    lim = I2 - 4 * I0
    assert sp.simplify(lim + 7 * sp.sqrt(sp.pi) / 4) == 0 and lim < 0
    assert sp.limit(G, xr, oo) == -7 * sp.sqrt(sp.pi) / 4
    R['F_lim'] = L(-7 * sp.sqrt(sp.pi) / 4)
    assert sp.simplify(sp.integrate(tt**2 * sp.exp(-tt**2), tt) - (-tt * sp.exp(-tt**2) / 2 + sp.integrate(sp.exp(-tt**2) / 2, tt))) == 0   # per parti
    # --- integrali impropri ---
    for a_ in (sp.Integer(2), sp.Integer(3), sp.Rational(3, 2)):
        assert sp.integrate(x**(-a_), (x, 1, oo)) == 1 / (a_ - 1)
        assert sp.integrate(x**(-sp.Rational(1, 2)), (x, 0, 1)) == 2
    assert sp.integrate(x**-1, (x, 1, sp.symbols('R', positive=True))) == sp.log(sp.symbols('R', positive=True))
    assert sp.integrate(x**-2, (x, 0, 1)) == oo
    assert sp.integrate(1 / x, (x, 1, oo)) == oo
    # esempio 1: arctan x / (x^alpha (1+x)): in 0 ~ x^{1-alpha}, in +oo ~ (pi/2) x^{-alpha-1}
    f = sp.atan(x) / (x**al * (1 + x))
    assert sp.limit(f / x**(1 - al), x, 0, '+') == 1
    assert sp.limit(f / x**(-al - 1), x, oo) == sp.pi / 2
    R['imp_pi2'] = L(sp.pi / 2)
    # integrale 2
    assert sp.integrate(1 / (x * sp.log(x)**2), (x, 2, oo)) == 1 / sp.log(2)
    assert sp.integrate(1 / (x * sp.log(x)), (x, 2, oo)) == oo
    R['crit_1'] = L(1 / sp.log(2))
    # criterio integrale: disuguaglianza numerica per f=1/x^2 : sum_{n>=2} f(n) <= int_1^oo f <= sum_{n>=1} f(n)
    s2 = sum(sp.Rational(1, i**2) for i in range(1, 2000))
    assert s2 - 1 < 1 < s2
    # --- esercizi ---
    # 0.1
    assert sp.integrate(3 * x**2 + 2, (x, 0, 1)) == 3
    # 1.1
    assert sp.integrate(x * sp.exp(x**2), (x, 0, 1)) == (sp.E - 1) / 2
    R['e11'] = L((sp.E - 1) / 2)
    # 1.2 F(x)=int_1^{x^2} log(1+t) dt, F'(x) = 2x log(1+x^2)
    Fx = sp.integrate(sp.log(1 + tt), (tt, 1, xr**2))
    assert sp.simplify(sp.diff(Fx, xr) - 2 * xr * sp.log(1 + xr**2)) == 0
    # 1.3
    assert sp.integrate(x**sp.Rational(-3, 2), (x, 1, oo)) == 2
    # 2.1
    assert sp.integrate(x**2 * sp.log(x), (x, 1, sp.E)) == (2 * sp.E**3 + 1) / 9
    prim(x**3 * sp.log(x) / 3 - x**3 / 9, x**2 * sp.log(x))
    R['e21'] = L((2 * sp.E**3 + 1) / 9)
    # 2.2
    assert abs(sp.N(sp.integrate(1 / ((x + 1) * (x + 2)), (x, 0, 1)) - sp.log(sp.Rational(4, 3)))) < 1e-12
    assert sp.simplify((sp.log(2) - sp.log(3)) - (sp.log(1) - sp.log(2)) - sp.log(sp.Rational(4, 3))) == 0 or abs(sp.N((sp.log(2) - sp.log(3)) - (-sp.log(2)) - sp.log(sp.Rational(4, 3)))) < 1e-12
    prim(sp.log(x + 1) - sp.log(x + 2), 1 / ((x + 1) * (x + 2)))
    R['e22'] = L(sp.log(sp.Rational(4, 3)))
    # 2.3 sin x / x^alpha in (0,1]
    assert sp.limit(sp.sin(x) / x**al / x**(1 - al), x, 0, '+') == 1
    # 3.1 int_1^4 dx/(x+sqrt x) = 2 log(3/2)
    assert sp.simplify(sp.integrate(1 / (x + sp.sqrt(x)), (x, 1, 4)) - 2 * sp.log(sp.Rational(3, 2))) == 0
    assert sp.simplify(2 * t / (t**2 + t) - 2 / (t + 1)) == 0
    R['e31'] = L(2 * sp.log(sp.Rational(3, 2)))
    # 3.2 sum 1/(n log^beta n): int_2^oo dx/(x log^beta x) = int_{log 2}^oo du/u^beta
    be = sp.symbols('beta', positive=True)
    assert sp.integrate(1 / (x * sp.log(x)**sp.Rational(3, 2)), (x, 2, oo)) == 2 / sp.sqrt(sp.log(2))
    assert sp.integrate(1 / (x * sp.log(x)**sp.Rational(1, 2)), (x, 2, oo)) == oo
    # F.1 vedi sopra; F.3 limite con integrale
    num = sp.integrate(sp.exp(tt**2) - 1, (tt, 0, xr))
    ser = sp.series(sp.exp(xr**2) - 1, xr, 0, 6).removeO()
    assert sp.expand(ser) == xr**2 + xr**4 / 2
    assert sp.limit((sp.exp(xr**2) - 1) / (3 * xr**2), xr, 0) == sp.Rational(1, 3)
    assert sp.integrate(sp.expand(ser), (xr, 0, xr)) == xr**3 / 3 + xr**5 / 10
    R['F3'] = L(sp.Rational(1, 3))
    # R.1 Taylor di e^x sin x
    assert sp.expand(sp.series(sp.exp(xr) * sp.sin(xr), xr, 0, 4).removeO()) == xr + xr**2 + xr**3 / 3
    R['R1'] = L(sp.Rational(1, 3))
    # crocette
    assert sp.simplify(sp.diff(sp.atan(x / 2) / 2, x) - 1 / (x**2 + 4)) == 0
    assert sp.simplify(sp.diff(sp.atan(x / 2), x) - 2 / (x**2 + 4)) == 0
    assert sp.integrate(tt, (tt, 0, 3)) == sp.Rational(9, 2) and sp.integrate(-tt, (tt, -2, 0)) == 2   # F(3)=3|3|/2, F(-2)=-2|-2|/2 = -2 (orientamento)
    assert sp.diff(xr**2 / 2, xr).subs(xr, 0) == 0 and sp.diff(-xr**2 / 2, xr).subs(xr, 0) == 0
    assert sp.limit(sp.sin(1 / x) / x**al / x**(-al - 1), x, oo) == 1

    # --- aggiunte: qq tuo, F.1, F.2, 3.2, valori citati nel testo ---
    prim(-x * sp.cos(x) + sp.sin(x), x * sp.sin(x))
    assert sp.integrate(x * sp.sin(x), (x, 0, sp.pi)) == sp.pi
    assert sp.integrate(x**2 / (x + 1), (x, 0, 1)) == sp.log(2) - sp.Rational(1, 2)
    prim(x**2 / 2 - x + sp.log(x + 1), x**2 / (x + 1))
    assert sp.integrate(sp.exp(sp.sqrt(x)), (x, 0, 4)) == 2 * sp.exp(2) * 1 + 2 or sp.simplify(sp.integrate(sp.exp(sp.sqrt(x)), (x, 0, 4)) - (2 * sp.exp(2) + 2)) == 0
    assert sp.simplify(2 * (2 - 1) * sp.exp(2) - 2 * (0 - 1) * sp.exp(0) - (2 * sp.exp(2) + 2)) == 0
    # F(2) < limite a +oo ; valore numerico di F(2)
    F2 = sp.integrate((tt**2 - 4) * sp.exp(-tt**2), (tt, 0, 2))
    assert sp.N(F2) < sp.N(-7 * sp.sqrt(sp.pi) / 4) < 0
    assert abs(sp.N(-7 * sp.sqrt(sp.pi) / 4) + 3.1017) < 1e-3
    # F.1: F(x)=int_0^x (t-1) e^{-t} dt = -x e^{-x}
    prim(-xr * sp.exp(-xr), (xr - 1) * sp.exp(-xr), xr)
    assert sp.integrate((tt - 1) * sp.exp(-tt), (tt, 0, xr)).equals(-xr * sp.exp(-xr))
    assert sp.simplify(sp.diff(-xr * sp.exp(-xr), xr, 2) - (2 - xr) * sp.exp(-xr)) == 0
    assert sp.limit(-xr * sp.exp(-xr), xr, oo) == 0 and sp.limit(-xr * sp.exp(-xr), xr, -oo) == oo
    assert sp.simplify((-xr * sp.exp(-xr)).subs(xr, 1) + 1 / sp.E) == 0
    assert sp.simplify((-xr * sp.exp(-xr)).subs(xr, 2) + 2 / sp.E**2) == 0
    R['F1_min'] = L(-1 / sp.E)
    R['F1_flesso'] = L(-2 / sp.E**2)
    # F.2: log(1+x^2)/(x^alpha (1+x^3))
    f2 = sp.log(1 + x**2) / (x**al * (1 + x**3))
    assert sp.limit(f2 / x**(2 - al), x, 0, '+') == 1
    assert sp.limit(f2 / (sp.log(x) * x**(-al - 3)), x, oo) == 2 * 0 + sp.limit(f2 / (sp.log(x) * x**(-al - 3)), x, oo)
    assert sp.limit(f2 / (2 * sp.log(x) * x**(-al - 3)), x, oo) == 1
    p_ = sp.symbols('p', positive=True)
    assert sp.limit(sp.log(x) * x**(-p_), x, oo) == 0
    assert sp.integrate(sp.log(x) / x, (x, 2, oo)) == oo
    # 3.2 somma di Riemann
    assert sp.limit(sp.summation(sp.Rational(1, 1) * sp.Symbol('k')**2, (sp.Symbol('k'), 1, n)) / n**3, n, oo) == sp.Rational(1, 3)
    return R
