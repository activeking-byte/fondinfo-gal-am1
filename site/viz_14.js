/* ---------- Tappa 14: convessita' e studio di funzione ----------
   corde_14: corde e convessita'; tangente_14: retta tangente sopra/sotto il grafico; studio_14: segno di f' e f'' lungo il grafico. */

/* derivate numeriche per le figure delle corde e della tangente */
const der1_14 = (f, x) => (f(x + 1e-5) - f(x - 1e-5)) / 2e-5;
const der2_14 = (f, x) => (f(x + 1e-3) - 2 * f(x) + f(x - 1e-3)) / 1e-6;
const clamp_14 = (v, a, b) => Math.max(a, Math.min(b, v));

/* convessa / concava / ne' l'una ne' l'altra su [a,b], controllando molte corde */
function classifica_14(f, a, b) {
  let conv = true, conc = true;
  const N = 36;
  for (let i = 0; i < N; i++) for (let j = i + 1; j <= N; j++) {
    const p = a + (b - a) * i / N, q = a + (b - a) * j / N;
    for (const l of [.25, .5, .75]) {
      const d = f(l * q + (1 - l) * p) - (l * f(q) + (1 - l) * f(p));
      if (d > 1e-9) conv = false;
      if (d < -1e-9) conc = false;
    }
  }
  return conv && conc ? 'sia convessa sia concava (è una retta)' : conv ? 'convessa' : conc ? 'concava' : 'né convessa né concava';
}

/* corde: x0, x1 trascinabili, lambda con il cursore */
VIZ.corde_14 = el => {
  const S = [
    { nome: 'x²', f: x => x * x, x: [-2.2, 2.2], y: [-.5, 5], a: -1.5, b: 1.8 },
    { nome: '√x', f: x => Math.sqrt(Math.max(x, 0)), x: [0, 6.5], y: [-.5, 3], a: 1, b: 5 },
    { nome: '|x|', f: x => Math.abs(x), x: [-3, 3], y: [-.5, 3.5], a: -2, b: 1.5 },
    { nome: 'sin x', f: x => Math.sin(x), x: [0, 6.4], y: [-1.5, 1.5], a: .6, b: 5.4 },
    { nome: 'x³', f: x => x * x * x, x: [-2, 2], y: [-9, 9], a: -1.7, b: 1.2 },
    { nome: 'eˣ', f: x => Math.exp(x), x: [-2.2, 2], y: [-.5, 8], a: -1.6, b: 1.5 },
  ];
  let k = 0, a = S[0].a, b = S[0].b, lam = .5;
  const barra = barraScelta(el, S.map(s => s.nome), 'f(x) = ', i => { k = i; a = S[i].a; b = S[i].b; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], f = s.f;
    G.curva(f, 'c1');
    const z = lam * b + (1 - lam) * a, q = lam * f(b) + (1 - lam) * f(a);
    G.linea([a, f(a)], [b, f(b)], 'cv c2');
    G.linea([z, f(z)], [z, q], 'taglio');
    G.punto(a, f(a), 'c1', 'x₀'); G.punto(b, f(b), 'c1', 'x₁');
    G.punto(z, q, 'c2'); G.punto(z, f(z), 'cp');
    const fz = f(z), tipo = classifica_14(f, s.x[0], s.x[1]);
    const rel = Math.abs(fz - q) < 1e-9 ? '=' : fz < q ? '≤' : '≥';
    G.out.innerHTML = `Punto sulla corda (giallo): <b class="c2">${num(q)}</b>; punto sul grafico (rosso): <b>${num(fz)}</b>. `
      + `Qui f(λx₁+(1−λ)x₀) ${rel} λf(x₁)+(1−λ)f(x₀). Su questo intervallo f ${tipo.startsWith('né') ? 'non è' : 'è'} <b class="${tipo === 'convessa' || tipo === 'concava' ? 'si' : 'no'}">${tipo.replace(/^né/, 'né')}</b>.`;
  }, G => {
    const s = S[k];
    G.presa('c1', () => [a, s.f(a)], x => { a = clamp_14(x, s.x[0], b - .15); F.disegna(); });
    G.presa('c1', () => [b, s.f(b)], x => { b = clamp_14(x, a + .15, s.x[1]); F.disegna(); });
  });
  F.costruisci();
  cursore(el, 'λ', 0, 1, .05, lam, v => { lam = v; F.disegna(); });
};

/* tangente: il grafico di una funzione convessa sta sopra ogni tangente */
VIZ.tangente_14 = el => {
  const S = [
    { nome: 'x²', f: x => x * x, x: [-2.5, 2.5], y: [-1.5, 6.5], p: 1 },
    { nome: 'x³', f: x => x * x * x, x: [-2, 2], y: [-9, 9], p: .8 },
    { nome: 'x⁴', f: x => x ** 4, x: [-2, 2], y: [-4, 17], p: .8 },
    { nome: 'log x', f: x => Math.log(x), x: [.15, 5], y: [-2.2, 2.2], p: 2 },
    { nome: '|x|', f: x => Math.abs(x), x: [-3, 3], y: [-1, 3.5], p: 1.5 },
    { nome: 'sin x', f: x => Math.sin(x), x: [0, 6.4], y: [-1.6, 1.6], p: 1.2 },
  ];
  let k = 0, x0 = S[0].p;
  const barra = barraScelta(el, S.map(s => s.nome), 'f(x) = ', i => { k = i; x0 = S[i].p; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], f = s.f, [xa, xb] = s.x;
    G.curva(f, 'c1');
    const angolo = s.nome === '|x|' && Math.abs(x0) < .04;
    const d1 = angolo ? 0 : der1_14(f, x0), d2 = der2_14(f, x0);
    const t = x => f(x0) + d1 * (x - x0);
    if (!angolo) G.linea([xa, t(xa)], [xb, t(xb)], 'cv c2');
    let sopra = 0, sotto = 0;
    for (let i = 0; i <= 28; i++) {
      const x = xa + (xb - xa) * (i + .5) / 29, dd = f(x) - t(x);
      if (dd >= -1e-9) sopra++; else sotto++;
      if (!angolo) G.punto(x, f(x), dd >= -1e-9 ? 'ok' : 'cp', null, 3);
    }
    G.punto(x0, f(x0), 'c1', 'x₀');
    if (angolo) { G.out.innerHTML = 'In x₀ = 0 la funzione <b class="no">non è derivabile</b>: non c’è una retta tangente (ce ne sono infinite che stanno sotto il grafico, ma nessuna è la derivata).'; return; }
    const verdetto = sotto === 0 ? '<b class="si">tutto il grafico sta sopra la tangente</b>' : sopra === 0 ? '<b class="si">tutto il grafico sta sotto la tangente</b>' : '<b class="no">la tangente attraversa il grafico</b>';
    G.out.innerHTML = `f'(x₀) = <b class="c2">${num(d1)}</b>, f''(x₀) = <b>${num(Math.abs(d2) < 1e-3 ? 0 : d2)}</b>. Punti verdi: sopra la tangente, rossi: sotto. Sull'intervallo: ${verdetto}.`;
  }, G => {
    const s = S[k];
    G.presa('c2', () => [x0, s.f(x0)], x => { x0 = clamp_14(x, s.x[0] + .02, s.x[1] - .02); F.disegna(); });
  });
  F.costruisci();
};

/* studio: segno di f' (colore della curva), segno di f'' (fasce), punti notevoli */
VIZ.studio_14 = el => {
  const S = [
    { nome: 'x³−3x', f: x => x ** 3 - 3 * x, f1: x => 3 * x * x - 3, f2: x => 6 * x, x: [-3, 3], y: [-4.5, 4.5], ang: [], p: 1.6 },
    { nome: '|x|e⁻ˣ', f: x => Math.abs(x) * Math.exp(-x), f1: x => x >= 0 ? (1 - x) * Math.exp(-x) : (x - 1) * Math.exp(-x),
      f2: x => x >= 0 ? (x - 2) * Math.exp(-x) : (2 - x) * Math.exp(-x), x: [-1.2, 6], y: [-.3, 3.3], ang: [0], p: 2.7 },
    { nome: '(x−1)e^(−|x|)', f: x => (x - 1) * Math.exp(-Math.abs(x)), f1: x => x >= 0 ? (2 - x) * Math.exp(-x) : x * Math.exp(x),
      f2: x => x >= 0 ? (x - 3) * Math.exp(-x) : (x + 1) * Math.exp(x), x: [-5, 7], y: [-1.3, .6], ang: [0], p: -2.5 },
    { nome: 'e^(−|x²−1|)', f: x => Math.exp(-Math.abs(x * x - 1)), f1: x => Math.abs(x) <= 1 ? 2 * x * Math.exp(x * x - 1) : -2 * x * Math.exp(1 - x * x),
      f2: x => Math.abs(x) <= 1 ? (4 * x * x + 2) * Math.exp(x * x - 1) : (4 * x * x - 2) * Math.exp(1 - x * x), x: [-3, 3], y: [-.1, 1.25], ang: [-1, 1], p: 1.7 },
  ];
  let k = Math.min(S.length - 1, Math.max(0, +(el.dataset.sel || 0))), x0 = S[k].p;
  const barra = barraScelta(el, S.map(s => s.nome), 'f(x) = ', i => { k = i; x0 = S[i].p; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], [xa, xb] = s.x, N = 1200;
    const xs = i => xa + (xb - xa) * (i + .5) / N;
    /* fasce di convessità */
    let i0 = 0;
    for (let i = 1; i <= N; i++) {
      if (i === N || (s.f2(xs(i)) >= 0) !== (s.f2(xs(i0)) >= 0)) {
        if (s.f2(xs(i0)) >= 0) G.fasciaX(xs(i0) - (xb - xa) / N / 2, xs(i - 1) + (xb - xa) / N / 2, 'fascia');
        i0 = i;
      }
    }
    /* tratti crescenti (blu) e decrescenti (viola) */
    const taglio = [], flessi = [];
    i0 = 0;
    for (let i = 1; i <= N; i++) {
      const finito = i === N, cambia = !finito && (s.f1(xs(i)) >= 0) !== (s.f1(xs(i0)) >= 0);
      if (finito || cambia) {
        const a = i0 === 0 ? xa : xs(i0) - (xb - xa) / N / 2, b = finito ? xb : xs(i) - (xb - xa) / N / 2;
        G.curva(s.f, s.f1(xs(i0)) >= 0 ? 'c1' : 'cp', [a, b], 120);
        if (!finito) taglio.push(b);
        i0 = i;
      }
    }
    for (let i = 1; i < N; i++) if ((s.f2(xs(i)) >= 0) !== (s.f2(xs(i - 1)) >= 0)) flessi.push((xs(i) + xs(i - 1)) / 2);
    const angolo = x => s.ang.some(a => Math.abs(a - x) < (xb - xa) / N * 1.5);
    taglio.forEach(x => G.punto(x, s.f(x), 'ok', null, 4.5));
    flessi.forEach(x => { if (!angolo(x)) G.punto(x, s.f(x), 'c2', null, 5); });
    /* tangente nel punto scelto */
    const nonDer = s.ang.some(a => Math.abs(a - x0) < .06);
    if (!nonDer) { const m = s.f1(x0), t = x => s.f(x0) + m * (x - x0); G.linea([x0 - (xb - xa) / 6, t(x0 - (xb - xa) / 6)], [x0 + (xb - xa) / 6, t(x0 + (xb - xa) / 6)], 'cv c2'); }
    G.punto(x0, s.f(x0), 'c1');
    const d1 = s.f1(x0), d2 = s.f2(x0);
    const t1 = nonDer ? 'punto di non derivabilità (punto angoloso)' : Math.abs(d1) < 1e-3 ? 'tangente orizzontale' : d1 > 0 ? 'f crescente' : 'f decrescente';
    const t2 = nonDer ? '' : Math.abs(d2) < 1e-3 ? ', f″ = 0' : d2 > 0 ? ', f convessa (f″ > 0)' : ', f concava (f″ &lt; 0)';
    G.out.innerHTML = nonDer ? `x₀ = ${num(x0)}: <b class="no">${t1}</b>.`
      : `x₀ = ${num(x0)}: f′ = <b class="c2">${num(d1)}</b>, f″ = <b>${num(d2)}</b>: ${t1}${t2}. Curva blu: f′ &gt; 0; viola: f′ &lt; 0; fascia azzurra: f″ &gt; 0; punti verdi: cambi di monotonia; gialli: flessi.`;
  }, G => {
    const s = S[k];
    G.presa('c2', () => [x0, s.f(x0)], x => { x0 = clamp_14(x, s.x[0] + .02, s.x[1] - .02); F.disegna(); });
  });
  F.costruisci();
};
