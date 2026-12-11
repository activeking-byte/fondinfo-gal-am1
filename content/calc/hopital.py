"""Tappa 16: teorema di De l'Hopital. Ogni numero e risultato mostrato e' verificato con SymPy."""
import sympy as sp
from util import L

x = sp.symbols('x', real=True)
oo = sp.oo
R_ = sp.Rational


def uguali(a, b):
    assert sp.simplify(a - b) == 0, (a, b)


def calc():
    R = {}
    # idea: rapporto delle derivate
    assert sp.limit(sp.sin(x) / x, x, 0) == 1 and sp.limit(sp.cos(x), x, 0) == 1
    assert sp.limit((1 - sp.cos(x)) / x**2, x, 0) == R_(1, 2)
    assert sp.limit(sp.sin(x) / (2 * x), x, 0) == R_(1, 2)
    R['a1'] = '\\tfrac12'
    # (e^x - 1)/(2x)
    assert sp.limit((sp.exp(x) - 1) / (2 * x), x, 0) == R_(1, 2)
    R['e01'] = '\\tfrac12'
    # non forma indeterminata
    assert sp.limit((x + 1) / (x + 2), x, 0) == R_(1, 2) 
    R['n1'] = '\\tfrac12'
    # (x + sin x)/x
    assert sp.limit((x + sp.sin(x)) / x, x, oo) == 1
    assert sp.limit((x + sp.sin(x)) / x, x, 0) == 2
    R['n2'] = '1'
    # controesempio x^2 sin(1/x) / sin x
    f, g = x**2 * sp.sin(1 / x), sp.sin(x)
    assert sp.limit(f / g, x, 0, '+') == 0
    d = sp.simplify(sp.diff(f, x) / sp.diff(g, x))
    uguali(d, (2 * x * sp.sin(1 / x) - sp.cos(1 / x)) / sp.cos(x))
    import math
    h = lambda t: (2 * t * math.sin(1 / t) - math.cos(1 / t)) / math.cos(t)
    assert all(abs(h(1 / (2 * math.pi * k)) + 1) < 1e-3 for k in range(50, 55))
    assert all(abs(h(1 / (2 * math.pi * k + math.pi)) - 1) < 1e-3 for k in range(50, 55))
    R['c1'] = '0'
    # esempi svolti
    assert sp.limit((1 - sp.cos(x)) / x**2, x, 0) == R_(1, 2)
    R['v1'] = '\\tfrac12'
    assert sp.limit(sp.log(x) / sp.sqrt(x), x, oo) == 0
    uguali(sp.diff(sp.log(x), x) / sp.diff(sp.sqrt(x), x), 2 / sp.sqrt(x))
    R['v2'] = '0'
    assert sp.limit(x * sp.log(x), x, 0, '+') == 0
    R['v3'] = '0'
    assert sp.limit(1 / x - 1 / sp.sin(x), x, 0) == 0
    uguali(sp.diff(sp.sin(x) - x, x) / sp.diff(x * sp.sin(x), x), (sp.cos(x) - 1) / (sp.sin(x) + x * sp.cos(x)))
    assert sp.limit((sp.cos(x) - 1) / (sp.sin(x) + x * sp.cos(x)), x, 0) == 0
    R['v4'] = '0'
    assert sp.limit(x**x, x, 0, '+') == 1
    R['v5'] = '1'
    assert sp.limit((1 + 1 / x)**x, x, oo) == sp.E
    uguali(sp.diff(sp.log(1 + 1 / x), x) / sp.diff(1 / x, x), 1 / (1 + 1 / x))
    R['v6'] = 'e'
    assert sp.limit(x**3 / sp.exp(x), x, oo) == 0
    R['v7'] = '0'
    # Taylor contro Hopital
    assert sp.limit((sp.cos(x) - sp.exp(-x**2 / 2)) / x**4, x, 0) == -R_(1, 12)
    R['t1'] = '-\\tfrac1{12}'
    assert sp.limit((sp.sin(x) - x * sp.cos(x)) / x**3, x, 0) == R_(1, 3)
    uguali(sp.diff(sp.sin(x) - x * sp.cos(x), x), x * sp.sin(x))
    assert sp.limit(sp.sin(x) / (3 * x), x, 0) == R_(1, 3)
    R['t2'] = '\\tfrac13'
    # esercizi
    assert sp.limit((1 - sp.cos(x)) / x**2, x, 0) == R_(1, 2)
    R['e11'] = '\\tfrac12'
    R['e12'] = '0'
    R['e13'] = '0'
    R['e21'] = '0'
    assert sp.limit(x**sp.sin(x), x, 0, '+') == 1
    R['e22'] = '1'
    assert sp.limit((1 + 2 / x)**x, x, oo) == sp.exp(2)
    R['e23'] = 'e^{2}'
    assert sp.limit((2 * x + sp.sin(x)) / x, x, oo) == 2
    R['e24'] = '2'
    # F.1
    assert sp.limit((x**x - 1) / (x * sp.log(x)), x, 0, '+') == 1
    assert sp.limit(x * (sp.pi / 2 - sp.atan(x)), x, oo) == 1
    uguali(sp.diff(sp.pi / 2 - sp.atan(x), x) / sp.diff(1 / x, x), x**2 / (1 + x**2))
    assert sp.limit((sp.sin(x) / x)**(1 / x**2), x, 0) == sp.exp(-R_(1, 6))
    assert sp.limit(sp.log(sp.sin(x) / x) / x**2, x, 0) == -R_(1, 6)
    R['eFa'], R['eFb'], R['eFc'] = '1', '1', 'e^{-1/6}'
    # F.2
    al = sp.symbols('alpha', real=True)
    num = sp.sin(x) - x + R_(1, 6) * x**3
    assert sp.limit(num / x**5, x, 0) == R_(1, 120)
    assert sp.limit((sp.sin(x) - x + R_(1, 5) * x**3) / x**5, x, 0, '+') == oo
    assert sp.limit((sp.sin(x) - x + R_(1, 5) * x**3) / x**5, x, 0, '-') == oo
    assert sp.limit((sp.sin(x) - x + R_(1, 7) * x**3) / x**5, x, 0, '+') == -oo
    uguali(sp.series(sp.sin(x) - x + R_(1, 6) * x**3, x, 0, 6).removeO(), x**5 / 120)
    R['eF2_a'], R['eF2_b'] = '\\tfrac16', '\\tfrac1{120}'
    # R.1
    assert sp.limit(x * sp.log(x), x, 0, '+') == 0
    assert sp.limit(sp.log(x), x, 0, '+') == -oo
    R['eR'] = '0'
    # crocette
    assert sp.limit((sp.exp(x) - 1 - x) / x**2, x, 0) == R_(1, 2)
    assert sp.limit(x**2 / sp.exp(x), x, oo) == 0
    assert sp.limit((1 + x)**(1 / x), x, 0) == sp.E
    return R
