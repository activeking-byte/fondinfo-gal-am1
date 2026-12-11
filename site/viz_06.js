/* Figure della tappa 6 (serie numeriche): somme parziali, serie geometrica, confronto tra due serie. */
(function () {
  const somme = (a, n0, nmax) => { const s = []; let t = 0; for (let k = n0; k <= nmax; k++) { t += a(k); s[k] = t; } return s; };
  const arr = x => Math.round(x * 1000) / 1000;
  const fmt = x => (Math.round(x * 1000) / 1000).toString().replace('.', ',');

  /* somme parziali con cursore sul numero di termini */
  VIZ.serieSomme06 = el => {
    const nmax = 40;
    const S = [
      { nome: '2⁻ⁿ (n≥1)', a: n => Math.pow(2, -n), n0: 1, y: [0, 1.2], l: 1, car: 'converge, somma 1' },
      { nome: '1/(n(n+1))', a: n => 1 / (n * (n + 1)), n0: 1, y: [0, 1.2], l: 1, car: 'converge, somma 1' },
      { nome: '1/n²', a: n => 1 / (n * n), n0: 1, y: [0, 2], l: null, car: 'converge' },
      { nome: '1/n', a: n => 1 / n, n0: 1, y: [0, 6], l: null, car: 'diverge a +∞' },
      { nome: '(−1)ⁿ', a: n => Math.pow(-1, n), n0: 0, y: [-.5, 1.5], l: null, car: 'è irregolare' },
    ];
    let k = 0, N = 6;
    const barra = barraScelta(el, S.map(s => s.nome), 'Σ ', i => { k = i; F.costruisci(); });
    const F = figura(el, barra, () => ({ x: [0, nmax + 1], y: S[k].y, passoX: 5 }), G => {
      const s = S[k], sp = somme(s.a, s.n0, nmax);
      if (s.l !== null) { G.orizz(s.l, 'lim'); }
      else if (k === 2) { let t = 0; for (let n = 1; n < 200000; n++) t += 1 / (n * n); G.orizz(t, 'lim'); }
      const Nn = Math.max(N, s.n0);
      for (let j = s.n0; j <= Nn; j++) G.punto(j, sp[j], j === Nn ? 'c2' : 'c1', null, j === Nn ? 5 : 3.2);
      G.out.innerHTML = `Con <b class="c2">N = ${Nn}</b>: s<sub>N</sub> = <b>${fmt(sp[Nn])}</b>. La serie ${s.car}.`;
    });
    F.costruisci();
    const inp = cursore(el, 'N', 1, nmax, 1, N, x => { N = x; F.disegna(); });
  };

  /* serie geometrica: somme parziali di sum q^n al variare di q */
  VIZ.serieGeom06 = el => {
    let q = .5;
    const kmax = 25;
    const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
    const dati = () => { const s = []; let t = 0; for (let j = 0; j <= kmax; j++) { t += Math.pow(q, j); s.push(t); } return s; };
    const F = figura(el, barra, () => {
      const s = dati(); let lo = Math.min(0, ...s), hi = Math.max(1.2, ...s);
      if (hi - lo > 12) { if (hi > 10) hi = lo + 12; else lo = hi - 12; }
      return { x: [0, kmax + 1], y: [lo - .3, hi + .3], passoX: 5 };
    }, G => {
      const s = dati();
      if (Math.abs(q) < 1) G.orizz(1 / (1 - q), 'lim');
      s.forEach((v, j) => G.punto(j, v, 'c1', null, 3.2));
      const car = Math.abs(q) < 1 ? `converge a 1/(1−q) = <b class="si">${fmt(1 / (1 - q))}</b>` : q >= 1 ? '<b class="no">diverge a +∞</b>' : '<b class="no">è irregolare</b>';
      G.out.innerHTML = `q = <b class="c2">${fmt(q)}</b>: la serie ${car}.`;
    });
    F.costruisci();
    cursore(el, 'q', -1.2, 1.2, .05, q, x => { q = Math.round(x * 100) / 100; F.costruisci(); });
  };

  /* confronto: somme parziali s_N (serie a_n) e t_N (serie b_n) */
  VIZ.serieConfronto06 = el => {
    const nmax = 40;
    const S = [
      { nome: '1/(n²+1) ≤ 1/n²', a: n => 1 / (n * n + 1), b: n => 1 / (n * n), car: 'b converge, quindi anche a converge (a ≤ b)' },
      { nome: '1/n ≤ 1/√n', a: n => 1 / n, b: n => 1 / Math.sqrt(n), car: 'a diverge, quindi anche b diverge (a ≤ b)' },
      { nome: '1/(2ⁿ+n) ≤ 1/2ⁿ', a: n => 1 / (Math.pow(2, n) + n), b: n => Math.pow(2, -n), car: 'b converge (geometrica), quindi anche a converge' },
      { nome: 'sin(1/n) ~ 1/n', a: n => Math.sin(1 / n), b: n => 1 / n, car: 'a ~ b: stesso carattere (divergono entrambe)' },
      { nome: '(n+1)/(n³+2) ~ 1/n²', a: n => (n + 1) / (n * n * n + 2), b: n => 1 / (n * n), car: 'a ~ b: stesso carattere (convergono entrambe, ma somme diverse)' },
    ];
    let k = 0, N = 10;
    const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
    const F = figura(el, barra, () => {
      const s = S[k], sa = somme(s.a, 1, nmax), sb = somme(s.b, 1, nmax);
      return { x: [0, nmax + 1], y: [0, Math.max(sa[nmax], sb[nmax]) * 1.1 + .1], passoX: 5 };
    }, G => {
      const s = S[k], sa = somme(s.a, 1, nmax), sb = somme(s.b, 1, nmax);
      for (let j = 1; j <= N; j++) { G.punto(j, sa[j], 'c1', null, 3); G.punto(j, sb[j], 'c2', null, 3); }
      G.out.innerHTML = `N = ${N}: s<sub>N</sub> = <b class="c1">${fmt(sa[N])}</b> (serie a, blu), t<sub>N</sub> = <b class="c2">${fmt(sb[N])}</b> (serie b, gialla), a<sub>N</sub>/b<sub>N</sub> = ${fmt(s.a(N) / s.b(N))}.<br>${s.car}.`;
    });
    F.costruisci();
    cursore(el, 'N', 1, nmax, 1, N, x => { N = x; F.disegna(); });
  };
})();
