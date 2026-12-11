"""Tappa 14: convessita' e studio di funzione. Ogni numero e ogni risultato mostrato e' verificato con SymPy."""
import sympy as sp
from util import L, dec

x, y, t = sp.symbols('x y t', real=True)
lam = sp.symbols('lambda', real=True)
oo = sp.oo
E = sp.E


def uguali(a, b):
    assert sp.simplify(a - b) == 0, (a, b)


def positivo(expr, a, b, passi=60):
    """Controllo numerico: expr > 0 su (a, b)."""
    f = sp.lambdify(x, expr, 'math')
    return all(f(a + (b - a) * (i + .5) / passi) > 0 for i in range(passi))


def negativo(expr, a, b, passi=60):
    return positivo(-expr, a, b, passi)


def calc():
    R = {}

    # ---------- Capire: corde ----------
    f = x**2
    x0, x1, la = 0, 2, sp.Rational(1, 2)
    z = la * x1 + (1 - la) * x0
    corda = la * f.subs(x, x1) + (1 - la) * f.subs(x, x0)
    assert (z, f.subs(x, z), corda) == (1, 1, 2)
    R['c_z'], R['c_fz'], R['c_corda'] = '1', '1', '2'
    # lambda = 1/4: punto a un quarto della corda
    z4 = sp.Rational(1, 4) * 2
    assert (z4, z4**2, sp.Rational(1, 4) * 4) == (sp.Rational(1, 2), sp.Rational(1, 4), 1)
    R['c4_z'], R['c4_fz'], R['c4_corda'] = '\\tfrac12', '\\tfrac14', '1'
    # radice: concava, x0=1, x1=9, lambda=1/2
    fr = sp.sqrt(x)
    zr = sp.Rational(1, 2) * 9 + sp.Rational(1, 2) * 1
    cr = sp.Rational(1, 2) * fr.subs(x, 9) + sp.Rational(1, 2) * fr.subs(x, 1)
    assert zr == 5 and cr == 2 and fr.subs(x, zr) > cr and sp.sqrt(5) > 2
    R['r_z'], R['r_fz'], R['r_corda'] = '5', L(sp.sqrt(5)), '2'
    assert abs(float(sp.sqrt(5)) - 2.236) < 1e-3
    R['r_dec'] = dec(sp.sqrt(5))
    # derivate seconde dei casi tipici
    assert sp.diff(x**2, x, 2) == 2 and sp.diff(sp.exp(x), x, 2) == sp.exp(x)
    assert sp.diff(-sp.log(x), x, 2) == 1 / x**2
    uguali(sp.diff(sp.sqrt(x), x, 2), -1 / (4 * x**sp.Rational(3, 2)))
    # x^3 e x^4
    assert sp.diff(x**3, x, 2) == 6 * x and sp.diff(x**4, x, 2) == 12 * x**2
    # tangente di e^x in 0 e di log(1+x) in 0
    assert sp.diff(sp.exp(x), x).subs(x, 0) == 1 and sp.diff(sp.log(1 + x), x).subs(x, 0) == 1
    # tangente di x^2 in x0=1: y = 2x - 1; la differenza e' (x-1)^2
    uguali(x**2 - (1 + 2 * (x - 1)), (x - 1)**2)
    R['tan_x2'] = '2x-1'
    # 1/x
    assert sp.diff(1 / x, x, 2) == 2 / x**3

    # ---------- Vedere: studio 1, f(x)=|x| e^{-x} ----------
    fd = x * sp.exp(-x)               # per x>=0
    fs = -x * sp.exp(-x)              # per x<0
    d1d, d1s = sp.diff(fd, x), sp.diff(fs, x)
    d2d, d2s = sp.diff(fd, x, 2), sp.diff(fs, x, 2)
    uguali(d1d, (1 - x) * sp.exp(-x)); uguali(d2d, (x - 2) * sp.exp(-x))
    uguali(d1s, (x - 1) * sp.exp(-x)); uguali(d2s, (2 - x) * sp.exp(-x))
    assert sp.limit(fd, x, oo) == 0 and sp.limit(fs, x, -oo) == oo
    assert sp.limit(fs / x, x, -oo) == -oo      # nessun asintoto obliquo a -oo
    assert d1d.subs(x, 0) == 1 and d1s.subs(x, 0) == -1
    assert sp.solve(d1d, x) == [1] and sp.solve(d2d, x) == [2]
    assert fd.subs(x, 1) == sp.exp(-1) and fd.subs(x, 2) == 2 * sp.exp(-2)
    assert positivo(d1s, -50, 0) is False and negativo(d1s, -50, 0)
    assert positivo(d1d, 0, 1) and negativo(d1d, 1, 50)
    assert negativo(d2d, 0, 2) and positivo(d2d, 2, 50) and positivo(d2s, -50, 0)
    R['s1_f1'], R['s1_f2'] = L(sp.exp(-1)), L(2 * sp.exp(-2))
    R['s1_d1'], R['s1_d2'] = L(d1d), L(d2d)
    R['s1_d1s'], R['s1_d2s'] = L(d1s), L(d2s)
    # approssimazioni usate per disegnare (non mostrate come tali)
    assert abs(float(sp.exp(-1)) - 0.3679) < 1e-4 and abs(float(2 * sp.exp(-2)) - 0.2707) < 1e-4
    R['s1_f1d'], R['s1_f2d'] = dec(sp.exp(-1), 2), dec(2 * sp.exp(-2), 2)

    # ---------- Vedere: studio 2, f(x)=e^{-|x^2-1|} ----------
    g_in = sp.exp(x**2 - 1)            # |x|<=1
    g_out = sp.exp(1 - x**2)           # |x|>=1
    gi1, gi2 = sp.diff(g_in, x), sp.diff(g_in, x, 2)
    go1, go2 = sp.diff(g_out, x), sp.diff(g_out, x, 2)
    uguali(gi1, 2 * x * sp.exp(x**2 - 1)); uguali(gi2, (4 * x**2 + 2) * sp.exp(x**2 - 1))
    uguali(go1, -2 * x * sp.exp(1 - x**2)); uguali(go2, (4 * x**2 - 2) * sp.exp(1 - x**2))
    assert gi1.subs(x, 1) == 2 and go1.subs(x, 1) == -2
    assert g_in.subs(x, 1) == 1 == g_out.subs(x, 1) and g_in.subs(x, 0) == sp.exp(-1)
    assert sp.limit(g_out, x, oo) == 0
    assert positivo(gi2, -1, 1) and positivo(go2, 1, 6)
    assert gi1.subs(x, 0) == 0
    R['s2_in1'], R['s2_in2'] = L(gi1), L(gi2)
    R['s2_out1'], R['s2_out2'] = L(go1), L(go2)

    # flessi di (x^3+9x)/(x^2+1) = x + 8x/(x^2+1)
    ff = (x**3 + 9 * x) / (x**2 + 1)
    uguali(ff, x + 8 * x / (x**2 + 1))
    s2 = sp.diff(ff, x, 2)
    uguali(s2, 16 * x * (x**2 - 3) / (x**2 + 1)**3)
    assert sorted(sp.solve(s2, x)) == [-sp.sqrt(3), 0, sp.sqrt(3)]
    assert negativo(s2, -50, -1.8) and positivo(s2, -1.7, -0.01)
    assert negativo(s2, 0.01, 1.7) and positivo(s2, 1.8, 50)

    # ---------- Esercizi ----------
    # 0.1
    assert sp.solve(sp.diff(x**3 - 3 * x**2 + 2, x, 2), x) == [1]
    R['e01'] = '1'
    # 1.1  x^4 - 6x^2
    f11 = x**4 - 6 * x**2
    s = sp.diff(f11, x, 2)
    uguali(s, 12 * (x**2 - 1)); assert sp.solve(s, x) == [-1, 1]
    assert positivo(s, 1, 50) and positivo(s, -50, -1) and negativo(s, -1, 1)
    R['e11_n'] = '2'
    # 1.2  log(1+x^2)
    f12 = sp.log(1 + x**2)
    s = sp.simplify(sp.diff(f12, x, 2))
    uguali(s, 2 * (1 - x**2) / (1 + x**2)**2)
    assert positivo(s, -1, 1) and negativo(s, 1, 50) and negativo(s, -50, -1)
    R['e12_d2'] = L(2 * (1 - x**2) / (1 + x**2)**2)
    R['e12_f'] = L(sp.log(2))
    # 1.3  tangente di e^x in 0: e^x >= 1+x; (x-1)^2 -> e^{x}-1-x convessa
    assert sp.diff(sp.exp(x), x, 2) == sp.exp(x)
    # 2.1  x e^x
    f21 = x * sp.exp(x)
    s = sp.diff(f21, x, 2)
    uguali(s, (x + 2) * sp.exp(x)); assert sp.solve(s, x) == [-2]
    assert negativo(s, -50, -2) and positivo(s, -2, 50)
    assert f21.subs(x, -2) == -2 * sp.exp(-2)
    assert sp.diff(f21, x).subs(x, -2) == -sp.exp(-2)
    R['e21_f'], R['e21_d'] = L(-2 * sp.exp(-2)), L(-sp.exp(-2))
    tg = f21.subs(x, -2) + sp.diff(f21, x).subs(x, -2) * (x + 2)
    uguali(tg, -sp.exp(-2) * (x + 4))
    R['e21_t'] = L(-sp.exp(-2) * (x + 4))
    # 2.2  e^x + alpha x^2 convessa su R <=> alpha >= 0
    al = sp.symbols('alpha', real=True)
    s = sp.diff(sp.exp(x) + al * x**2, x, 2)
    uguali(s, sp.exp(x) + 2 * al)
    assert sp.limit(sp.exp(x), x, -oo) == 0
    for a_ in [0, sp.Rational(1, 2), 3]:
        assert (sp.exp(x) + 2 * a_).subs(x, -40) >= 0
    for a_ in [-sp.Rational(1, 100), -1]:
        assert (sp.exp(x) + 2 * a_).subs(x, -40) < 0
    R['e22'] = '\\alpha\\ge0'
    # 2.3  x^4 e x^3: f''(0)=0
    assert sp.diff(x**4, x, 2).subs(x, 0) == 0 and sp.diff(x**3, x, 2).subs(x, 0) == 0
    # 3.1  log(1+x) >= x/(1+x): tangente di log in x0 = 1+x
    tt = sp.symbols('t', positive=True)
    lhs = sp.log(tt) + (1 - tt) / tt        # tangente di log in t, valutata in 1: >= log(1)=0 ... concava => 0 <= ...
    # f=log concava: f(1) <= f(t) + f'(t)(1-t)  <=>  0 <= log t + (1-t)/t
    for v in [sp.Rational(1, 3), sp.Rational(1, 2), 1, 2, 5, 40]:
        assert lhs.subs(tt, v) >= 0
    uguali(lhs.subs(tt, 1 + x), sp.log(1 + x) - x / (1 + x))
    # 3.2  f convessa derivabile, f'(a)=0 => minimo globale: nessun numero
    # F.1  f(x) = (x-1) e^{-|x|}
    fp = (x - 1) * sp.exp(-x)       # x >= 0
    fm = (x - 1) * sp.exp(x)        # x < 0
    p1, p2 = sp.diff(fp, x), sp.diff(fp, x, 2)
    m1, m2 = sp.diff(fm, x), sp.diff(fm, x, 2)
    uguali(p1, (2 - x) * sp.exp(-x)); uguali(p2, (x - 3) * sp.exp(-x))
    uguali(m1, x * sp.exp(x)); uguali(m2, (x + 1) * sp.exp(x))
    assert sp.limit(fp, x, oo) == 0 and sp.limit(fm, x, -oo) == 0
    assert p1.subs(x, 0) == 2 and m1.subs(x, 0) == 0 and fp.subs(x, 0) == -1 == fm.subs(x, 0)
    assert negativo(m1, -50, 0) and positivo(p1, 0, 2) and negativo(p1, 2, 50)
    assert negativo(m2, -50, -1) and positivo(m2, -1, 0) and negativo(p2, 0, 3) and positivo(p2, 3, 50)
    assert fp.subs(x, 2) == sp.exp(-2) and fm.subs(x, -1) == -2 * sp.exp(-1) and fp.subs(x, 3) == 2 * sp.exp(-3)
    assert fp.subs(x, 1) == 0 and negativo(fm, -50, 0) and negativo(fp, 0, 1) and positivo(fp, 1, 50)
    R['eF1_min'], R['eF1_max'] = '-1', L(sp.exp(-2))
    R['eF1_fl1'], R['eF1_fl2'] = L(-2 * sp.exp(-1)), L(2 * sp.exp(-3))
    R['eF1_dp'], R['eF1_dm'] = '2', '0'
    # F.2  f_alpha(x) = alpha x^4 - x^2
    fa = al * x**4 - x**2
    s = sp.diff(fa, x, 2)
    uguali(s, 12 * al * x**2 - 2)
    assert sp.solve(s.subs(al, sp.Rational(1, 6)), x) == [-1, 1]
    f6 = fa.subs(al, sp.Rational(1, 6))
    assert f6.subs(x, 1) == -sp.Rational(5, 6) and sp.diff(f6, x).subs(x, 1) == -sp.Rational(4, 3)
    tang = f6.subs(x, 1) + sp.diff(f6, x).subs(x, 1) * (x - 1)
    uguali(tang, -sp.Rational(4, 3) * x + sp.Rational(1, 2))
    R['eF2_al'] = '\\tfrac16'
    R['eF2_tang'] = L(sp.Rational(-4, 3) * x + sp.Rational(1, 2))
    R['eF2_f1'], R['eF2_d1'] = L(-sp.Rational(5, 6)), L(-sp.Rational(4, 3))
    # per al>0 flessi in x = +-1/sqrt(6 al)
    xs = sp.symbols('xs', positive=True)
    assert sp.solve(12 * xs**2 * sp.Rational(1, 6) - 2, xs) == [1]
    # R.1  e^{2x}-1 (x<0), alpha x^2 + beta x (x>=0)
    r1 = sp.diff(sp.exp(2 * x) - 1, x)
    assert r1.subs(x, 0) == 2 and (sp.exp(2 * x) - 1).subs(x, 0) == 0
    assert sp.diff(sp.exp(2 * x) - 1, x, 2).subs(x, 0) == 4
    R['eR_beta'] = '2'

    # ---------- crocette ----------
    # 1/x: convessa in (0,+oo), concava in (-oo,0)
    assert positivo(sp.diff(1 / x, x, 2), 0.01, 50) and negativo(sp.diff(1 / x, x, 2), -50, -0.01)
    # f'' = x (x-1)^2: cambia segno solo in 0
    s = x * (x - 1)**2
    assert negativo(s, -50, 0) and positivo(s, 0, 1) and positivo(s, 1, 50)
    # asintoto obliquo di (x^2+x)/(x-1): y = x+2
    fo = (x**2 + x) / (x - 1)
    assert sp.limit(fo / x, x, oo) == 1 and sp.limit(fo - x, x, oo) == 2
    assert sp.limit(fo / x, x, -oo) == 1 and sp.limit(fo - x, x, -oo) == 2
    assert sp.limit(fo, x, 1, '+') == oo and sp.limit(fo, x, 1, '-') == -oo
    uguali(fo, x + 2 + 2 / (x - 1))
    # |x|: convessa
    # esc: x^4, |x|
    return R
