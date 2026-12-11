/* ---------- Tappa 15: formula di Taylor ----------
   taylor_15: f e P_n; resto_15: R_n/x^n e R_n/x^(n+1); parteprincipale_15: infinitesimo e parte principale. */

const fatt_15 = k => { let r = 1; for (let i = 2; i <= k; i++) r *= i; return r; };
/* funzioni con coefficiente di Mac-Laurin c(k) */
const FUN_15 = [
  { nome: 'eˣ', f: Math.exp, c: k => 1 / fatt_15(k), x: [-3, 3], y: [-1, 9], nmax: 9 },
  { nome: 'sin x', f: Math.sin, c: k => k % 2 ? (((k - 1) / 2) % 2 ? -1 : 1) / fatt_15(k) : 0, x: [-7, 7], y: [-3, 3], nmax: 9 },
  { nome: 'cos x', f: Math.cos, c: k => k % 2 ? 0 : ((k / 2) % 2 ? -1 : 1) / fatt_15(k), x: [-7, 7], y: [-3, 3], nmax: 10 },
  { nome: 'log(1+x)', f: x => Math.log(1 + x), c: k => k === 0 ? 0 : (k % 2 ? 1 : -1) / k, x: [-.95, 2.5], y: [-3, 3], nmax: 9 },
  { nome: 'arctan x', f: Math.atan, c: k => k % 2 ? (((k - 1) / 2) % 2 ? -1 : 1) / k : 0, x: [-2.5, 2.5], y: [-3, 3], nmax: 9 },
];
const poli_15 = (c, n, x) => { let s = 0; for (let k = 0; k <= n; k++) s += c(k) * Math.pow(x, k); return s; };

VIZ.taylor_15 = el => {
  let k = 0, n = 2, x0 = 1;
  const barra = barraScelta(el, FUN_15.map(s => s.nome), 'f(x) = ', i => { k = i; x0 = Math.min(1, FUN_15[i].x[1] - .1); n = Math.min(n, FUN_15[i].nmax); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: FUN_15[k].x, y: FUN_15[k].y }), G => {
    const s = FUN_15[k];
    G.curva(s.f, 'c1');
    G.curva(x => poli_15(s.c, n, x), 'c2');
    G.vert(x0, 'taglio');
    G.punto(x0, s.f(x0), 'c1'); G.punto(x0, poli_15(s.c, n, x0), 'c2');
    const e = Math.abs(s.f(x0) - poli_15(s.c, n, x0));
    G.out.innerHTML = `n = <b>${n}</b>, x = <b>${num(x0)}</b>: f(x) = ${num(s.f(x0))}, P<sub>n</sub>(x) = ${num(poli_15(s.c, n, x0))}, errore <b class="${e < .05 ? 'si' : 'no'}">${e < 1e-3 ? e.toExponential(1).replace('.', ',') : num(e)}</b>.`;
  }, G => G.presa('c1', () => [x0, FUN_15[k].f(x0)], x => { x0 = clamp_15(x, FUN_15[k].x[0] + .02, FUN_15[k].x[1] - .02); F.disegna(); }));
  F.costruisci();
  const inp = cursore(el, 'n', 0, 9, 1, n, v => { n = Math.min(v, FUN_15[k].nmax); F.disegna(); });
};
const clamp_15 = (v, a, b) => Math.max(a, Math.min(b, v));

VIZ.resto_15 = el => {
  const S = FUN_15.slice(0, 4).map(s => ({ ...s, x: s.nome === 'log(1+x)' ? [-.9, 1] : [-1, 1] }));
  let k = 0, n = 2;
  const barra = barraScelta(el, S.map(s => s.nome), 'f(x) = ', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: [-1, 1], passoX: .5, passoY: .5 }), G => {
    const s = S[k], R = x => s.f(x) - poli_15(s.c, n, x);
    const a = s.x[0], b = s.x[1], e = .04, cn = s.c(n + 1);
    G.orizz(cn, 'lim');
    for (const [u, v] of [[a, -e], [e, b]]) {
      G.curva(x => R(x) / Math.pow(x, n), 'c1', [u, v], 160);
      G.curva(x => R(x) / Math.pow(x, n + 1), 'c2', [u, v], 160);
    }
    G.out.innerHTML = `n = <b>${n}</b>. <b class="c1">Blu</b>: R<sub>n</sub>/x<sup>n</sup> → 0. <b class="c2">Giallo</b>: R<sub>n</sub>/x<sup>n+1</sup> → <b>${num(cn)}</b> (retta verde), il coefficiente del termine successivo.`;
  });
  F.costruisci();
  cursore(el, 'n', 1, 5, 1, n, v => { n = v; F.disegna(); });
};

VIZ.parteprincipale_15 = el => {
  const S = [
    { nome: 'x − sin x', f: x => x - Math.sin(x), p: x => x ** 3 / 6, pt: 'x³/6' },
    { nome: 'tan x − sin x', f: x => Math.tan(x) - Math.sin(x), p: x => x ** 3 / 2, pt: 'x³/2' },
    { nome: 'cos x − e^(−x²/2)', f: x => Math.cos(x) - Math.exp(-x * x / 2), p: x => -(x ** 4) / 12, pt: '−x⁴/12' },
    { nome: 'eˣ − cos x − x', f: x => Math.exp(x) - Math.cos(x) - x, p: x => x * x, pt: 'x²' },
  ];
  let k = 0, h = 1;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => {
    const s = S[k]; let m = 0;
    for (let i = 0; i <= 60; i++) { const x = -h + 2 * h * i / 60; m = Math.max(m, Math.abs(s.f(x)), Math.abs(s.p(x))); }
    m = Math.min(m, 6) * 1.1 || 1;
    return { x: [-h, h], y: [-m, m] };
  }, G => {
    const s = S[k];
    G.curva(s.f, 'c1'); G.curva(s.p, 'c2');
    G.out.innerHTML = `Blu: f. Giallo: parte principale <b class="c2">${s.pt}</b>. Intervallo |x| ≤ <b>${num(h)}</b>: più è stretto, più le curve si confondono.`;
  });
  F.costruisci();
  cursore(el, 'h', .1, 1.5, .1, h, v => { h = v; F.costruisci(); });
};
