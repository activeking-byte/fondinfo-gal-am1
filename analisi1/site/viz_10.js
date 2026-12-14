/* ---------- tappa 10: teoremi sulle funzioni continue ----------
   Figure: zeri_10 (bisezione), valori_10 (valori intermedi), weierstrass_10 (massimo e minimo),
   inversa_10 (grafico di f e della sua inversa). Usa lim08 e fmt08 definiti in viz_08.js (stesso bundle). */

/* bisezione: a ogni passo si dimezza l'intervallo mantenendo il cambio di segno */
VIZ.zeri_10 = el => {
  const S = [
    { nome: 'x³−x−1 su [1;2]', f: x => x * x * x - x - 1, a: 1, b: 2, x: [0, 2.5], y: [-2, 6], pezzi: [[0, 2.5]], t: '' },
    { nome: 'cos x − x su [0;1]', f: x => Math.cos(x) - x, a: 0, b: 1, x: [-.5, 1.5], y: [-1.5, 1.5], pezzi: [[-.5, 1.5]], t: '' },
    { nome: 'salto: manca la continuità', f: x => x < 1 ? x - 2 : x + 1, a: 0, b: 2, x: [-.5, 2.5], y: [-3, 4], pezzi: [[-.5, .9999], [1.0001, 2.5]], t: 'salto' },
    { nome: '1/x su [−1;1]: manca l\'intervallo', f: x => x === 0 ? NaN : 1 / x, a: -1, b: 1, x: [-1.5, 1.5], y: [-4, 4], pezzi: [[-1.5, -.01], [.01, 1.5]], t: 'buco' },
  ];
  let k = 0, a = 1, b = 2, n = 0, msg = '';
  const reset = () => { a = S[k].a; b = S[k].b; n = 0; msg = ''; };
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; reset(); F.costruisci(); });
  const bt = document.createElement('div'); bt.className = 'viz-cur'; el.appendChild(bt);
  const mk = (txt, fn) => { const q = document.createElement('button'); q.className = 'btn'; q.textContent = txt; q.onclick = fn; bt.appendChild(q); };
  mk('Passo di bisezione', () => {
    const s = S[k], m = (a + b) / 2, fm = s.f(m);
    if (!isFinite(fm)) { msg = 'Il punto medio non appartiene al dominio: il procedimento si blocca.'; F.disegna(); return; }
    if (s.f(a) * fm <= 0) b = m; else a = m;
    n++; msg = ''; F.disegna();
  });
  mk('Da capo', () => { reset(); F.disegna(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k];
    G.fasciaX(a, b, 'fascia');
    s.pezzi.forEach(p => G.curva(s.f, 'c1', p, 600));
    G.vert(a, 'taglio'); G.vert(b, 'taglio');
    const fa = s.f(a), fb = s.f(b);
    if (isFinite(fa)) G.punto(a, lim08(fa, s.y[0], s.y[1]), 'cp'); if (isFinite(fb)) G.punto(b, lim08(fb, s.y[0], s.y[1]), 'ok');
    const sg = v => isFinite(v) ? (v > 0 ? '+' : v < 0 ? '−' : '0') : '?';
    let t = `Passo ${n}: [${num(Math.round(a * 10000) / 10000)} ; ${num(Math.round(b * 10000) / 10000)}], lunghezza ${num(Math.round((b - a) * 10000) / 10000)}; segni di f agli estremi: ${sg(fa)} e ${sg(fb)}.`;
    if (s.t === 'salto' && n >= 6) t += ' <b class="no">L\'intervallo si stringe verso il salto in x = 1, dove f non si annulla.</b>';
    else if (s.t === '') t += ' <b class="si">Il cambio di segno si conserva: dentro c\'è uno zero.</b>';
    if (msg) t += ' <b class="no">' + msg + '</b>';
    G.out.innerHTML = t;
  });
  reset(); F.costruisci();
};

/* valori intermedi: la maniglia sceglie il livello c, si cercano le x con f(x)=c */
VIZ.valori_10 = el => {
  const S = [
    { nome: 'continua su [−1,5;1,5]', f: x => x * x * x - x, x: [-1.6, 1.6], y: [-2.5, 2.5], pezzi: [[-1.5, 1.5]], c: .8 },
    { nome: 'con un salto', f: x => x < .5 ? x : x + 1.5, x: [-.2, 2.2], y: [-.5, 4], pezzi: [[0, .4999], [.5, 2]], c: 1.2 },
    { nome: '1/x su [−2;−1/2]∪[1/2;2]', f: x => 1 / x, x: [-2.2, 2.2], y: [-3, 3], pezzi: [[-2, -.5], [.5, 2]], c: 0 },
  ];
  let k = 0, c = S[0].c;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; c = S[i].c; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], sol = [];
    G.orizz(c, 'lim');
    s.pezzi.forEach(p => {
      G.curva(s.f, 'c1', p, 600);
      const N = 3000;
      for (let i = 0; i < N; i++) {
        const x1 = p[0] + (p[1] - p[0]) * i / N, x2 = p[0] + (p[1] - p[0]) * (i + 1) / N;
        const d1 = s.f(x1) - c, d2 = s.f(x2) - c;
        if (d1 === 0 || d1 * d2 < 0) sol.push((x1 + x2) / 2);
      }
    });
    sol.forEach(xx => { G.punto(xx, c, 'ok', null, 5); G.linea([xx, c], [xx, lim08(0, s.y[0], s.y[1])], 'taglio'); });
    let t = `Livello c = <b class="c2">${num(Math.round(c * 100) / 100)}</b>: `;
    t += sol.length ? `<b class="si">${sol.length} punt${sol.length === 1 ? 'o' : 'i'} con f(x)=c</b>.` : '<b class="no">nessun punto con f(x)=c</b>' + (k === 1 ? ' (c cade nel salto: i valori tra 0,5 e 2 non sono assunti)' : k === 2 ? ' (il dominio non è un intervallo: f(−2)&lt;0&lt;f(2) ma lo 0 non è assunto)' : '') + '.';
    G.out.innerHTML = t;
  }, G => G.presa('c2', () => [S[k].x[0] + (S[k].x[1] - S[k].x[0]) * .06, c], (x, y) => { c = lim08(y, S[k].y[0] + .1, S[k].y[1] - .1); F.disegna(); }));
  F.costruisci();
};

/* Weierstrass: massimo e minimo assoluti, e che cosa succede se cade un'ipotesi */
VIZ.weierstrass_10 = el => {
  const S = [
    { nome: 'continua su [0;3]', f: x => x * x - 2 * x, x: [-.5, 3.5], y: [-1.5, 3.5], pezzi: [[0, 3]], chiusi: [[0, 0, 'p'], [3, 3, 'p']], sup: 3, inf: -1, t: 'massimo 3 in x=3, minimo −1 in x=1: entrambi assunti.' },
    { nome: 'x su (0;1) aperto', f: x => x, x: [-.3, 1.3], y: [-.3, 1.3], pezzi: [[0, 1]], chiusi: [[0, 0, 'v'], [1, 1, 'v']], sup: 1, inf: 0, t: 'estremi 0 e 1 non assunti: né massimo né minimo.' },
    { nome: 'discontinua su [0;1]', f: x => x < 1 ? x : 0, x: [-.3, 1.3], y: [-.3, 1.3], pezzi: [[0, .9999]], chiusi: [[0, 0, 'p'], [1, 1, 'v'], [1, 0, 'p']], sup: 1, inf: 0, t: 'sup 1 non assunto: manca la continuità in x=1.' },
    { nome: '1/x su (0;1]', f: x => 1 / x, x: [-.3, 1.3], y: [-.5, 6], pezzi: [[.15, 1.3]], chiusi: [[1, 1, 'p']], sup: Infinity, inf: 1, t: 'illimitata superiormente: nessun massimo.' },
    { nome: 'x/(1+x) su [0;+∞)', f: x => x / (1 + x), x: [-.5, 9], y: [-.3, 1.3], pezzi: [[0, 9]], chiusi: [[0, 0, 'p']], sup: 1, inf: 0, t: 'sup 1 mai raggiunto: l\'intervallo non è limitato.' },
  ];
  let k = 0, xh = .5;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; xh = Math.min(S[i].x[1] - .2, Math.max(S[i].x[0] + .1, .5)); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k];
    if (isFinite(s.sup)) G.orizz(s.sup, 'lim'); G.orizz(s.inf, 'lim');
    s.pezzi.forEach(p => G.curva(s.f, 'c1', p, 600));
    s.chiusi.forEach(([a, b, t]) => t === 'p' ? G.punto(a, b, 'c1') : G.vuoto(a, b, 'c1'));
    const y = s.f(xh);
    if (isFinite(y)) { G.punto(xh, lim08(y, s.y[0], s.y[1]), 'cp'); G.linea([xh, lim08(y, s.y[0], s.y[1])], [s.x[0], lim08(y, s.y[0], s.y[1])], 'taglio'); }
    G.out.innerHTML = `x = ${num(Math.round(xh * 100) / 100)}, f(x) = <b class="c1">${fmt08(Math.round(y * 1000) / 1000)}</b>. Estremo superiore ${fmt08(s.sup)}, inferiore ${fmt08(s.inf)}: ${s.t}`;
  }, G => G.presa('c2', () => [xh, lim08(0, S[k].y[0], S[k].y[1])], x => { const s = S[k]; xh = lim08(x, Math.max(s.x[0] + .02, s.pezzi[0][0] + .01), Math.min(s.x[1] - .02, s.pezzi[s.pezzi.length - 1][1])); F.disegna(); }));
  F.costruisci();
};

/* continuità dell'inversa: il grafico di g si ottiene riflettendo quello di f rispetto alla bisettrice */
function poli10(G, f, a, b, scambia, cls) {
  const N = 240; let prec = null;
  for (let i = 0; i <= N; i++) {
    const t = a + (b - a) * i / N, v = f(t);
    if (!isFinite(v)) { prec = null; continue; }
    const p = scambia ? [v, t] : [t, v];
    if (prec) G.linea(prec, p, cls);
    prec = p;
  }
}
VIZ.inversa_10 = el => {
  const S = [
    { nome: 'x³ su [−1,4;1,4]', f: x => x * x * x, g: y => Math.cbrt(y), pf: [[-1.4, 1.4]], pg: [[-2.74, 2.74]], x: [-3, 3], y: [-3, 3], t: 'f continua e strettamente crescente su un intervallo: l\'inversa è continua.' },
    { nome: 'eˣ su [−2;1,4]', f: x => Math.exp(x), g: y => Math.log(y), pf: [[-2, 1.4]], pg: [[.135, 4.05]], x: [-3, 4], y: [-3, 4], t: 'f continua e strettamente crescente su un intervallo: l\'inversa (log) è continua.' },
    { nome: 'dominio [0;1)∪[2;3]', f: x => x < 1.5 ? x : x - 1, g: y => y < 1 ? y : y + 1, pf: [[0, .999], [2, 3]], pg: [[0, .999], [1, 2]], x: [0, 3.2], y: [0, 3.2], t: 'f è continua, iniettiva, ma il dominio non è un intervallo: l\'inversa ha un salto in 1.' },
  ];
  let k = 0, xh = .8;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; xh = [.8, .7, .5][i]; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y, passoX: 1, passoY: 1 }), G => {
    const s = S[k];
    G.linea([s.x[0], s.x[0]], [s.x[1], s.x[1]], 'lim');
    s.pf.forEach(p => poli10(G, s.f, p[0], p[1], false, 'cv c1'));
    s.pg.forEach(p => poli10(G, s.g, p[0], p[1], false, 'cv c2'));
    if (k === 2) { G.vuoto(1, 1, 'c1'); G.punto(2, 1, 'c1'); G.vuoto(1, 1, 'c2'); G.punto(1, 2, 'c2'); }
    const y = s.f(xh);
    G.punto(xh, y, 'c1', null, 4); G.punto(y, xh, 'c2', null, 4);
    G.out.innerHTML = `Il punto (${num(Math.round(xh * 100) / 100)} ; ${num(Math.round(y * 100) / 100)}) di f corrisponde al punto simmetrico (${num(Math.round(y * 100) / 100)} ; ${num(Math.round(xh * 100) / 100)}) del grafico dell'inversa. ${s.t}`;
  }, G => G.presa('c2', () => [xh, 0], x => { const s = S[k]; const lo = s.pf[0][0] + .02, hi = s.pf[s.pf.length - 1][1] - .02; xh = lim08(x, lo, hi); if (k === 2 && xh > .999 && xh < 2) xh = xh < 1.5 ? .98 : 2; F.disegna(); }));
  F.costruisci();
};
