/* ---------- tappa 9: funzioni continue ----------
   Figure: contdelta_09 (continuità con ε e δ), discont_09 (galleria delle discontinuità),
   prolung_09 (prolungamento continuo), parametri_09 (parametri che rendono continua una funzione a tratti).
   Usa lim08 e deltaMax08 definiti in viz_08.js (stesso bundle). */

/* continuità in x0: la fascia ε è centrata su f(x0), non su un limite */
VIZ.contdelta_09 = el => {
  const S = [
    { nome: 'continua', f: x => .5 * x * x + .5, v0: 1, x0: 1, x: [-1, 3], y: [0, 5], eps: .8, pezzi: [[-1, 3]], marche: [['p', 1, 1]], t: 'f è continua in x₀: ogni ε ha il suo δ.' },
    { nome: 'valore sbagliato', f: x => x + 1, v0: 3, x0: 1, x: [-1, 3], y: [-1, 5], eps: .6, pezzi: [[-1, 3]], marche: [['v', 1, 2], ['p', 1, 3]], t: 'Il limite è 2 ma f(x₀)=3: se ε&lt;1 nessun δ funziona.' },
    { nome: 'salto', f: x => x < 1 ? x : x + 1, v0: 2, x0: 1, x: [-1, 3], y: [-1, 4], eps: .5, pezzi: [[-1, .9999], [1.0001, 3]], marche: [['v', 1, 1], ['p', 1, 2]], t: 'A destra i valori sono vicini a f(x₀)=2, a sinistra no: serve ε abbastanza grande.' },
    { nome: '1/x e f(0)=0', f: x => x === 0 ? 0 : 1 / x, v0: 0, x0: 0, x: [-2, 2], y: [-4, 4], eps: .8, pezzi: [[-2, -.01], [.01, 2]], marche: [['p', 0, 0]], t: 'Vicino a 0 il grafico esce da ogni fascia: nessun δ.' },
  ];
  let k = 0, eps = S[0].eps;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; eps = S[i].eps; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], cap = (s.x[1] - s.x[0]) / 2;
    G.fascia(s.v0 - eps, s.v0 + eps, 'fascia'); G.orizz(s.v0, 'lim');
    const d = deltaMax08(s.f, s.x0, s.v0, eps, cap);
    const ok = d > cap * 0.004;
    if (ok) G.fasciaX(s.x0 - d, s.x0 + d, 'fascia');
    G.vert(s.x0, 'taglio');
    s.pezzi.forEach(p => G.curva(s.f, 'c1', p, 600));
    s.marche.forEach(([t, a, b]) => t === 'p' ? G.punto(a, b, 'c1') : G.vuoto(a, b, 'c1'));
    G.out.innerHTML = ok
      ? `ε = <b class="c2">${num(eps)}</b> attorno a f(x₀) = ${num(s.v0)} ⇒ δ = <b class="c1">${num(Math.round(d * 1000) / 1000)}</b>. ${s.t}`
      : `ε = <b class="c2">${num(eps)}</b>: <b class="no">nessun δ</b>. ${s.t}`;
  }, G => G.presa('c2', () => [S[k].x[1] - (S[k].x[1] - S[k].x[0]) * .08, S[k].v0 + eps], (x, y) => { eps = Math.max(.05, Math.min(2, Math.abs(y - S[k].v0))); F.disegna(); }));
  F.costruisci();
  const inp = cursore(el, 'ε', .05, 2, .05, eps, x => { eps = x; F.disegna(); });
  const sync = F.disegna;
  F.disegna = () => { sync(); inp.value = eps; inp.nextElementSibling.textContent = num(eps); };
};

/* classificazione delle discontinuità, con maniglia sull'asse x per leggere f(x) vicino a 0 */
VIZ.discont_09 = el => {
  const S = [
    { nome: 'continua', f: x => x * x, x: [-2, 2], y: [-.5, 4], pezzi: [[-2, 2]], marche: [['p', 0, 0]], t: '<b class="si">continua</b>: limite = f(0) = 0.' },
    { nome: 'eliminabile', f: x => x === 0 ? NaN : Math.sin(x) / x, x: [-6, 6], y: [-.5, 1.5], pezzi: [[-6, 6]], marche: [['v', 0, 1], ['p', 0, 0]], t: 'limite 1 da entrambi i lati, ma f(0)=0: discontinuità <b>eliminabile</b> (si ripara ponendo f(0)=1).' },
    { nome: 'salto (I specie)', f: x => x === 0 ? NaN : Math.atan(1 / x), x: [-4, 4], y: [-2, 2], pezzi: [[-4, -.0001], [.0001, 4]], marche: [['v', 0, Math.PI / 2], ['v', 0, -Math.PI / 2]], t: 'limiti unilateri finiti e diversi (±π/2): <b>salto</b>, discontinuità di I specie.' },
    { nome: '1/x (II specie)', f: x => x === 0 ? NaN : 1 / x, x: [-3, 3], y: [-4, 4], pezzi: [[-3, 3]], marche: [], t: 'limiti unilateri infiniti (−∞ e +∞): discontinuità di <b>II specie</b>.' },
    { nome: '1/x² (II specie)', f: x => x === 0 ? NaN : 1 / (x * x), x: [-2, 2], y: [0, 8], pezzi: [[-2, 2]], marche: [], t: 'limite +∞: discontinuità di <b>II specie</b> (il limite esiste, ma non è finito).' },
    { nome: 'sin(1/x)', f: x => x === 0 ? NaN : Math.sin(1 / x), x: [-.5, .5], y: [-1.5, 1.5], pezzi: [[-.5, .5]], marche: [], t: 'limiti unilaterali inesistenti: discontinuità di <b>II specie</b>.' },
  ];
  let k = 0, xh = 1;
  const reset = () => { xh = S[k].x[1] * .4; };
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; reset(); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], ya = lim08(0, s.y[0], s.y[1]);
    s.pezzi.forEach(p => G.curva(s.f, 'c1', p, k === 5 ? 3000 : 600));
    s.marche.forEach(([t, a, b]) => t === 'p' ? G.punto(a, b, 'cp') : G.vuoto(a, b, 'c1'));
    const y = s.f(xh);
    if (isFinite(y)) { G.linea([xh, ya], [xh, lim08(y, s.y[0], s.y[1])], 'taglio'); G.punto(xh, lim08(y, s.y[0], s.y[1]), 'c1'); }
    G.out.innerHTML = `x = ${num(Math.round(xh * 1000) / 1000)}: f(x) = <b class="c1">${fmt08(y)}</b>. ${s.t}`;
  }, G => G.presa('c2', () => [xh, lim08(0, S[k].y[0], S[k].y[1])], x => { const s = S[k]; xh = lim08(x, s.x[0], s.x[1]); if (Math.abs(xh) < (s.x[1] - s.x[0]) / 3000) xh = (s.x[1] - s.x[0]) / 3000; F.disegna(); }));
  reset(); F.costruisci();
};

/* prolungamento continuo: il valore c = F(0) rende F continua solo se c è il limite */
VIZ.prolung_09 = el => {
  const S = [
    { nome: 'sin x / x', f: x => x === 0 ? NaN : Math.sin(x) / x, l: 1, x: [-6, 6], y: [-.5, 2], t: 'limite 1' },
    { nome: '(e^x−1)/x', f: x => x === 0 ? NaN : (Math.exp(x) - 1) / x, l: 1, x: [-3, 2], y: [-.5, 4], t: 'limite 1' },
    { nome: '|x|/x', f: x => x === 0 ? NaN : Math.abs(x) / x, l: null, x: [-3, 3], y: [-2, 2], t: 'limiti unilateri 1 e −1' },
    { nome: '1/x', f: x => x === 0 ? NaN : 1 / x, l: null, x: [-3, 3], y: [-4, 4], t: 'limiti unilateri ±∞' },
  ];
  let k = 0, c = 0;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k];
    G.curva(s.f, 'c1', [s.x[0], s.x[1]], 600);
    const cv = lim08(c, s.y[0], s.y[1]);
    const ok = s.l !== null && Math.abs(c - s.l) < 0.026;
    if (s.l !== null) G.vuoto(0, s.l, 'c1');
    G.punto(0, cv, ok ? 'ok' : 'cp', null, 5);
    G.out.innerHTML = s.l === null
      ? `Qui ${s.t}: nessun valore c rende continua la funzione prolungata (il limite non esiste o è infinito).`
      : `F(0) = c = <b class="c2">${num(c)}</b>. ${ok ? '<b class="si">F è continua in 0</b>: c coincide con il limite ' + s.l + '.' : '<b class="no">F non è continua in 0</b>: il limite è ' + s.l + ' (' + s.t + ') e c è diverso.'}`;
  });
  F.costruisci();
  cursore(el, 'c', -1, 3, .05, c, v => { c = v; F.disegna(); });
};

/* funzione a tratti con due parametri: continua in 0 solo per 3α = β = 2 */
VIZ.parametri_09 = el => {
  let al = 1, be = 1;
  const fL = x => al * (Math.sqrt(1 + 6 * Math.abs(x)) - 1) / Math.abs(x);
  const fR = x => (1 - Math.cos(2 * x)) / (x * Math.log(1 + x));
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => ({ x: [-2, 2], y: [-.5, 5], passoY: 1 }), G => {
    G.curva(fL, 'c1', [-2, -.004], 400); G.curva(fR, 'c2', [.004, 2], 400);
    G.vuoto(0, 3 * al, 'c1'); G.vuoto(0, 2, 'c2');
    const ok = Math.abs(3 * al - 2) < .015 && Math.abs(be - 2) < .03;
    G.punto(0, be, ok ? 'ok' : 'cp', null, 5);
    G.orizz(2, 'lim');
    G.out.innerHTML = `Limite sinistro 3α = <b class="c1">${num(Math.round(3 * al * 100) / 100)}</b>, limite destro = <b class="c2">2</b>, f(0) = β = <b>${num(be)}</b>. ` + (ok ? '<b class="si">Continua in 0.</b>' : '<b class="no">Non continua in 0</b> (servono i tre valori uguali).');
  });
  F.costruisci();
  cursore(el, 'α', 0, 1.5, .01, al, v => { al = v; F.disegna(); });
  cursore(el, 'β', 0, 4, .05, be, v => { be = v; F.disegna(); });
};
