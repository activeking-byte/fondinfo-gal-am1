/* ---------- tappa 18: integrali. Figure: somme di Riemann, funzione integrale ---------- */

/* strato per disegni propri (rettangoli, fette di area) sopra la griglia e sotto le maniglie */
function strato_18(G) {
  const g = document.createElementNS(SVGNS, 'g');
  G.svg.insertBefore(g, G.svg.children[2] ? G.svg.children[2].nextSibling : null);
  return g;
}
function rett_18(strato, G, xa, xb, ya, yb, colore, op, bordo) {
  const r = document.createElementNS(SVGNS, 'rect');
  const X0 = G.X(Math.min(xa, xb)), X1 = G.X(Math.max(xa, xb)), Y0 = G.Y(Math.max(ya, yb)), Y1 = G.Y(Math.min(ya, yb));
  r.setAttribute('x', X0); r.setAttribute('y', Y0);
  r.setAttribute('width', Math.max(0, X1 - X0)); r.setAttribute('height', Math.max(0, Y1 - Y0));
  r.style.fill = colore; r.style.fillOpacity = op;
  if (bordo) { r.style.stroke = colore; r.style.strokeWidth = .8; } else r.style.stroke = 'none';
  strato.appendChild(r);
}

/* somme inferiori e superiori con n intervalli uguali */
VIZ.riemann_18 = el => {
  const S = [
    { nome: 'x² su [0,1]', f: x => x * x, a: 0, b: 1, I: 1 / 3, y: [0, 1.1] },
    { nome: 'sin x su [0,π]', f: Math.sin, a: 0, b: Math.PI, I: 2, y: [0, 1.2] },
    { nome: '1/x su [1,4]', f: x => 1 / x, a: 1, b: 4, I: Math.log(4), y: [0, 1.1] },
    { nome: 'x(3−x) su [0,3]', f: x => x * (3 - x), a: 0, b: 3, I: 4.5, y: [0, 2.6] },
  ];
  let k = 0, n = 4;
  const box = document.createElement('div'); el.appendChild(box);
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; costruisci(); });
  let G = null, st = null;
  const costruisci = () => {
    const s = S[k], m = (s.b - s.a) * .08;
    box.replaceChildren();
    G = grafico(box, { x: [s.a - m, s.b + m], y: s.y });
    st = strato_18(G);
    disegna();
  };
  const minmax = (s, x0, x1) => {
    let lo = Infinity, hi = -Infinity;
    for (let j = 0; j <= 60; j++) { const y = s.f(x0 + (x1 - x0) * j / 60); lo = Math.min(lo, y); hi = Math.max(hi, y); }
    return [lo, hi];
  };
  const disegna = () => {
    const s = S[k];
    G.pulisci(); st.replaceChildren();
    const h = (s.b - s.a) / n; let inf = 0, sup = 0;
    for (let i = 0; i < n; i++) {
      const x0 = s.a + i * h, x1 = x0 + h, [lo, hi] = minmax(s, x0, x1);
      rett_18(st, G, x0, x1, 0, hi, 'var(--gi)', .35, true);     /* superiore */
      rett_18(st, G, x0, x1, 0, lo, 'var(--ac)', .45, true);     /* inferiore */
      inf += lo * h; sup += hi * h;
    }
    G.curva(s.f, 'c1', [s.a, s.b], 300);
    G.out.innerHTML = `n = <b class="c2">${n}</b> rettangoli: somma inferiore <b class="c1">${num(inf)}</b> ≤ integrale ${num(s.I)} ≤ somma superiore <b class="c2">${num(sup)}</b>. Differenza ${num(sup - inf)}.`;
  };
  cursore(el, 'n', 1, 40, 1, n, v => { n = v; disegna(); });
  costruisci();
};

/* funzione integrale F(x)=∫_a^x f: area con segno in alto, F in basso; si trascina x */
VIZ.integrale_18 = el => {
  const S = [
    { nome: 'f = cos t', f: t => Math.cos(t), a: 0, b: 6.28, F: 'sin x' },
    { nome: 'f = (t²−4)e^(−t²)', f: t => (t * t - 4) * Math.exp(-t * t), a: 0, b: 4, F: '' },
    { nome: 'f = 1 per t<1, −1 per t≥1', f: t => (t < 1 ? 1 : -1), a: 0, b: 3, F: '' },
  ];
  let k = 0, x = 2;
  const alto = document.createElement('div'), basso = document.createElement('div');
  el.appendChild(alto); el.appendChild(basso);
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; x = Math.min(S[i].b, 2); costruisci(); });
  let G1 = null, G2 = null, st = null, Fc = null, inp = null;
  /* F su griglia, regola del trapezio */
  const tabella = s => {
    const N = 800, F = [0];
    for (let i = 1; i <= N; i++) { const t0 = s.a + (s.b - s.a) * (i - 1) / N, t1 = s.a + (s.b - s.a) * i / N; F.push(F[i - 1] + (s.f(t0) + s.f(t1)) / 2 * (t1 - t0)); }
    return { N, F, val: u => { const p = Math.max(0, Math.min(N, (u - s.a) / (s.b - s.a) * N)), i = Math.min(N - 1, Math.floor(p)); return F[i] + (F[i + 1] - F[i]) * (p - i); } };
  };
  const costruisci = () => {
    const s = S[k]; Fc = tabella(s);
    if (inp) { inp.max = s.b; inp.min = s.a; }
    let lo1 = Infinity, hi1 = -Infinity, lo2 = Infinity, hi2 = -Infinity;
    for (let i = 0; i <= 200; i++) { const t = s.a + (s.b - s.a) * i / 200, y = s.f(t), Y = Fc.val(t); lo1 = Math.min(lo1, y); hi1 = Math.max(hi1, y); lo2 = Math.min(lo2, Y); hi2 = Math.max(hi2, Y); }
    const pad = (l, h) => { const d = (h - l || 1) * .15; return [Math.min(l, 0) - d, Math.max(h, 0) + d]; };
    alto.replaceChildren(); basso.replaceChildren();
    const m = (s.b - s.a) * .04;
    G1 = grafico(alto, { x: [s.a - m, s.b + m], y: pad(lo1, hi1), H: 190 });
    st = strato_18(G1);
    G2 = grafico(basso, { x: [s.a - m, s.b + m], y: pad(lo2, hi2), H: 190 });
    G1.presa('c2', () => [x, s.f(x)], (px) => { x = Math.max(s.a, Math.min(s.b, px)); disegna(); });
    disegna();
  };
  const disegna = () => {
    const s = S[k], fx = s.f(x), Fx = Fc.val(x);
    G1.pulisci(); st.replaceChildren();
    const M = 160, h = (x - s.a) / M;
    for (let i = 0; i < M && x > s.a; i++) {
      const t0 = s.a + i * h, y = s.f(t0 + h / 2);
      rett_18(st, G1, t0, t0 + h, 0, y, y >= 0 ? 'var(--ac)' : 'var(--vi)', .35, false);
    }
    G1.curva(s.f, 'c1', [s.a, s.b], 500);
    G1.vert(x, 'taglio');
    G1.aggiorna();
    G2.pulisci();
    G2.curva(t => Fc.val(t), 'c2', [s.a, s.b], 400);
    G2.punto(x, Fx, 'cp', null, 5);
    const dx = (s.b - s.a) * .12, sl = fx;
    G2.linea([x - dx, Fx - sl * dx], [x + dx, Fx + sl * dx], 'taglio');
    G2.aggiorna();
    if (inp) { inp.value = x; inp.nextElementSibling.textContent = num(x); }
    alto.querySelector('.viz-out').innerHTML = `Area con segno da ${num(s.a)} a x = <b class="c2">${num(x)}</b>: <b class="c1">F(x) = ${num(Fx)}</b> (blu sopra l'asse, viola sotto).`;
    basso.querySelector('.viz-out').innerHTML = `Sotto: il grafico di F. La retta tratteggiata ha pendenza f(x) = <b class="c1">${num(fx)}</b>${k === 2 && Math.abs(x - 1) < .03 ? ' · <b class="no">in x = 1 f salta: F ha un punto angoloso</b>' : ': è la tangente a F, cioè F′(x) = f(x)'}.`;
  };
  costruisci();
  inp = cursore(el, 'x', S[0].a, 6.28, .02, x, v => { x = Math.max(S[k].a, Math.min(S[k].b, v)); disegna(); });
};
