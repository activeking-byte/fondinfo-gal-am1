/* ---------- tappa 8: limiti di funzioni ----------
   Figure: epsdelta_08 (fascia ε e raggio δ), unilateri_08 (avvicinarsi da destra e da sinistra),
   ponte_08 (due successioni), ordini_08 (confronto di infinitesimi), asintoti_08 (distanza dall'asintoto). */
const fmt08 = v => !isFinite(v) ? (v > 0 ? '+∞' : '−∞') : num(v);
const lim08 = (v, a, b) => Math.min(b, Math.max(a, v));
/* disegna f su più pezzi (salti, buchi): ogni pezzo è un intervallo [a,b] */
function pezzi08(G, f, pezzi, cls) { pezzi.forEach(p => G.curva(f, cls, p, 600)); }
/* raggio massimo δ ≤ cap: |f(x)−l| < ε per 0<|x−x0|<δ, cercato campionando a passo cap/2000 */
function deltaMax08(f, x0, l, eps, cap) {
  const h = cap / 2000; let dmin = cap;
  for (const s of [1, -1]) {
    for (let k = 1; k <= 2000; k++) {
      const y = f(x0 + s * k * h);
      if (isFinite(y) && !(Math.abs(y - l) < eps - 1e-12)) { dmin = Math.min(dmin, (k - 1) * h); break; }
    }
  }
  return dmin;
}

/* fascia ε attorno a ℓ e raggio δ attorno a x0 */
VIZ.epsdelta_08 = el => {
  const S = [
    { nome: '3x−1 (x₀=2)', f: x => 3 * x - 1, x0: 2, l: 5, x: [0, 4], y: [0, 10], eps: 1.5, pezzi: [[0, 4]], pieno: true },
    { nome: '(x²−1)/(x−1) (x₀=1)', f: x => x === 1 ? NaN : (x * x - 1) / (x - 1), x0: 1, l: 2, x: [-1, 3], y: [-1, 5], eps: .8, pezzi: [[-1, 3]], pieno: false },
    { nome: 'x·sin(1/x) (x₀=0)', f: x => x === 0 ? NaN : x * Math.sin(1 / x), x0: 0, l: 0, x: [-.5, .5], y: [-.5, .5], eps: .2, pezzi: [[-.5, .5]], pieno: false },
    { nome: 'salto (x₀=1, ℓ=1?)', f: x => x < 1 ? x : x + 1, x0: 1, l: 1, x: [-1, 3], y: [-1, 4], eps: .5, pezzi: [[-1, 0.9999], [1.0001, 3]], pieno: false, nolim: true },
  ];
  let k = 0, eps = S[0].eps;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; eps = S[i].eps; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], cap = (s.x[1] - s.x[0]) / 2;
    G.fascia(s.l - eps, s.l + eps, 'fascia'); G.orizz(s.l, 'lim');
    const d = deltaMax08(s.f, s.x0, s.l, eps, cap);
    const ok = d > cap * 0.004;
    if (ok) G.fasciaX(s.x0 - d, s.x0 + d, 'fascia');
    G.vert(s.x0, 'taglio');
    pezzi08(G, s.f, s.pezzi, 'c1');
    if (s.pieno) G.punto(s.x0, s.l, 'c1'); else G.vuoto(s.x0, s.l, 'c1');
    if (s.nolim) { G.vuoto(s.x0, 2, 'c1'); G.punto(s.x0, 1, 'c1'); }
    G.out.innerHTML = ok
      ? `ε = <b class="c2">${num(eps)}</b> ⇒ δ = <b class="c1">${num(Math.round(d * 1000) / 1000)}</b>: per 0&lt;|x−x₀|&lt;δ il grafico sta nella fascia.`
      : `ε = <b class="c2">${num(eps)}</b>: <b class="no">nessun δ funziona</b> (a destra i valori restano lontani da ℓ): ℓ non è il limite.`;
  }, G => G.presa('c2', () => [S[k].x[1] - (S[k].x[1] - S[k].x[0]) * .08, S[k].l + eps], (x, y) => { eps = Math.max(.05, Math.min((S[k].y[1] - S[k].y[0]) / 3, Math.abs(y - S[k].l))); F.disegna(); }));
  F.costruisci();
  const inp = cursore(el, 'ε', .05, 2, .05, eps, x => { eps = x; F.disegna(); });
  const sync = F.disegna;
  F.disegna = () => { sync(); inp.value = eps; inp.nextElementSibling.textContent = num(eps); };
};

/* maniglia sull'asse x: f(x) mentre x si avvicina a x0 */
VIZ.unilateri_08 = el => {
  const S = [
    { nome: 'sin x / x', f: x => x === 0 ? NaN : Math.sin(x) / x, x: [-6, 6], y: [-.5, 1.5], pezzi: [[-6, 6]], vuoti: [[0, 1]], t: 'Da destra e da sinistra f → 1: il limite esiste e vale 1, anche se in 0 non è definita.' },
    { nome: '|x|/x', f: x => x === 0 ? NaN : Math.abs(x) / x, x: [-3, 3], y: [-2, 2], pezzi: [[-3, -.0001], [.0001, 3]], vuoti: [[0, 1], [0, -1]], t: 'Da destra 1, da sinistra −1: i limiti unilateri sono diversi, il limite non esiste (salto).' },
    { nome: '1/x', f: x => x === 0 ? NaN : 1 / x, x: [-3, 3], y: [-4, 4], pezzi: [[-3, 3]], vuoti: [], t: 'Da destra +∞, da sinistra −∞: asintoto verticale, il limite non esiste.' },
    { nome: '1/x²', f: x => x === 0 ? NaN : 1 / (x * x), x: [-2, 2], y: [0, 8], pezzi: [[-2, 2]], vuoti: [], t: 'Da entrambi i lati +∞: il limite esiste e vale +∞.' },
    { nome: 'sin(1/x)', f: x => x === 0 ? NaN : Math.sin(1 / x), x: [-.5, .5], y: [-1.5, 1.5], pezzi: [[-.5, .5]], vuoti: [], t: 'Il grafico oscilla sempre più fitto: nemmeno i limiti unilateri esistono.' },
  ];
  let k = 0, xh = 1.5;
  const reset = () => { const s = S[k]; xh = (s.x[1]) * .5; };
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; reset(); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], ya = lim08(0, s.y[0], s.y[1]);
    const N = k === 4 ? 3000 : 600;
    s.pezzi.forEach(p => G.curva(s.f, 'c1', p, N));
    s.vuoti.forEach(([a, b]) => G.vuoto(a, b, 'c1'));
    const y = s.f(xh);
    G.linea([xh, ya], [xh, lim08(y, s.y[0] - 1, s.y[1] + 1)], 'taglio');
    if (isFinite(y)) {
      G.linea([xh, lim08(y, s.y[0], s.y[1])], [s.x[0], lim08(y, s.y[0], s.y[1])], 'taglio');
      G.punto(xh, lim08(y, s.y[0], s.y[1]), 'c1');
    }
    const lato = xh > 0 ? 'destra' : 'sinistra';
    G.out.innerHTML = `x = <b class="c2">${num(Math.round(xh * 1000) / 1000)}</b> (da ${lato}) → f(x) = <b class="c1">${fmt08(y)}</b>. ${s.t}`;
  }, G => G.presa('c2', () => [xh, lim08(0, S[k].y[0], S[k].y[1])], (x, y) => { const s = S[k]; xh = lim08(x, s.x[0], s.x[1]); if (Math.abs(xh) < (s.x[1] - s.x[0]) / 3000) xh = (s.x[1] - s.x[0]) / 3000; F.disegna(); }));
  reset(); F.costruisci();
};

/* teorema ponte: due successioni x_n → 0 e i valori f(x_n) */
VIZ.ponte_08 = el => {
  const S = [
    { nome: 'sin(1/x)', f: x => Math.sin(1 / x), t: 'valori che tendono a 0 e a 1: il limite non esiste' , y: [-1.3, 1.3] },
    { nome: 'x·sin(1/x)', f: x => x * Math.sin(1 / x), t: 'entrambe le successioni di valori tendono a 0: coerente con il limite 0', y: [-.35, .65] },
  ];
  let k = 0, m = 4;
  const xn = n => 1 / (n * Math.PI), yn = n => 1 / (Math.PI / 2 + 2 * n * Math.PI);
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: [0, .7], y: S[k].y, passoX: .1 }), G => {
    const s = S[k];
    G.curva(s.f, 'c1', [.004, .7], 3000);
    for (let n = 1; n <= m; n++) { G.punto(xn(n), s.f(xn(n)), 'c1', null, 4.5); G.punto(yn(n), s.f(yn(n)), 'cp', null, 4.5); }
    G.out.innerHTML = `Con ${m} termini: <b class="c1">x<sub>n</sub> = 1/(nπ)</b> ha f(x<sub>n</sub>) = ${fmt08(Math.round(s.f(xn(m)) * 1000) / 1000)}; <b style="color:var(--vi)">y<sub>n</sub> = 1/(π/2+2nπ)</b> ha f(y<sub>n</sub>) = ${fmt08(Math.round(s.f(yn(m)) * 1000) / 1000)}: ${s.t}.`;
  });
  F.costruisci();
  cursore(el, 'n', 1, 12, 1, m, v => { m = v; F.disegna(); });
};

/* confronto di infinitesimi: f, g e il rapporto f/g vicino a 0 */
VIZ.ordini_08 = el => {
  const S = [
    { nome: 'x² e x', f: x => x * x, g: x => x, ln: 'x²', gn: 'x', t: 'f = o(g): il rapporto tende a 0' },
    { nome: '1−cos x e x²/2', f: x => 1 - Math.cos(x), g: x => x * x / 2, ln: '1−cos x', gn: 'x²/2', t: 'f ∼ g: il rapporto tende a 1' },
    { nome: 'sin x e 2x', f: x => Math.sin(x), g: x => 2 * x, ln: 'sin x', gn: '2x', t: 'stesso ordine: il rapporto tende a 1/2, non a 1' },
  ];
  let k = 0, xh = .9;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [0, 1.5], y: [0, 2], passoX: .5, passoY: .5 }), G => {
    const s = S[k];
    G.curva(s.f, 'c1', [0, 1.5], 300); G.curva(s.g, 'c2', [0, 1.5], 300);
    G.linea([xh, 0], [xh, 2], 'taglio');
    G.punto(xh, lim08(s.f(xh), 0, 2), 'c1'); G.punto(xh, lim08(s.g(xh), 0, 2), 'c2');
    const r = s.f(xh) / s.g(xh);
    G.out.innerHTML = `x = <b>${num(Math.round(xh * 100) / 100)}</b>: <b class="c1">f = ${s.ln}</b> = ${num(Math.round(s.f(xh) * 1000) / 1000)}, <b class="c2">g = ${s.gn}</b> = ${num(Math.round(s.g(xh) * 1000) / 1000)}, f/g = <b>${num(Math.round(r * 1000) / 1000)}</b>. Per x→0: ${s.t}.`;
  }, G => G.presa('c2', () => [xh, 0], (x) => { xh = lim08(x, .02, 1.45); F.disegna(); }));
  F.costruisci();
};

/* asintoti: la distanza tra la curva e l'asintoto per x grande */
VIZ.asintoti_08 = el => {
  const S = [
    { nome: '(x²+1)/(x−1)', f: x => (x * x + 1) / (x - 1), x: [-4, 8], y: [-8, 12], v: [1], as: x => x + 1, asn: 'y = x+1 (obliquo), x = 1 (verticale)' },
    { nome: 'e^(1/(9−x²))', f: x => Math.exp(1 / (9 - x * x)), x: [-8, 8], y: [0, 4], v: [-3, 3], as: () => 1, asn: 'y = 1 (orizzontale), x = ±3 (verticali)' },
    { nome: '2x+3·arctan x', f: x => 2 * x + 3 * Math.atan(x), x: [-6, 6], y: [-14, 14], v: [], as: x => 2 * x + 3 * Math.PI / 2, asn: 'y = 2x+3π/2 per +∞, y = 2x−3π/2 per −∞' },
    { nome: '∛(x³+6x²+x)', f: x => Math.cbrt(x * x * x + 6 * x * x + x), x: [-8, 8], y: [-8, 10], v: [], as: x => x + 2, asn: 'y = x+2 (a +∞ e a −∞)' },
  ];
  let k = 0, xh = 5;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; xh = lim08(xh, 3.3, S[i].x[1] - .2); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k];
    G.curva(s.f, 'c1', [s.x[0], s.x[1]], 800);
    s.v.forEach(a => G.vert(a, 'lim'));
    G.linea([s.x[0], s.as(s.x[0])], [s.x[1], s.as(s.x[1])], 'lim');
    if (k === 2) G.linea([s.x[0], 2 * s.x[0] - 3 * Math.PI / 2], [s.x[1], 2 * s.x[1] - 3 * Math.PI / 2], 'lim');
    const fy = s.f(xh), ay = s.as(xh);
    G.punto(xh, lim08(fy, s.y[0], s.y[1]), 'c1');
    G.linea([xh, fy], [xh, ay], 'taglio');
    G.out.innerHTML = `x = <b class="c2">${num(Math.round(xh * 10) / 10)}</b>: distanza verticale dalla retta di destra = <b>${num(Math.round(Math.abs(fy - ay) * 1000) / 1000)}</b>, e tende a 0 per x→+∞. Asintoti: ${s.asn}.`;
  }, G => G.presa('c2', () => [xh, lim08(0, S[k].y[0], S[k].y[1])], (x) => { const s = S[k]; xh = lim08(x, 3.3, s.x[1] - .2); F.disegna(); }));
  F.costruisci();
};
