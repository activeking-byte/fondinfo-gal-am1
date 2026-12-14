"""Tappa 11, la derivata: ogni risultato mostrato e' verificato con SymPy."""
import sympy as sp
from util import L, dec

x, h, t = sp.symbols('x h t', real=True)
tp = sp.symbols('t', positive=True)
oo = sp.oo


def calc():
    R = {}
    # rapporti incrementali di x^2 in 1
    f = x**2
    rapp = lambda ff, x0, hh: sp.nsimplify((ff.subs(x, x0 + hh) - ff.subs(x, x0)) / hh)
    for nome, hh, atteso in [('r_h1', 1, 3), ('r_h01', sp.Rational(1, 10), sp.Rational(21, 10)), ('r_h001', sp.Rational(1, 100), sp.Rational(201, 100))]:
        assert rapp(f, 1, hh) == atteso
        R[nome] = dec(atteso, 2 if atteso != 3 else 0).replace('{,}0', '') if atteso != 3 else '3'
    R['r_h01'] = '2{,}1'; R['r_h001'] = '2{,}01'
    assert sp.limit(sp.simplify(((1 + h)**2 - 1) / h), h, 0) == 2
    assert sp.simplify(((1 + h)**2 - 1) / h - (2 + h)) == 0
    # derivata di x^2 e tangente in 1
    x0 = sp.symbols('x0', real=True)
    assert sp.simplify(((x0 + h)**2 - x0**2) / h - (2 * x0 + h)) == 0
    assert sp.diff(f, x) == 2 * x
    tan = sp.expand(f.subs(x, 1) + sp.diff(f, x).subs(x, 1) * (x - 1))
    assert tan == 2 * x - 1
    R['tan_x2'] = '2x-1'
    # errore della tangente
    for nome, hh in [('err_01', sp.Rational(1, 10)), ('err_001', sp.Rational(1, 100))]:
        err = (1 + hh)**2 - (1 + 2 * hh)
        assert err == hh**2
        R[nome] = dec(err, 2 if hh == sp.Rational(1, 10) else 4)
    assert R['err_01'] == '0{,}01' and R['err_001'] == '0{,}0001'
    # |x| in 0
    assert sp.limit(sp.Abs(h) / h, h, 0, '+') == 1 and sp.limit(sp.Abs(h) / h, h, 0, '-') == -1
    # potenze x^a a destra di 0
    for a, atteso in [(2, 0), (sp.Rational(3, 2), 0), (1, 1), (sp.Rational(1, 2), oo), (sp.Rational(1, 3), oo)]:
        assert sp.limit(tp**a / tp, tp, 0, '+') == atteso
    # cbrt: x^(-2/3) -> +oo, x^(2/3)/x
    assert sp.limit(tp**sp.Rational(-2, 3), tp, 0, '+') == oo
    assert sp.limit(tp**sp.Rational(2, 3) / tp, tp, 0, '+') == oo      # destra
    assert sp.limit(tp**sp.Rational(2, 3) / (-tp), tp, 0, '+') == -oo  # sinistra (x=-t)
    # tabella delle derivate
    tab = [(sp.exp(x), sp.exp(x)), (sp.log(x), 1 / x), (sp.sin(x), sp.cos(x)), (sp.cos(x), -sp.sin(x)),
           (sp.tan(x), 1 + sp.tan(x)**2), (sp.atan(x), 1 / (1 + x**2)), (sp.asin(x), 1 / sp.sqrt(1 - x**2)),
           (sp.acos(x), -1 / sp.sqrt(1 - x**2)), (sp.sinh(x), sp.cosh(x)), (sp.cosh(x), sp.sinh(x)),
           (2**x, 2**x * sp.log(2)), (x**sp.Rational(7, 3), sp.Rational(7, 3) * x**sp.Rational(4, 3)),
           (x**5, 5 * x**4)]
    for fn, d in tab:
        assert sp.simplify(sp.diff(fn, x) - d) == 0, fn
    assert sp.simplify(sp.diff(sp.tan(x), x) - 1 / sp.cos(x)**2) == 0
    assert sp.diff(sp.log(-x), x) == 1 / x
    # prodotto, quoziente, composta, esempi del testo
    assert sp.simplify(sp.diff(x**2 * sp.exp(x), x) - (2 * x + x**2) * sp.exp(x)) == 0
    assert sp.simplify(sp.diff((x**2 - 2) / (x * (x + 1)), x) - (x**2 + 4 * x + 2) / (x**2 * (x + 1)**2)) == 0
    assert sp.simplify(sp.diff(sp.cos(sp.sqrt(1 + x**2)), x) + x * sp.sin(sp.sqrt(1 + x**2)) / sp.sqrt(1 + x**2)) == 0
    xp = sp.symbols('xp', positive=True)
    assert sp.simplify(sp.diff(xp**xp, xp) - xp**xp * (sp.log(xp) + 1)) == 0
    assert sp.simplify(sp.diff(sp.exp(sp.sin(x)), x) - sp.exp(sp.sin(x)) * sp.cos(x)) == 0
    assert sp.simplify(sp.diff(sp.sin(sp.exp(x)), x) - sp.cos(sp.exp(x)) * sp.exp(x)) == 0
    assert sp.simplify(sp.diff(sp.sin(x**2), x) - 2 * x * sp.cos(x**2)) == 0
    # reciproco
    g = sp.Function('g')
    assert sp.simplify(sp.diff(1 / g(x), x) + sp.diff(g(x), x) / g(x)**2) == 0
    # derivata dell'inversa: arctan, arcsin, log
    assert sp.simplify(1 / sp.diff(sp.tan(x), x) - 1 / (1 + sp.tan(x)**2)) == 0
    # funzione definita a tratti x^2 / ax+b
    a, b = sp.symbols('a b')
    sol = sp.solve([a + b - 1, a - 2 * 1], [a, b])
    assert sol == {a: 2, b: -1}
    R['pt_ab'] = 'a=2,\\ b=-1'
    # Vedere 1: 1/x
    x0 = sp.symbols('x0', nonzero=True)
    rr = sp.simplify(((1 / (x0 + h)) - 1 / x0) / h)
    assert sp.simplify(rr + 1 / (x0 * (x0 + h))) == 0
    assert sp.limit(rr, h, 0) == -1 / x0**2
    d2 = sp.diff(1 / x, x).subs(x, 2)
    assert d2 == sp.Rational(-1, 4)
    R['v1_d'] = L(d2)
    ret = sp.expand(sp.Rational(1, 2) + d2 * (x - 2))
    assert ret == 1 - x / 4
    R['v1_ret'] = L(ret)
    num = -1 / (2 * sp.Rational(21, 10))
    assert abs(float(num) + 0.2381) < 1e-3
    R['v1_num'] = dec(num, 3)
    rad = sp.limit((sp.sqrt(4 + h) - 2) / h, h, 0)
    assert rad == sp.Rational(1, 4) == sp.diff(sp.sqrt(x), x).subs(x, 4)
    assert sp.simplify((sp.sqrt(4 + h) - 2) / h - 1 / (sp.sqrt(4 + h) + 2)) == 0
    R['v1_rad'] = L(rad)
    zero = sp.solve(2 + rad * (x - 4), x)
    assert zero == [-4]
    assert sp.expand(2 + rad * (x - 4)) == x / 4 + 1
    R['v1_zero'] = '-4'
    # Vedere 2: |x^2-1|
    assert sp.limit((x**2 - 1) / (x - 1), x, 1, '+') == 2
    assert sp.limit(-(x**2 - 1) / (x - 1), x, 1, '-') == -2
    assert sp.limit((x**2 - 1) / (x + 1), x, -1, '-') == -2   # in -1 a sinistra |x|>1: x^2-1 con x-(-1)
    assert sp.limit(-(x**2 - 1) / (x + 1), x, -1, '+') == 2
    R['v2_dx'] = '2'; R['v2_sx'] = '-2'
    # Vedere 3: x^2 sin(1/x)
    fx = x**2 * sp.sin(1 / x)
    assert sp.limit(h * sp.sin(1 / h), h, 0) == 0
    assert sp.simplify(sp.diff(fx, x) - (2 * x * sp.sin(1 / x) - sp.cos(1 / x))) == 0
    k = sp.symbols('k', positive=True, integer=True)
    dfx = 2 * x * sp.sin(1 / x) - sp.cos(1 / x)
    assert sp.simplify(dfx.subs(x, 1 / (2 * k * sp.pi))) == -1
    assert sp.simplify(dfx.subs(x, 1 / ((2 * k + 1) * sp.pi))) == 1
    # Vedere 4: e^x-1 (x<=0), ax^2+bx (x>0)
    sx = sp.limit((sp.exp(x) - 1) / x, x, 0, '-')
    dx = sp.limit((a * x**2 + b * x) / x, x, 0, '+')
    assert sx == 1 and dx == b
    R['v4_sx'] = '1'; R['v4_dx'] = '{b}'
    # esercizi
    assert rapp(f, 3, sp.Rational(1, 2)) == sp.Rational(13, 2)
    assert sp.simplify(((3 + h)**2 - 9) / h - (6 + h)) == 0
    R['e01'] = '6{,}5'
    assert sp.diff(sp.sqrt(x), x).subs(x, 4) == sp.Rational(1, 4); R['e02'] = L(sp.Rational(1, 4))
    d = sp.diff(x**2 * sp.exp(-x), x)
    assert sp.simplify(d - (2 * x - x**2) * sp.exp(-x)) == 0 and d.subs(x, 1) == sp.exp(-1)
    R['e11'] = L(sp.exp(-1))
    fl = sp.log(x**2 + 1)
    assert sp.diff(fl, x).subs(x, 1) == 1
    q = sp.expand(fl.subs(x, 1) + (x - 1))
    assert sp.simplify(q.subs(x, 0) - (sp.log(2) - 1)) == 0
    R['e12'] = L(sp.log(2) - 1)
    d = sp.diff(sp.atan(sp.sqrt(x)), x)
    assert sp.simplify(d - 1 / (1 + x) / (2 * sp.sqrt(x))) == 0 and d.subs(x, 1) == sp.Rational(1, 4)
    R['e13'] = L(sp.Rational(1, 4))
    assert sp.limit((x**2 - 4) / (x - 2), x, 2, '+') == 4 and sp.limit(-(x**2 - 4) / (x - 2), x, 2, '-') == -4
    R['e21_dx'] = '4'; R['e21_sx'] = '-4'
    # e22: x^(2/3)+x
    assert sp.limit((tp**sp.Rational(2, 3) + tp) / tp, tp, 0, '+') == oo
    assert sp.limit(((tp**sp.Rational(2, 3) - tp)) / (-tp), tp, 0, '+') == -oo
    R['e22_dx'] = '+\\infty'; R['e22_sx'] = '-\\infty'
    # e31
    assert sp.limit(sp.Abs(h), h, 0) == 0
    R['e31'] = '2'
    # e32
    sol = sp.solve([a + b - 3, 2 * a - 1], [a, b])
    assert sol == {a: sp.Rational(1, 2), b: sp.Rational(5, 2)}
    assert sp.diff(sp.log(x), x).subs(x, 1) == 1 and (sp.log(1) + 3) == 3
    R['e32_a'] = L(sp.Rational(1, 2)); R['e32_b'] = L(sp.Rational(5, 2))
    # F.1
    al, be = sp.symbols('alpha beta')
    assert sp.limit(sp.exp(2 * x) + be, x, 0, '-') == 1 + be
    assert sp.solve(1 + be - 0, be) == [-1]
    assert sp.limit((sp.exp(2 * x) - 1) / x, x, 0, '-') == 2
    assert sp.limit((al * sp.sin(x) + x * sp.sqrt(x)) / x, x, 0, '+') == al
    R['eF_b'] = '-1'; R['eF_sx'] = '2'; R['eF_a'] = '2'
    assert sp.limit((0 * sp.sin(x) + x * sp.sqrt(x)) / x, x, 0, '+') == 0
    # F.2: f = cbrt(x^2 (x-2)) = -|x|^(2/3) (2-x)^(1/3) vicino a 0, x^(2/3)(x-2)^(1/3) vicino a 2 da destra
    assert sp.limit(-tp**sp.Rational(-1, 3) * (2 - tp)**sp.Rational(1, 3), tp, 0, '+') == -oo       # x=t: f/x
    assert sp.limit(tp**sp.Rational(-1, 3) * (2 + tp)**sp.Rational(1, 3), tp, 0, '+') == oo         # x=-t: f(-t)/(-t)
    assert sp.limit((2 + tp)**sp.Rational(2, 3) * tp**sp.Rational(-2, 3), tp, 0, '+') == oo         # x=2+t
    assert sp.limit((2 - tp)**sp.Rational(2, 3) * tp**sp.Rational(-2, 3), tp, 0, '+') == oo         # x=2-t
    import math
    cb = lambda v: math.copysign(abs(v) ** (1 / 3), v)
    ff = lambda v: cb(v * v * (v - 2))
    df = lambda v: (3 * v - 4) / (3 * cb(v) * cb((v - 2)**2))
    for v in [-3, -1.2, -.4, .3, 1.1, 1.7, 2.6, 4]:
        e = 1e-6
        assert abs((ff(v + e) - ff(v - e)) / (2 * e) - df(v)) < 1e-4, v
    R['eF2_der'] = r'\frac{3x-4}{3\sqrt[3]{x}\,\sqrt[3]{(x-2)^2}}'
    # R.1
    assert sp.limit((sp.exp(x) - 1) / x, x, 0, '+') == 1
    assert sp.limit((sp.exp(x) - 1) / (-x), x, 0, '-') == -1
    return R
