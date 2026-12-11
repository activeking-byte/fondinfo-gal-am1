/* ---------- tappa 5: asintotici, numero di Nepero, confronto tra infiniti ---------- */

const num5 = (x, d = 3) => {
  if (!isFinite(x)) return x > 0 ? '+∞' : '−∞';
  const a = Math.abs(x);
  if (a !== 0 && (a >= 1e6 || a < 1e-3)) return x.toExponential(2).replace('.', ',').replace('e+', '·10^').replace('e-', '·10^−');
  return (Math.round(x * 10 ** d) / 10 ** d).toString().replace('.', ',').replace('-', '−');
};

/* rapporto a_n/b_n e fascia 1±ε: a_n ~ b_n se il rapporto tende a 1 */
VIZ.asint05 = el => {
  const S = [
    { nome: 'n²+n  e  n²', a: n => n * n + n, b: n => n * n, as: true },
    { nome: 'sin(1/n)  e  1/n', a: n => Math.sin(1 / n), b: n => 1 / n, as: true },
    { nome: 'log(1+1/n)  e  1/n', a: n => Math.log(1 + 1 / n), b: n => 1 / n, as: true },
    { nome: 'n+√n  e  n', a: n => n + Math.sqrt(n), b: n => n, as: true },
    { nome: '2n  e  n', a: n => 2 * n, b: n => n, as: false },
  ];
  let k = 0, eps = 0.1, nn = 20;
  const nmax = 40;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: [0.5, 2.1], passoX: 5, passoY: .5 }), G => {
    const s = S[k], r = n => s.a(n) / s.b(n);
    G.fascia(1 - eps, 1 + eps, 'fascia'); G.orizz(1, 'lim');
    let N = 1; for (let n = 1; n <= 20000; n++) if (!(Math.abs(r(n) - 1) < eps - 1e-9)) N = n + 1;
    if (N <= nmax) G.vert(N - .5, 'taglio');
    puntiSucc(G, r, 1, nmax, 'c1', (n, y) => Math.abs(y - 1) < eps - 1e-9 ? 'c1' : 'cp');
    G.vert(nn, 'ax');
    const an = s.a(nn), bn = s.b(nn);
    const verdetto = s.as ? `<b class="si">Il rapporto tende a 1: aₙ ~ bₙ</b>` : `<b class="no">Il rapporto tende a 2, non a 1: non sono asintotiche</b>`;
    G.out.innerHTML = `ε = <b class="c2">${num(eps)}</b>: ${s.as ? `da <b>n ≥ ${N}</b> in poi il rapporto sta nella fascia` : 'il rapporto resta fuori dalla fascia'}. ${verdetto}.<br>` +
      `Alla linea nera, n = <b>${nn}</b>: aₙ = ${num5(an)}, bₙ = ${num5(bn)}, aₙ/bₙ = ${num5(an / bn)}, aₙ − bₙ = <b>${num5(an - bn)}</b>.`;
  }, G => G.presa('c2', () => [nmax + .2, 1 + eps], (x, y) => { eps = Math.max(.02, Math.min(.5, Math.abs(y - 1))); F.disegna(); }));
  F.costruisci();
  const i1 = cursore(el, 'ε', .02, .5, .01, eps, x => { eps = x; F.disegna(); });
  const i2 = cursore(el, 'n', 1, 40, 1, nn, x => { nn = x; F.disegna(); });
  const sync = F.disegna;
  F.disegna = () => { sync(); i1.value = eps; i1.nextElementSibling.textContent = num(eps); };
};

/* (1+α/n)^n → e^α; per α=1 si vede anche (1+1/n)^(n+1) che scende verso e */
VIZ.nepero05 = el => {
  let al = 1;
  const nmax = 30;
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const n0 = () => Math.max(1, Math.floor(-al) + 1);
  const f = n => Math.pow(1 + al / n, n);
  const F = figura(el, barra, () => {
    const ys = []; for (let n = n0(); n <= nmax; n++) ys.push(f(n));
    if (al === 1) for (let n = 1; n <= nmax; n++) ys.push(Math.pow(1 + 1 / n, n + 1));
    const lim = Math.exp(al); ys.push(lim);
    let lo = Math.min(...ys), hi = Math.max(...ys);
    const pad = Math.max((hi - lo) * .08, 0.02 * Math.max(1, Math.abs(lim)));
    if (al === 1) { lo = 2; hi = 4; }
    return { x: [0, nmax + 1], y: [lo - pad, hi + pad], passoX: 5 };
  }, G => {
    const lim = Math.exp(al);
    G.orizz(lim, 'lim');
    puntiSucc(G, f, n0(), nmax, 'c1');
    if (al === 1) puntiSucc(G, n => Math.pow(1 + 1 / n, n + 1), 1, nmax, 'cp');
    G.out.innerHTML = `α = <b class="c1">${num(al)}</b>: i punti blu (1 + α/n)ⁿ tendono a e^α ≈ <b>${num5(lim)}</b> (retta verde).` +
      (al === 1 ? ` I rossi (1 + 1/n)ⁿ⁺¹ scendono verso lo stesso e: per n = ${nmax} i due valori sono ${num5(f(nmax))} e ${num5(Math.pow(1 + 1 / nmax, nmax + 1))}.` : ` Per n = ${nmax}: ${num5(f(nmax))}.`);
  });
  F.costruisci();
  cursore(el, 'α', -3, 3, .5, al, x => { al = x; F.costruisci(); });
};

/* confronto tra infiniti: log10 di due successioni, e da dove in poi la seconda supera la prima */
VIZ.crescita05 = el => {
  const LF = [0]; for (let n = 1; n <= 3000; n++) LF[n] = LF[n - 1] + Math.log10(n);
  const lf = x => { const a = Math.floor(x), t = x - a; return a >= 3000 ? LF[3000] : LF[a] + t * (LF[a + 1] - LF[a]); };
  const P = [
    { nome: 'nᵇ  e  qⁿ', p: [{ n: 'b', min: 1, max: 8, s: 1, v: 3 }, { n: 'q', min: 1.1, max: 3, s: .1, v: 2 }],
      A: (n, p) => p[0] * Math.log10(n), B: (n, p) => n * Math.log10(p[1]), la: p => `n^${p[0]}`, lb: p => `${num(p[1])}^n`, mx: 2000 },
    { nome: 'qⁿ  e  n!', p: [{ n: 'q', min: 2, max: 10, s: 1, v: 3 }],
      A: (n, p) => n * Math.log10(p[0]), B: (n, p) => lf(n), la: p => `${p[0]}^n`, lb: () => 'n!', mx: 2000 },
    { nome: 'n!  e  nⁿ', p: [], A: (n) => lf(n), B: (n) => n * Math.log10(n), la: () => 'n!', lb: () => 'nⁿ', mx: 40, sempreB: true },
    { nome: '(log n)ᶜ  e  nᵇ (asse: t = log n)', p: [{ n: 'c', min: 1, max: 4, s: 1, v: 2 }, { n: 'b', min: .2, max: 1, s: .1, v: .5 }],
      A: (t, p) => p[0] * Math.log10(t), B: (t, p) => p[1] * t * Math.LOG10E, la: p => `(log n)^${p[0]}`, lb: p => `n^${num(p[1])}`, mx: 1000, cont: true },
  ];
  let k = 0, vals = P.map(s => s.p.map(q => q.v));
  const barra = barraScelta(el, P.map(s => s.nome), '', i => { k = i; build(); });
  const calcN = () => {                     /* primo indice da cui B supera A per sempre (fino al limite di ricerca) */
    const s = P[k], p = vals[k], step = s.cont ? .1 : 1, start = s.cont ? step : 1;
    let N = start;
    for (let t = start; t <= s.mx * (s.cont ? 1 : 1); t += step) if (!(s.B(t, p) > s.A(t, p) + 1e-9)) N = t + step;
    return N;
  };
  let G0 = null, N = 1;
  const F = figura(el, barra, () => {
    const s = P[k], p = vals[k]; N = calcN();
    const xmax = s.cont ? Math.min(s.mx, Math.max(10, Math.ceil(N * 1.6))) : Math.min(s.mx, s.sempreB ? s.mx : Math.max(20, Math.ceil(N * 1.6)));
    let ymax = Math.max(s.A(xmax, p), s.B(xmax, p)), ymin = Math.min(s.A(1, p), s.B(1, p), 0);
    if (s.cont) ymin = Math.min(0, s.A(1, p));
    return { x: [s.cont ? 0 : 0, xmax], y: [Math.floor(ymin) - 0.2, Math.ceil(ymax * 1.05)] };
  }, G => {
    const s = P[k], p = vals[k];
    const [a, b] = [Math.max(s.cont ? .5 : 1, 0.01), G.x1];
    G.curva(x => s.A(x, p), 'c1', [a, b], 300); G.curva(x => s.B(x, p), 'c2', [a, b], 300);
    if (!s.sempreB && N > 1 && N <= G.x1) G.vert(N - (s.cont ? 0 : .5), 'taglio');
    const unit = s.cont ? 't = log n' : 'n';
    const xl = s.cont ? `log n ≥ ${num5(N, 1)}, cioè n ≥ e^${num5(N, 1)}` : `n ≥ ${N}`;
    G.out.innerHTML = `<b class="c1">${s.la(p)}</b> (azzurro) e <b class="c2">${s.lb(p)}</b> (giallo), in scala log₁₀. ` +
      (s.sempreB ? `<b>nⁿ</b> sta sopra n! per ogni n ≥ 2, e il rapporto n!/nⁿ → 0.` : `Da <b>${xl}</b> in poi <b>${s.lb(p)} &gt; ${s.la(p)}</b> per sempre.`) +
      (s.cont ? ` (A destra della linea la potenza resta sopra il logaritmo: il sorpasso avviene molto lontano.)` : '');
  });
  const cur = [];
  const build = () => {
    el.querySelectorAll('.viz-cur label').forEach(l => l.remove());
    P[k].p.forEach((q, j) => cursore(el, q.n, q.min, q.max, q.s, vals[k][j], x => { vals[k][j] = x; F.costruisci(); }));
    F.costruisci();
  };
  build();
};
