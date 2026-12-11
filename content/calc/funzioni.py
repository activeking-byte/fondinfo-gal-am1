"""Tappa 3: funzioni e grafici. Ogni risultato mostrato e' verificato con SymPy."""
import math
import sympy as sp
from util import L, dec

x, y, t = sp.symbols('x y t', real=True)
a = sp.symbols('a', real=True)
R_ = sp.S.Reals
I = sp.Interval
oo = sp.oo


def sol(c, dom=R_):
    return sp.solveset(c, x, dom)


def calc():
    R = {}
    # controimmagine di [1,4] per x^2
    pre = sol(x**2 >= 1).intersect(sol(x**2 <= 4))
    assert pre == sp.Union(I(-2, -1), I(1, 2))
    # dominio di sqrt(x^2-1)/log(3-x)
    dom = sol(x**2 - 1 >= 0).intersect(sol(3 - x > 0)).intersect(sp.Union(I.open(-oo, 2), I.open(2, oo)))
    assert dom == sp.Union(I(-oo, -1), I(1, 2), I.open(2, 3)) or dom == sp.Union(I.Lopen(-oo, -1), I.Ropen(1, 2), I.open(2, 3))
    assert sp.log(3 - 2) == 0 and sp.solve(sp.log(3 - x), x) == [2]
    R['dom1'] = r'(-\infty,-1]\cup[1,2)\cup(2,3)'
    # dominio di log(4-x^2)/sqrt(x+1)
    d2 = sol(4 - x**2 > 0).intersect(sol(x + 1 > 0))
    assert d2 == I.open(-1, 2)
    # dominio di log(x^2-4)
    assert sol(x**2 - 4 > 0) == sp.Union(I.open(-oo, -2), I.open(2, oo))
    # immagine di (2x+1)/(x-1) e inversa
    f = (2 * x + 1) / (x - 1)
    ys = sp.symbols('ys', real=True)
    s_ = sp.solve(sp.Eq(ys, f), x)
    assert len(s_) == 1 and sp.simplify(s_[0] - (ys + 1) / (ys - 2)) == 0
    assert sp.simplify(f.subs(x, (ys + 1) / (ys - 2)) - ys) == 0          # f(f^-1(y)) = y
    assert sp.simplify(((x + 1) / (x - 2)).subs(x, f) - x) == 0            # f^-1(f(x)) = x
    assert sp.limit(f, x, oo) == 2 and sp.simplify(f - 2 - 3 / (x - 1)) == 0
    assert ((3 + 1) / (3 - 2)) == 4 and f.subs(x, 4) == 3
    R['inv3'] = '4'
    # completamento del quadrato
    assert sp.expand((x - 2)**2 - 1 - (x**2 - 4 * x + 3)) == 0
    assert sp.expand((x + 2)**2 + 1 - (x**2 + 4 * x + 5)) == 0
    assert sol(x**2 - 4 * x + 3 < 0) == I.open(1, 3)
    # x^2-4x+5 ha immagine [1,oo)
    assert sp.minimum(x**2 - 4 * x + 5, x, R_) == 1
    # composizione
    f1, g1 = sp.sqrt, lambda v: v**2 - 1
    assert sol(x**2 - 1 >= 0) == sp.Union(I(-oo, -1), I(1, oo))
    assert sp.sqrt(g1(3)) == 2 * sp.sqrt(2)
    R['comp3'] = L(2 * sp.sqrt(2))
    assert sp.simplify(g1(sp.sqrt(x)) - (x - 1)) == 0
    xp = sp.symbols('xp', positive=True)
    assert sp.simplify(sp.sqrt(xp**2) - xp) == 0
    assert sp.sqrt((-3)**2) == 3
    # f(x)=1/x, g=x-1 ; f(g(x)) =1/(x-1)
    assert sp.simplify((1 / (x - 1)) - (1 / x).subs(x, x - 1)) == 0
    # monotonia: x^3 strettamente crescente
    assert sp.factor(x**3 - t**3) == (x - t) * (x**2 + x * t + t**2)
    assert sp.simplify(x**2 + x * t + t**2 - ((x + t / 2)**2 + 3 * t**2 / 4)) == 0
    # pari/dispari
    assert sp.simplify((-x)**3 - (-x) + (x**3 - x)) == 0
    assert (x**3 + x**2).subs(x, 1) != (x**3 + x**2).subs(x, -1) and (x**3 + x**2).subs(x, 1) != -(x**3 + x**2).subs(x, -1)
    assert sp.simplify(sp.cos(-x) - sp.cos(x)) == 0 and sp.simplify(sp.sin(-x) + sp.sin(x)) == 0
    # periodi
    assert sp.simplify(sp.tan(x + sp.pi) - sp.tan(x)) == 0
    assert sp.simplify(sp.expand_trig(sp.sin(2 * (x + sp.pi)) - sp.sin(2 * x))) == 0
    assert sp.simplify(sp.sin(2 * (x + sp.pi / 2)) + sp.sin(2 * x)) == 0       # meta': non e' periodo
    h = sp.sin(3 * x) + sp.cos(2 * x)
    assert sp.simplify(h.subs(x, x + 2 * sp.pi) - h) == 0
    for T in [sp.pi, 2 * sp.pi / 3, sp.pi / 3, 4 * sp.pi / 3]:
        assert any(abs(float(h.subs(x, v + T) - h.subs(x, v))) > 1e-9 for v in [0.1, 0.7, 1.3]), T
    R['per'] = r'2\pi'
    # x/(1+|x|)
    fa = x / (1 + sp.Abs(x))
    xs = [sp.Rational(i, 4) for i in range(-40, 41)]
    vals = [fa.subs(x, v) for v in xs]
    assert all(vals[i] < vals[i + 1] for i in range(len(vals) - 1)) and all(abs(v) < 1 for v in vals)
    for v in [sp.Rational(-9, 10), sp.Rational(-1, 3), 0, sp.Rational(1, 2), sp.Rational(99, 100)]:
        xi = v / (1 - sp.Abs(v))
        assert sp.simplify(fa.subs(x, xi) - v) == 0
    assert sp.simplify(x / (1 + x) - (1 - 1 / (1 + x))) == 0
    assert sp.simplify(x / (1 - x) - (-1 + 1 / (1 - x))) == 0
    # F.1  f = sqrt((x-1)/(x+2))
    ff = sp.sqrt((x - 1) / (x + 2))
    dF = sol((x - 1) / (x + 2) >= 0)
    assert dF == sp.Union(I.open(-oo, -2), I(1, oo))
    assert sp.simplify((x - 1) / (x + 2) - 1 + 3 / (x + 2)) == 0
    for v in [-10, -5, -3, sp.Rational(-21, 10)]:
        assert 1 < (v - 1) / (v + 2)
    for v in [1, 2, 5, 100]:
        assert 0 <= (v - 1) / (v + 2) < 1
    yv = sp.symbols('yv', positive=True)
    xinv = (1 + 2 * yv**2) / (1 - yv**2)
    assert sp.simplify(((xinv - 1) / (xinv + 2)) - yv**2) == 0
    assert sp.solve(sp.Eq(yv**2, (x - 1) / (x + 2)), x) == [(2 * yv**2 + 1) / (1 - yv**2)] or sp.simplify(sp.solve(sp.Eq(yv**2, (x - 1) / (x + 2)), x)[0] - xinv) == 0
    R['f1_inv'] = r'\frac{1+2y^2}{1-y^2}'
    # y=1/2: x = (1+1/2)/(1-1/4) = 2 ; f(2)=sqrt(1/4)=1/2
    assert xinv.subs(yv, sp.Rational(1, 2)) == 2 and ff.subs(x, 2) == sp.Rational(1, 2)
    assert xinv.subs(yv, 2) == -3 and ff.subs(x, -3) == 2
    # F.2: x^2-2ax su [0,2]
    assert sp.expand(x**2 - 2 * a * x - ((x - a)**2 - a**2)) == 0
    assert sp.minimum(x**2 - 2 * x, x, I(0, 2)) == -1 and sp.maximum(x**2 - 2 * x, x, I(0, 2)) == 0
    assert all((v**2 - 6 * v) > ((v + sp.Rational(1, 10))**2 - 6 * (v + sp.Rational(1, 10))) for v in [sp.Rational(i, 10) for i in range(0, 20)])
    assert 0 - 0 == 0 and (2**2 - 6 * 2) == -8
    R['f2_inv'] = r'3-\sqrt{y+9}'
    yy = sp.symbols('yy')
    assert sp.simplify((3 - sp.sqrt(yy + 9))**2 - 6 * (3 - sp.sqrt(yy + 9)) - yy) == 0
    assert (3 - sp.sqrt(0 + 9)) == 0 and (3 - sp.sqrt(-8 + 9)) == 2
    # iniettiva su [0,2]: a<=0 o a>=2
    for av in [-1, 0, 2, 3]:
        vv = [x**2 - 2 * av * x for _ in [0]][0]
        assert all(vv.subs(x, sp.Rational(i, 10)) != vv.subs(x, sp.Rational(j, 10)) for i in range(0, 21, 1) for j in range(i + 1, 21))
    for av in [sp.Rational(1, 2), 1, sp.Rational(3, 2)]:
        vv = x**2 - 2 * av * x
        assert any(vv.subs(x, sp.Rational(i, 10)) == vv.subs(x, sp.Rational(j, 10)) for i in range(0, 21) for j in range(i + 1, 21))
    # R.1  2 <= |x-1| < 4
    sR = sol(sp.Abs(x - 1) >= 2).intersect(sol(sp.Abs(x - 1) < 4))
    assert sR == sp.Union(I.Lopen(-3, -1), I.Ropen(3, 5))
    # sup/inf di funzioni
    assert sp.maximum(1 / (1 + x**2), x, R_) == 1 and sp.limit(1 / (1 + x**2), x, oo) == 0 and all(1 / (1 + v**2) > 0 for v in range(-50, 50))
    assert sp.limit(x / (1 + sp.Abs(x)), x, oo) == 1
    # trasformazioni
    assert sp.simplify(-2 * sp.Abs(1 - 1) + 3) == 3 and all(-2 * abs(v - 1) + 3 <= 3 for v in range(-20, 20))
    # c3 crocette: g(x) = f(x-2)+1 ; sin(2x) periodo pi
    # esc: f(x)=x+1, g=2x
    assert (2 * (x + 1)) != (2 * x + 1) and sp.expand(2 * (x + 1) - (2 * x + 1)) == 1
    # arcsin(sin x) restr. : sin(pi/6)=1/2
    assert sp.asin(sp.Rational(1, 2)) == sp.pi / 6
    return R
