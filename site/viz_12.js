/* ---------- tappa 12: Fermat, Rolle, Lagrange e monotonia ----------
   lagrange_12: secante tra A e B (maniglie) e punti c con tangente parallela.
   rolle_12: caso f(a)=f(b): punto c con tangente orizzontale (o ipotesi che manca).
   monotonia_12: segno di f' e crescenza/decrescenza, con punto trascinabile. */

const clamp_12 = (v, a, b) => Math.max(a, Math.min(b, v));

/* punti c in (a,b) con f'(c)=m: cambi di segno di f'-m su una griglia, poi bisezione; si salta chi contiene una singolarità */
function puntiC_12(d, m, a, b, sing) {
  const N = 600, out = [];
  const g = x => d(x) - m;
  const taglia = (u, v) => (sing || []).some(s => s > u && s < v);
  let u = a + (b - a) * 1e-4;
  for (let i = 1; i <= N; i++) {
    const v = a + (b - a) * (i / N - (i === N ? 1e-4 : 0));
    const gu = g(u), gv = g(v);
    if (isFinite(gu) && isFinite(gv) && !taglia(u, v)) {
      if (Math.abs(gu) < 1e-9) { if (!out.length || Math.abs(out[out.length - 1] - u) > 1e-3) out.push(u); }
      else if (gu * gv < 0) {
        let lo = u, hi = v;
        for (let j = 0; j < 50; j++) { const mid = (lo + hi) / 2; if (g(lo) * g(mid) <= 0) hi = mid; else lo = mid; }
        out.push((lo + hi) / 2);
      }
    }
    u = v;
  }
  return out;
}

VIZ.lagrange_12 = el => {
  const S = [
    { nome: 'x³−3x', f: x => x ** 3 - 3 * x, d: x => 3 * x * x - 3, x: [-2.5, 2.5], y: [-4, 4], a: -1.7, b: 1.9 },
    { nome: 'sin x', f: Math.sin, d: Math.cos, x: [0, 6.5], y: [-1.6, 1.6], a: .6, b: 4.2 },
    { nome: 'x²', f: x => x * x, d: x => 2 * x, x: [-1.5, 3.5], y: [-.5, 7], a: -.5, b: 3 },
    { nome: '|x|', f: Math.abs, d: x => Math.sign(x), x: [-2, 3], y: [-.4, 3.4], a: -1, b: 2.2, sing: [0] },
  ];
  let k = 0, a = S[0].a, b = S[0].b;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; a = S[i].a; b = S[i].b; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], fa = s.f(a), fb = s.f(b), m = (fb - fa) / (b - a);
    G.curva(s.f, 'c1');
    const retta = (x0, y0, mm, cls, w) => G.linea([G.x0, y0 + mm * (G.x0 - x0)], [G.x1, y0 + mm * (G.x1 - x0)], cls).setAttribute('stroke-width', w);
    retta(a, fa, m, 'c2', 2.2);
    const cs = puntiC_12(s.d, m, a, b, s.sing);
    cs.forEach(c => { retta(c, s.f(c), m, 'lim', 1.8); G.vert(c, 'taglio'); G.punto(c, s.f(c), 'ok', 'c'); });
    G.punto(a, fa, 'c2'); G.punto(b, fb, 'c2');
    const dentro = (s.sing || []).some(z => z > a && z < b);
    let t = `Pendenza della secante AB: <b class="c2">${num(m)}</b>`;
    if (Math.abs(m) < .03) t += ' (caso di Rolle: f(a) = f(b))';
    t += '. ';
    if (dentro) t += `<b class="no">f non è derivabile in 0, che sta in (a, b): il teorema non si applica</b>` + (cs.length ? '' : ' e infatti nessuna tangente è parallela alla secante.');
    else if (cs.length) t += `Tangente parallela (retta verde) in <b class="si">c = ${cs.map(num).join('; ')}</b>.`;
    else t += 'Tangente parallela in ogni punto: il grafico è un segmento di retta.';
    G.out.innerHTML = t;
  }, G => {
    G.presa('c2', () => [a, S[k].f(a)], (x) => { a = clamp_12(x, S[k].x[0] + .1, b - .3); F.disegna(); });
    G.presa('c2', () => [b, S[k].f(b)], (x) => { b = clamp_12(x, a + .3, S[k].x[1] - .1); F.disegna(); });
  });
  F.costruisci();
};

VIZ.rolle_12 = el => {
  const S = [
    { nome: '4x−x²', f: x => 4 * x - x * x, d: x => 4 - 2 * x, cen: 2, x: [-.5, 4.5], y: [-1, 5], lim: [.2, 1.9], a: .8 },
    { nome: 'sin x', f: Math.sin, d: Math.cos, cen: Math.PI / 2, x: [-.3, 3.5], y: [-.3, 1.4], lim: [.15, 1.45], a: .5 },
    { nome: '2−|x−2|', f: x => 2 - Math.abs(x - 2), d: x => -Math.sign(x - 2), cen: 2, x: [-.5, 4.5], y: [-1, 3], lim: [.2, 1.9], a: .8, sing: 2 },
  ];
  let k = 0, a = S[0].a;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; a = S[i].a; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], b = 2 * s.cen - a, fa = s.f(a);
    G.curva(s.f, 'c1');
    G.linea([G.x0, fa], [G.x1, fa], 'c2').setAttribute('stroke-width', 2.2);
    G.punto(a, fa, 'c2'); G.punto(b, s.f(b), 'c2');
    if (s.sing == null) {
      G.linea([s.cen - 1.2, s.f(s.cen)], [s.cen + 1.2, s.f(s.cen)], 'lim').setAttribute('stroke-width', 2);
      G.vert(s.cen, 'taglio'); G.punto(s.cen, s.f(s.cen), 'ok', 'c');
      G.out.innerHTML = `a = <b class="c2">${num(a)}</b>, b = <b class="c2">${num(b)}</b>, f(a) = f(b) = <b>${num(fa)}</b>. Tra a e b c'è <b class="si">c = ${num(s.cen)}</b> con tangente orizzontale: f′(c) = 0.`;
    } else {
      G.punto(s.cen, s.f(s.cen), 'cp', 'c?');
      G.out.innerHTML = `f(a) = f(b) = <b>${num(fa)}</b> e f è continua, ma <b class="no">non è derivabile in ${num(s.cen)}</b>: il grafico ha un picco, nessuna tangente orizzontale tra a e b. Rolle richiede la derivabilità in tutto (a, b).`;
    }
  }, G => G.presa('c2', () => [a, S[k].f(a)], x => { a = clamp_12(x, S[k].lim[0], S[k].lim[1]); F.disegna(); }));
  F.costruisci();
};

VIZ.monotonia_12 = el => {
  const S = [
    { nome: 'x³−3x', f: x => x ** 3 - 3 * x, d: x => 3 * x * x - 3, x: [-2.4, 2.4], y: [-3.5, 3.5], x0: -2,
      crit: [[-1, 'max rel.'], [1, 'min rel.']] },
    { nome: 'x³', f: x => x ** 3, d: x => 3 * x * x, x: [-1.6, 1.6], y: [-3.5, 3.5], x0: -1, crit: [[0, 'f′=0 ma non estremo']] },
    { nome: 'x·e⁻ˣ', f: x => x * Math.exp(-x), d: x => (1 - x) * Math.exp(-x), x: [-1, 5], y: [-1.1, 1.1], x0: -.6, crit: [[1, 'max rel.']] },
    { nome: '|x|', f: Math.abs, d: x => Math.sign(x), x: [-2, 2], y: [-.5, 2.5], x0: -1.3, crit: [[0, 'min: f non derivabile']] },
  ];
  let k = 0, x0 = S[0].x0;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; x0 = S[i].x0; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], N = 300;
    /* bande: verde dove f′>0, rosso dove f′<0 */
    let ini = G.x0, segno = Math.sign(s.d(G.x0 + 1e-4));
    const banda = (u, v, sg) => { if (sg === 0 || v - u < 1e-9) return; const r = G.fasciaX(u, v, 'fascia'); r.style.fill = sg > 0 ? 'var(--ok)' : 'var(--ko)'; r.style.opacity = .13; };
    for (let i = 1; i <= N; i++) {
      const x = G.x0 + (G.x1 - G.x0) * i / N, sg = Math.sign(s.d(i === N ? x - 1e-4 : x + 1e-5));
      if (sg !== segno) { banda(ini, x - (G.x1 - G.x0) / N / 2, segno); ini = x - (G.x1 - G.x0) / N / 2; segno = sg; }
    }
    banda(ini, G.x1, segno);
    G.curva(x => s.d(x), 'c2', [G.x0, G.x1], 300).setAttribute('stroke-dasharray', '5 3');
    G.curva(s.f, 'c1');
    s.crit.forEach(([cx, lab]) => { G.punto(cx, s.f(cx), 'cp'); G.testo(cx + .06 * (G.x1 - G.x0), s.f(cx) + .06 * (G.y1 - G.y0), lab, 'lb'); });
    const m = s.d(x0), f0 = s.f(x0), w = .12 * (G.x1 - G.x0);
    G.linea([x0 - w, f0 - m * w], [x0 + w, f0 + m * w], 'c2').setAttribute('stroke-width', 3);
    G.punto(x0, f0, 'c2');
    G.out.innerHTML = `In x₀ = <b class="c1">${num(x0)}</b>: <b class="c2">f′(x₀) = ${num(m)}</b> (curva gialla tratteggiata) ` +
      (m > 0.02 ? '<b class="si">positiva: f cresce qui</b>.' : m < -0.02 ? '<b class="no">negativa: f decresce qui</b>.' : 'nulla: tangente orizzontale.') +
      ' Verde: dove f′ &gt; 0; rosso: dove f′ &lt; 0.';
  }, G => G.presa('c1', () => [x0, S[k].f(x0)], x => { const s = S[k]; x0 = clamp_12(x, s.x[0] + .05, s.x[1] - .05); F.disegna(); }));
  F.costruisci();
};
