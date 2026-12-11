/* ---------- tappa 13: massimi, minimi e parametri ----------
   massimi_13: massimo e minimo assoluti su un intervallo [a,b] con estremi trascinabili.
   parametri_13: funzione a tratti con due parametri α, β: salti, continuità e derivabilità nei raccordi. */

const clamp_13 = (v, a, b) => Math.max(a, Math.min(b, v));

VIZ.massimi_13 = el => {
  const S = [
    { nome: 'x³−3x', f: x => x ** 3 - 3 * x, x: [-2.6, 2.6], y: [-4.2, 4.2], dom: [-2.55, 2.55], a: -2, b: 2.2 },
    { nome: '|x²−1|', f: x => Math.abs(x * x - 1), x: [-2.6, 2.6], y: [-.5, 4], dom: [-2.55, 2.55], a: -2, b: 1.6 },
    { nome: 'x·e⁻ˣ', f: x => x * Math.exp(-x), x: [-1, 6], y: [-1.2, .8], dom: [-.95, 5.95], a: -.5, b: 5 },
    { nome: 'x salta', f: x => x < 1.5 ? x : x - 2, x: [-.5, 3.5], y: [-1, 2], dom: [-.45, 3.45], a: .2, b: 3, salto: 1.5 },
  ];
  let k = 0, a = S[0].a, b = S[0].b;
  const barra = barraScelta(el, S.map(s => s.nome), 'f = ', i => { k = i; a = S[i].a; b = S[i].b; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], N = 800;
    G.fasciaX(a, b, 'fascia');
    G.curva(s.f, 'c1', [G.x0, s.salto != null ? s.salto - 1e-7 : G.x1]);
    if (s.salto != null) {
      G.curva(s.f, 'c1', [s.salto, G.x1]);
      G.vuoto(s.salto, s.salto, 'c1'); G.punto(s.salto, s.f(s.salto), 'c1');
    }
    let M = -Infinity, m = Infinity, xM = a, xm = a;
    for (let i = 0; i <= N; i++) {
      const x = a + (b - a) * i / N, y = s.f(x);
      if (y > M) { M = y; xM = x; } if (y < m) { m = y; xm = x; }
    }
    G.vert(a, 'taglio'); G.vert(b, 'taglio');
    const dove = x => Math.abs(x - a) < 1e-6 ? 'estremo sinistro' : Math.abs(x - b) < 1e-6 ? 'estremo destro' : 'punto interno';
    const nonMax = s.salto != null && a < s.salto && b > s.salto;
    let t;
    if (nonMax) {
      G.vuoto(s.salto, s.salto, 'ok');
      G.punto(xm, m, 'cp', 'min');
      t = `f ha un salto in ${num(s.salto)}: l'estremo superiore <b>${num(s.salto)}</b> non è raggiunto, quindi <b class="no">non esiste il massimo</b> (Weierstrass non si applica: f non è continua). Minimo: <b class="no">${num(m)}</b>.`;
    } else {
      G.punto(xM, M, 'ok', 'MAX'); G.punto(xm, m, 'cp', 'min');
      t = `Su [${num(a)} ; ${num(b)}]: massimo <b class="si">${num(M)}</b> in x = ${num(xM)} (${dove(xM)}), minimo <b class="no">${num(m)}</b> in x = ${num(xm)} (${dove(xm)}).`;
    }
    G.out.innerHTML = t;
  }, G => {
    G.presa('c2', () => [a, S[k].f(a)], x => { a = clamp_13(x, S[k].dom[0], b - .3); F.disegna(); });
    G.presa('c2', () => [b, S[k].f(b)], x => { b = clamp_13(x, a + .3, S[k].dom[1]); F.disegna(); });
  });
  F.costruisci();
};

VIZ.parametri_13 = el => {
  let al = 1, be = 1;
  const g0 = x => Math.expm1(3 * x) / x, g2 = x => 2 * Math.log(x) / (x - 1);
  const F = figura(el, (() => { const d = document.createElement('div'); d.className = 'viz-cur'; el.appendChild(d); return d; })(),
    () => ({ x: [-2, 3], y: [-1, 5], passoX: 1, passoY: 1 }), G => {
      G.curva(g0, 'c1', [-2, -1e-6]);
      G.curva(x => al * x + be, 'c2', [0, 1]);
      G.curva(g2, 'c1', [1 + 1e-6, 3]);
      G.vuoto(0, 3, 'c1'); G.punto(0, be, 'c2');
      G.punto(1, al + be, 'c2'); G.vuoto(1, 2, 'c1');
      const s0 = be - 3, s1 = 2 - (al + be), ok0 = Math.abs(s0) < 1e-6, ok1 = Math.abs(s1) < 1e-6;
      const dl0 = 4.5, dr0 = al, dl1 = al, dr1 = -1;
      const parte = (ok, salto, nome, sx, dx) => ok
        ? `${nome}: continua; derivata sinistra ${num(sx)}, destra ${num(dx)} → ${Math.abs(sx - dx) < 1e-6 ? '<b class="si">derivabile</b>' : '<b class="no">punto angoloso</b>'}`
        : `${nome}: <b class="no">salto di ${num(salto)}</b>, non continua, quindi non derivabile`;
      G.out.innerHTML = parte(ok0, s0, 'In 0', dl0, dr0) + '.<br>' + parte(ok1, s1, 'In 1', dl1, dr1) + '.';
    }, null);
  F.costruisci();
  const rendi = () => F.disegna();
  cursore(el, 'α', -3, 5, .5, al, v => { al = v; rendi(); });
  cursore(el, 'β', 0, 5, .5, be, v => { be = v; rendi(); });
};
