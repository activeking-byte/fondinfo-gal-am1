/* ---------- grafici con scala: funzioni y=f(x) e successioni (usa SVGNS, VIZ, num, cursore) ----------
   grafico(el, {x:[x0,x1], y:[y0,y1], passoX, passoY, W, H}) crea un SVG con assi graduati e restituisce un
   oggetto con i metodi per disegnare: curva, punti, linee, fasce, etichette e maniglie trascinabili.
   Le coordinate dei metodi sono quelle matematiche (x, y), non quelle dello schermo. */
let grafId = 0;
function grafico(el, o = {}) {
  const [x0, x1] = o.x || [-5, 5], [y0, y1] = o.y || [-3, 3];
  const W = o.W || 340, H = o.H || 230, m = { l: 34, r: 12, t: 10, b: 22 };
  const px = x => m.l + (x - x0) / (x1 - x0) * (W - m.l - m.r);
  const py = y => H - m.b - (y - y0) / (y1 - y0) * (H - m.t - m.b);
  const ix = s => x0 + (s - m.l) / (W - m.l - m.r) * (x1 - x0);
  const iy = s => y0 + (H - m.b - s) / (H - m.t - m.b) * (y1 - y0);
  const svg = document.createElementNS(SVGNS, 'svg');
  svg.setAttribute('viewBox', `0 0 ${W} ${H}`);
  svg.setAttribute('class', 'viz-svg viz-graf');
  const cid = 'gc' + (++grafId);
  svg.innerHTML = `<defs><clipPath id="${cid}"><rect x="${m.l}" y="${m.t}" width="${W - m.l - m.r}" height="${H - m.t - m.b}"/></clipPath></defs>`;
  el.appendChild(svg);
  const out = document.createElement('p'); out.className = 'viz-out'; el.appendChild(out);
  const strato = document.createElementNS(SVGNS, 'g'); svg.appendChild(strato);
  const clip = document.createElementNS(SVGNS, 'g'); clip.setAttribute('clip-path', `url(#${cid})`); svg.appendChild(clip);
  const g = { svg, out, X: px, Y: py, x0, x1, y0, y1 };
  const add = (padre, tag, at, testo) => {
    const n = document.createElementNS(SVGNS, tag);
    for (const k in at) n.setAttribute(k, at[k]);
    if (testo != null) n.textContent = testo;
    padre.appendChild(n); return n;
  };
  const passi = (a, b, p) => { const r = []; for (let t = Math.ceil(a / p - 1e-9); t * p <= b + 1e-9; t++) r.push(Math.round(t * p * 1e6) / 1e6); return r; };
  const bello = (a, b) => {       /* passo 1, 2 o 5 per una potenza di 10, circa 5 graduazioni */
    const g0 = (b - a) / 5, e = Math.pow(10, Math.floor(Math.log10(g0))), f = g0 / e;
    return (f < 1.5 ? 1 : f < 3.5 ? 2 : f < 7.5 ? 5 : 10) * e;
  };
  const px0 = o.passoX || bello(x0, x1), py0 = o.passoY || bello(y0, y1);
  /* ricomincia da capo: griglia, assi con graduazione */
  g.pulisci = () => {
    strato.replaceChildren(); clip.replaceChildren();
    for (const t of passi(x0, x1, px0)) {
      add(strato, 'line', { x1: px(t), y1: m.t, x2: px(t), y2: H - m.b, class: 'gr' });
      add(strato, 'text', { x: px(t), y: H - m.b + 14, class: 'tk', 'text-anchor': 'middle' }, num(t));
    }
    for (const t of passi(y0, y1, py0)) {
      add(strato, 'line', { x1: m.l, y1: py(t), x2: W - m.r, y2: py(t), class: 'gr' });
      add(strato, 'text', { x: m.l - 4, y: py(t) + 4, class: 'tk', 'text-anchor': 'end' }, num(t));
    }
    const ya = Math.min(Math.max(0, y0), y1), xa = Math.min(Math.max(0, x0), x1);
    add(strato, 'line', { x1: m.l, y1: py(ya), x2: W - m.r, y2: py(ya), class: 'ax' });
    add(strato, 'line', { x1: px(xa), y1: m.t, x2: px(xa), y2: H - m.b, class: 'ax' });
  };
  g.linea = (a, b, cls) => add(clip, 'line', { x1: px(a[0]), y1: py(a[1]), x2: px(b[0]), y2: py(b[1]), class: cls });
  g.orizz = (y, cls) => g.linea([x0, y], [x1, y], cls);
  g.vert = (x, cls) => g.linea([x, y0], [x, y1], cls);
  g.fascia = (ya, yb, cls) => add(clip, 'rect', { x: m.l, y: py(Math.max(ya, yb)), width: W - m.l - m.r, height: Math.abs(py(ya) - py(yb)), class: cls });
  g.fasciaX = (xa, xb, cls) => add(clip, 'rect', { x: px(Math.min(xa, xb)), y: m.t, width: Math.abs(px(xb) - px(xa)), height: H - m.t - m.b, class: cls });
  /* curva y=f(x) campionata; la interrompe dove f non è finita o salta oltre la finestra (asintoti, discontinuità) */
  g.curva = (f, cls, [a, b] = [x0, x1], N = 400) => {
    let d = '', giu = false, prec = null;
    for (let i = 0; i <= N; i++) {
      const x = a + (b - a) * i / N, y = f(x);
      if (!isFinite(y) || Math.abs(y) > 1e6) { giu = false; prec = null; continue; }
      if (prec !== null && Math.abs(y - prec) > 2 * (y1 - y0)) giu = false;
      d += (giu ? 'L' : 'M') + px(x).toFixed(1) + ' ' + py(y).toFixed(1);
      giu = true; prec = y;
    }
    return add(clip, 'path', { d, class: 'cv ' + cls });
  };
  g.punto = (x, y, cls, etich, r = 4) => {
    const c = add(clip, 'circle', { cx: px(x), cy: py(y), r, class: 'pt ' + cls });
    if (etich) add(clip, 'text', { x: px(x) + 6, y: py(y) - 6, class: 'lb ' + cls }, etich);
    return c;
  };
  /* punto vuoto (escluso dal grafico) */
  g.vuoto = (x, y, cls) => add(clip, 'circle', { cx: px(x), cy: py(y), r: 4, class: 'pt vuoto ' + cls });
  g.testo = (x, y, s, cls = 'lb') => add(clip, 'text', { x: px(x), y: py(y), class: cls }, s);
  /* maniglia trascinabile: legge la posizione da pos() -> [x, y], chiama muovi(x, y) con le coordinate del puntatore */
  g.presa = (cls, pos, muovi) => {
    const c = add(svg, 'circle', { r: 11, class: 'mn ' + cls });
    const metti = () => { const [x, y] = pos(); c.setAttribute('cx', px(x)); c.setAttribute('cy', py(y)); };
    metti();
    c.addEventListener('pointerdown', e => {
      c.setPointerCapture(e.pointerId); e.preventDefault();
      const sposta = ev => {
        const r = svg.getBoundingClientRect(), s = W / r.width;
        muovi(ix((ev.clientX - r.left) * s), iy((ev.clientY - r.top) * s));
      };
      const fine = () => { c.removeEventListener('pointermove', sposta); c.removeEventListener('pointerup', fine); };
      c.addEventListener('pointermove', sposta); c.addEventListener('pointerup', fine);
    });
    g.rimetti = (g.rimetti || []).concat(metti);
    return c;
  };
  g.aggiorna = () => (g.rimetti || []).forEach(f => f());
  g.pulisci();
  return g;
}

/* punti (n, a_n) di una successione, n da n0 a n1; fuori finestra non si vedono (clip) */
function puntiSucc(g, a, n0, n1, cls, dentro) {
  for (let n = n0; n <= n1; n++) g.punto(n, a(n), dentro ? dentro(n, a(n)) : cls, null, 3.2);
}
const ceilN = x => Math.max(1, Math.ceil(x - 1e-9));
/* primo indice N dopo il quale tutti i termini fino a nmax restano nella fascia |a_n - l| < eps */
function indiceFascia(a, l, eps, nmax = 3000) {
  let N = 1;
  for (let n = 1; n <= nmax; n++) if (!(Math.abs(a(n) - l) < eps - 1e-9)) N = n + 1;
  return N;
}

/* costruisce un grafico che si ridisegna senza distruggere la maniglia durante il trascinamento:
   costruisci() ricrea il grafico (cambio di scala), disegna() lo aggiorna sul posto. */
function figura(el, barra, opz, disegna, maniglia) {
  const f = { G: null };
  f.costruisci = () => {
    el.querySelectorAll('svg, .viz-out').forEach(n => n.remove());
    const G = grafico(el, opz());
    el.insertBefore(G.svg, barra); el.insertBefore(G.out, barra);
    if (maniglia) maniglia(G);
    f.G = G; f.disegna();
  };
  f.disegna = () => { const G = f.G; G.pulisci(); disegna(G); G.aggiorna(); };
  return f;
}
function barraScelta(el, nomi, prefisso, scegli) {
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const bt = nomi.map((n, i) => {
    const b = document.createElement('button'); b.className = 'btn'; b.textContent = prefisso + n;
    b.onclick = () => { scegli(i); bt.forEach((x, j) => x.classList.toggle('sel', j === i)); }; barra.appendChild(b); return b;
  });
  bt[0].classList.add('sel');
  return barra;
}

/* ε–N: dato ε, da quale N in poi i termini stanno nella fascia (l−ε, l+ε) */
VIZ.eps = el => {
  const S = [
    { nome: 'n/(n+1)', a: n => n / (n + 1), l: 1, y: [0, 1.4], eps: .2 },
    { nome: '(−1)ⁿ/n', a: n => (-1) ** n / n, l: 0, y: [-1.2, 1.2], eps: .3 },
    { nome: '1 + sin(n)/n', a: n => 1 + Math.sin(n) / n, l: 1, y: [0, 2], eps: .25 },
    { nome: '(−1)ⁿ', a: n => (-1) ** n, l: 0, y: [-1.6, 1.6], eps: .5 },
  ];
  let k = 0, eps = S[0].eps;
  const nmax = 30;
  const barra = barraScelta(el, S.map(s => s.nome), 'aₙ = ', i => { k = i; eps = S[i].eps; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: S[k].y, passoX: 5 }), G => {
    const s = S[k];
    G.fascia(s.l - eps, s.l + eps, 'fascia'); G.orizz(s.l, 'lim');
    const N = indiceFascia(s.a, s.l, eps, 3000);
    if (N <= nmax) G.vert(N - .5, 'taglio');
    puntiSucc(G, s.a, 1, nmax, 'c1', (n, y) => Math.abs(y - s.l) < eps - 1e-9 ? 'c1' : 'cp');
    G.out.innerHTML = k < 3
      ? `ε = <b class="c2">${num(eps)}</b>: fascia (${num(s.l - eps)} ; ${num(s.l + eps)}). Da <b>n ≥ ${N}</b> in poi tutti i termini ci stanno.`
      : `ε = <b class="c2">${num(eps)}</b>: i termini <b class="no">escono dalla fascia infinite volte</b>: nessun N funziona, ${s.l} non è il limite.`;
  }, G => G.presa('c2', () => [nmax + .2, S[k].l + eps], (x, y) => { eps = Math.max(.05, Math.min(1, Math.abs(y - S[k].l))); F.disegna(); }));
  F.costruisci();
  const inp = cursore(el, 'ε', .05, 1, .05, eps, x => { eps = x; F.disegna(); });
  const sync = F.disegna;
  F.disegna = () => { sync(); inp.value = eps; inp.nextElementSibling.textContent = num(eps); };
};

/* a_n → +∞: dato M, da quale N in poi a_n > M */
VIZ.emme = el => {
  const S = [
    { nome: 'n²/(n+5)', a: n => n * n / (n + 5) },
    { nome: '√n', a: n => Math.sqrt(n) },
    { nome: 'n·(2+(−1)ⁿ)', a: n => n * (2 + (-1) ** n) },
  ];
  let k = 0, M = 6;
  const nmax = 30;
  const barra = barraScelta(el, S.map(s => s.nome), 'aₙ = ', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: [0, 40], passoX: 5, passoY: 10 }), G => {
    const s = S[k];
    G.orizz(M, 'lim');
    let N = 1; for (let n = 1; n <= 5000; n++) if (!(s.a(n) > M + 1e-9)) N = n + 1;
    if (N <= nmax) G.vert(N - .5, 'taglio');
    puntiSucc(G, s.a, 1, nmax, 'c1', (n, y) => y > M + 1e-9 ? 'c1' : 'cp');
    G.out.innerHTML = `M = <b class="c2">${num(M)}</b>: da <b>n ≥ ${N}</b> in poi aₙ &gt; M. Per ogni M se ne trova uno: aₙ → +∞.`;
  }, G => G.presa('c2', () => [1.2, M], (x, y) => { M = Math.max(1, Math.min(35, Math.round(y))); F.disegna(); }));
  F.costruisci();
};

/* carabinieri: bₙ ≤ cₙ ≤ dₙ con bₙ, dₙ → l ⇒ cₙ → l */
VIZ.carabinieri = el => {
  const S = [
    { nome: 'sin(n)/n', c: n => Math.sin(n) / n },
    { nome: '(−1)ⁿ/n', c: n => (-1) ** n / n },
    { nome: 'cos(n²)/n', c: n => Math.cos(n * n) / n },
  ];
  let k = 0;
  const nmax = 40;
  const barra = barraScelta(el, S.map(s => s.nome), 'cₙ = ', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: [-1.2, 1.2], passoX: 5, passoY: .5 }), G => {
    G.curva(x => -1 / x, 'cv-b', [1, nmax + 1]); G.curva(x => 1 / x, 'cv-b', [1, nmax + 1]);
    puntiSucc(G, n => -1 / n, 1, nmax, 'ok'); puntiSucc(G, n => 1 / n, 1, nmax, 'ok');
    puntiSucc(G, S[k].c, 1, nmax, 'c1');
    G.out.innerHTML = `I punti blu (cₙ = ${S[k].nome}) restano tra i due verdi −1/n e 1/n, che si stringono verso 0: <b class="si">cₙ → 0</b>.`;
  });
  F.costruisci();
};

/* successione monotona limitata: a_{n+1} = √(2 + a_n) parte da a_1 e sale (o scende) verso 2 */
VIZ.monotona = el => {
  let a1 = 0.5;
  const nmax = 12;
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: [0, 4], passoX: 2, passoY: 1 }), G => {
    const a = [null, a1]; for (let n = 2; n <= nmax + 1; n++) a[n] = Math.sqrt(2 + a[n - 1]);
    G.orizz(2, 'lim');
    puntiSucc(G, n => a[n], 1, nmax, 'c1');
    const t = a1 < 2 ? 'crescente e limitata superiormente da 2' : a1 > 2 ? 'decrescente e limitata inferiormente da 2' : 'costante';
    G.out.innerHTML = `a₁ = <b class="c1">${num(a1)}</b>: la successione è ${t}, quindi ha limite: <b>2</b> (la retta verde).`;
  });
  cursore(el, 'a₁', 0, 4, .25, a1, x => { a1 = x; F.disegna(); });
  F.costruisci();
};
