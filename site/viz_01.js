/* Figure della tappa 1 (numeri reali, disequazioni, estremi). Usa grafico(), figura(), barraScelta(), cursore(). */

/* |x-a| contro r */
VIZ.assoluto_01 = el => {
  let a = 1, r = 2, modo = 0;
  const barra = barraScelta(el, ['|x−a| < r', '|x−a| > r'], '', i => { modo = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [-6, 6], y: [0, 6], passoX: 2, passoY: 2 }), G => {
    if (modo === 0) G.fasciaX(a - r, a + r, 'fascia');
    else { G.fasciaX(-6, a - r, 'fascia'); G.fasciaX(a + r, 6, 'fascia'); }
    G.curva(x => Math.abs(x - a), 'c1');
    G.orizz(r, 'lim');
    G.out.innerHTML = modo === 0
      ? `|x − a| &lt; r ⇔ <b>${num(a - r)} &lt; x &lt; ${num(a + r)}</b>: intervallo di centro ${num(a)} e raggio ${num(r)}, ampiezza ${num(2 * r)}.`
      : `|x − a| &gt; r ⇔ <b>x &lt; ${num(a - r)}</b> oppure <b>x &gt; ${num(a + r)}</b>.`;
  }, G => {
    G.presa('c2', () => [a, 0], (x, y) => { a = Math.max(-3, Math.min(3, Math.round(x * 4) / 4)); F.disegna(); });
    G.presa('cp', () => [5.3, r], (x, y) => { r = Math.max(.25, Math.min(5, Math.round(y * 4) / 4)); F.disegna(); });
  });
  F.costruisci();
};

/* dove una disequazione è vera */
VIZ.diseq_01 = el => {
  const lg3 = t => -Math.log(t) / Math.log(3);
  const S = [
    { nome: '√(3−2x−x²) > x+1', x: [-4, 2], y: [-3, 3], f1: x => { const d = 3 - 2 * x - x * x; return d >= 0 ? Math.sqrt(d) : NaN; }, f2: x => x + 1,
      ok: (a, b) => a > b, sol: 'Soluzione: −3 ≤ x &lt; √2 − 1 ≈ 0,41.' },
    { nome: 'frazione con log e 3ˣ', x: [-4, 4], y: [-4, 4], f1: x => x * x > 3 ? lg3(x * x - 3) / (Math.pow(3, x) - 1 / Math.sqrt(3)) : NaN, f2: () => 0,
      ok: (a, b) => a > b, sol: 'Soluzione: x &lt; −2 oppure √3 &lt; x &lt; 2.' },
    { nome: '|2x−1| ≥ |x+3|', x: [-6, 6], y: [0, 12], f1: x => Math.abs(2 * x - 1), f2: x => Math.abs(x + 3),
      ok: (a, b) => a >= b, sol: 'Soluzione: x ≤ −2/3 oppure x ≥ 4.' },
  ];
  let k = 0, x0 = -1.5;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; x0 = [-1.5, -3, 0][i]; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k], N = 600, [xa, xb] = s.x;
    let ini = null;
    for (let i = 0; i <= N + 1; i++) {
      const x = xa + (xb - xa) * i / N, A = i <= N ? s.f1(x) : NaN, B = s.f2(x);
      const v = i <= N && isFinite(A) && s.ok(A, B);
      if (v && ini === null) ini = x;
      if (!v && ini !== null) { G.fasciaX(ini, x, 'fascia'); ini = null; }
    }
    G.curva(s.f1, 'c1'); if (k !== 1) G.curva(s.f2, 'c2'); else G.orizz(0, 'lim');
    const A = s.f1(x0), B = s.f2(x0);
    if (isFinite(A)) { G.punto(x0, A, 'c1'); if (k !== 1) G.punto(x0, B, 'c2'); }
    G.out.innerHTML = (isFinite(A)
      ? (k === 1 ? `x = ${num(x0)}: la frazione vale ${num(A)}: ${A > 0 ? '<b class="si">vera</b>' : '<b class="no">falsa</b>'}.`
        : `x = ${num(x0)}: membro blu ${num(A)}, giallo ${num(B)}: ${s.ok(A, B) ? '<b class="si">vera</b>' : '<b class="no">falsa</b>'}.`)
      : `x = ${num(x0)}: <b class="no">fuori dal dominio</b>.`) + '<br>' + s.sol;
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = Math.max(S[k].x[0] + .1, Math.min(S[k].x[1] - .1, Math.round(x * 20) / 20)); F.disegna(); }));
  F.costruisci();
};

/* estremi di un insieme */
VIZ.estremi_01 = el => {
  const nomi = ['[a,b]', '(a,b]', '[a,b)', '(a,b)', '{1−1/n}', '{1/n}'];
  let k = 0, a = 1, b = 4, eps = .6;
  const barra = barraScelta(el, nomi, '', i => { k = i; F.costruisci(); });
  const info = () => {
    if (k < 4) return { lo: a, hi: b, loIn: k === 0 || k === 2, hiIn: k === 0 || k === 1, pts: null };
    const pts = []; for (let n = 1; n <= 80; n++) pts.push(k === 4 ? 1 - 1 / n : 1 / n);
    return k === 4 ? { lo: 0, hi: 1, loIn: true, hiIn: false, pts } : { lo: 0, hi: 1, loIn: false, hiIn: true, pts };
  };
  const F = figura(el, barra, () => ({ x: [-1, 6], y: [-1, 1], passoX: 1, passoY: 5 }), G => {
    const I = info();
    G.fasciaX(I.hi - eps, I.hi, 'fascia');
    if (I.pts) I.pts.forEach(p => G.punto(p, 0, 'c1', null, 3.5));
    else {
      const l = G.linea([I.lo, 0], [I.hi, 0], 'cv c1'); l.setAttribute('stroke-width', 6);
      I.loIn ? G.punto(I.lo, 0, 'c1', null, 5) : G.vuoto(I.lo, 0, 'c1');
      I.hiIn ? G.punto(I.hi, 0, 'c1', null, 5) : G.vuoto(I.hi, 0, 'c1');
    }
    G.testo(I.hi - .15, .4, 'sup', 'lb c2'); G.testo(I.lo - .15, .4, 'inf', 'lb c2');
    let el_;
    if (I.pts) el_ = Math.max(...I.pts.filter(p => p <= I.hi));
    else el_ = I.hiIn ? I.hi : I.hi - Math.min(eps / 2, (I.hi - I.lo) / 2);
    G.punto(el_, 0, 'ok', null, 5);
    G.out.innerHTML = `sup = <b>${num(I.hi)}</b> ${I.hiIn ? '∈ S: <b class="si">max esiste</b>' : '∉ S: <b class="no">niente max</b>'}; inf = <b>${num(I.lo)}</b> ${I.loIn ? '∈ S: <b class="si">min esiste</b>' : '∉ S: <b class="no">niente min</b>'}.<br>In (sup−ε, sup] c'è un elemento: ${num(el_)} (punto verde), ε = ${num(eps)}.`;
  }, G => {
    G.presa('c2', () => [k < 4 ? a : -9, 0], x => { if (k < 4) { a = Math.max(-.5, Math.min(b - .5, Math.round(x * 4) / 4)); F.disegna(); } });
    G.presa('cp', () => [k < 4 ? b : -9, 0], x => { if (k < 4) { b = Math.min(5.5, Math.max(a + .5, Math.round(x * 4) / 4)); F.disegna(); } });
  });
  F.costruisci();
  cursore(el, 'ε', .1, 1.5, .1, eps, v => { eps = v; F.disegna(); });
};

/* Bernoulli */
VIZ.bernoulli_01 = el => {
  let n = 3, x0 = .5;
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => ({ x: [-4.5, 2], y: [-20, 12], passoX: 1, passoY: 10 }), G => {
    G.fasciaX(-1, 2, 'fascia');
    G.curva(x => Math.pow(1 + x, n), 'c1'); G.curva(x => 1 + n * x, 'c2');
    G.punto(0, 1, 'ok');
    const A = Math.pow(1 + x0, n), B = 1 + n * x0;
    G.punto(x0, A, 'c1'); G.punto(x0, B, 'c2');
    G.out.innerHTML = `n = ${n}, x = ${num(x0)}: (1+x)ⁿ = <b class="c1">${num(A)}</b>, 1+nx = <b class="c2">${num(B)}</b>: ` +
      (A >= B - 1e-9 ? '<b class="si">(1+x)ⁿ ≥ 1+nx</b>' : '<b class="no">(1+x)ⁿ &lt; 1+nx</b> (qui x &lt; −1: Bernoulli non vale)') + '.';
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = Math.max(-4.4, Math.min(1.9, Math.round(x * 20) / 20)); F.disegna(); }));
  cursore(el, 'n', 1, 5, 1, n, v => { n = v; F.disegna(); });
  F.costruisci();
};
