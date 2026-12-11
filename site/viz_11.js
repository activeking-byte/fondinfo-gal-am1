/* ---------- tappa 11: la derivata ----------
   secante_11: la secante per P e Q diventa tangente quando h -> 0 (maniglia su Q e cursore su h).
   tangente_11: punto trascinabile sul grafico, retta tangente e pendenza; nei punti di non derivabilità
   si vedono le due derivate unilatere. Usa grafico(), figura(), barraScelta(), cursore() di viz3.js e viz2.js. */

const cbrt_11 = x => Math.cbrt(x);
const clamp_11 = (v, a, b) => Math.max(a, Math.min(b, v));

VIZ.secante_11 = el => {
  const S = [
    { nome: 'x²', f: x => x * x, d: x => 2 * x, x: [-1, 3.2], y: [-1, 7], x0: 1, h: [-2, 2] },
    { nome: 'sin x', f: Math.sin, d: Math.cos, x: [-1, 6], y: [-1.6, 1.6], x0: 1, h: [-2, 3] },
    { nome: '√x', f: x => Math.sqrt(Math.max(0, x)), d: x => .5 / Math.sqrt(x), x: [-.5, 5], y: [-.5, 3], x0: 1, h: [-.95, 3.5] },
  ];
  let k = 0, h = 1.5;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => {
    k = i; h = Math.min(1.5, S[i].h[1]);
    inp.min = S[i].h[0]; inp.max = S[i].h[1]; F.costruisci();
  });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], x0 = s.x0, f0 = s.f(x0), m0 = s.d(x0);
    G.curva(s.f, 'c1', [Math.max(s.x[0], s.nome === '√x' ? 0 : s.x[0]), s.x[1]]);
    G.linea([G.x0, f0 + m0 * (G.x0 - x0)], [G.x1, f0 + m0 * (G.x1 - x0)], 'lim').setAttribute('stroke-width', 2);
    if (Math.abs(h) > 1e-9) {
      const x1 = x0 + h, f1 = s.f(x1), m = (f1 - f0) / h;
      G.linea([x0, f0], [x1, f0], 'taglio'); G.linea([x1, f0], [x1, f1], 'taglio');
      G.linea([G.x0, f0 + m * (G.x0 - x0)], [G.x1, f0 + m * (G.x1 - x0)], 'c2').setAttribute('stroke-width', 2.2);
      G.punto(x1, f1, 'c2');
      G.out.innerHTML = `h = <b class="c2">${num(h)}</b>: la secante per P e Q ha pendenza <b class="c2">${num(m)}</b> (rapporto incrementale). La tangente in P ha pendenza <b class="si">${num(m0)}</b>.`;
    } else {
      G.out.innerHTML = `h = 0: Q coincide con P e la secante non è definita. La retta verde (tangente) ha pendenza <b class="si">${num(m0)}</b>, il limite dei rapporti incrementali.`;
    }
    G.punto(x0, f0, 'c1', 'P');
  }, G => G.presa('c2', () => [S[k].x0 + h, S[k].f(S[k].x0 + h)], (x, y) => {
    h = clamp_11(x - S[k].x0, S[k].h[0], S[k].h[1]); F.disegna();
  }));
  const inp = cursore(el, 'h', S[0].h[0], S[0].h[1], .05, h, x => { h = x; F.disegna(); });
  F.costruisci();
  const sync = F.disegna;
  F.disegna = () => { sync(); inp.value = h; inp.nextElementSibling.textContent = num(h); };
  F.disegna();
};

VIZ.tangente_11 = el => {
  const INF = Infinity;
  const S = [
    { nome: 'x³−3x', f: x => x ** 3 - 3 * x, dl: x => 3 * x * x - 3, dr: x => 3 * x * x - 3, x: [-2.4, 2.4], y: [-3.5, 3.5], x0: -1.3 },
    { nome: 'sin x', f: Math.sin, dl: Math.cos, dr: Math.cos, x: [-1, 7], y: [-1.6, 1.6], x0: 1 },
    { nome: '|x|', f: Math.abs, dl: () => -1, dr: () => 1, x: [-2, 2], y: [-.4, 2.2], x0: .8, sing: 0 },
    { nome: '∛x', f: cbrt_11, dl: x => 1 / (3 * Math.abs(x) ** (2 / 3)), dr: x => 1 / (3 * Math.abs(x) ** (2 / 3)), x: [-2, 2], y: [-1.8, 1.8], x0: .8, sing: 0, sx: [INF, INF] },
    { nome: '∛(x²)', f: x => Math.abs(x) ** (2 / 3), dl: x => (2 / 3) * Math.sign(x) / Math.abs(x) ** (1 / 3), dr: x => (2 / 3) * Math.sign(x) / Math.abs(x) ** (1 / 3), x: [-2, 2], y: [-.3, 2.2], x0: .8, sing: 0, sx: [-INF, INF] },
  ];
  let k = 0, x0 = S[0].x0;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; x0 = S[i].x0; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], f0 = s.f(x0), sing = s.sing != null && Math.abs(x0 - s.sing) < 1e-9;
    G.curva(s.f, 'c1');
    if (!sing) {
      const m = s.dr(x0);
      G.linea([G.x0, f0 + m * (G.x0 - x0)], [G.x1, f0 + m * (G.x1 - x0)], 'c2').setAttribute('stroke-width', 2.2);
      G.linea([x0, f0], [x0 + 1, f0], 'taglio'); G.linea([x0 + 1, f0], [x0 + 1, f0 + m], 'taglio');
      G.out.innerHTML = `Punto di ascissa <b class="c1">${num(x0)}</b>: la tangente ha pendenza <b class="c2">f′(x₀) = ${num(m)}</b>` +
        (Math.abs(m) < .03 ? ' (retta orizzontale: punto stazionario).' : m > 0 ? ': il grafico sale.' : ': il grafico scende.');
    } else if (s.sx) {
      G.vert(x0, 'c2').setAttribute('stroke-width', 2.2);
      G.out.innerHTML = s.sx[0] === s.sx[1]
        ? `Tangente <b class="c2">verticale</b>: il rapporto incrementale va a +∞ da entrambi i lati, f′(0) = +∞. È un <b>flesso a tangente verticale</b>.`
        : `Da sinistra il rapporto incrementale va a −∞, da destra a +∞: f′₋(0) = −∞, f′₊(0) = +∞. È una <b>cuspide</b>.`;
    } else {
      const ml = s.dl(x0 - 1e-6), mr = s.dr(x0 + 1e-6);
      G.linea([x0, f0], [G.x1, f0 + mr * (G.x1 - x0)], 'c2').setAttribute('stroke-width', 2.2);
      G.linea([G.x0, f0 + ml * (G.x0 - x0)], [x0, f0], 'cp').setAttribute('stroke-width', 2.2);
      G.out.innerHTML = `In 0 le due semirette hanno pendenze diverse: f′₋(0) = <b class="no">${num(ml)}</b>, f′₊(0) = <b class="c2">${num(mr)}</b>. È un <b>punto angoloso</b>: non esiste la tangente.`;
    }
    G.punto(x0, f0, 'c2');
  }, G => G.presa('c2', () => [x0, S[k].f(x0)], (x, y) => {
    const s = S[k];
    x0 = clamp_11(x, s.x[0] + .05, s.x[1] - .05);
    if (s.sing != null && Math.abs(x0 - s.sing) < .15) x0 = s.sing;
    F.disegna();
  }));
  F.costruisci();
};
