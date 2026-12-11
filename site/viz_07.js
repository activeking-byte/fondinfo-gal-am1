/* Figure della tappa 7: criterio del rapporto, serie alternate (Leibnitz), convergenza assoluta e semplice. */
(function () {
  const fmt = x => (Math.round(x * 1000) / 1000).toString().replace('.', ',');
  const somme = (a, n0, nmax) => { const s = []; let t = 0; for (let k = n0; k <= nmax; k++) { t += a(k); s[k] = t; } return s; };

  /* rapporto a_{n+1}/a_n e soglia 1 */
  VIZ.serieRapporto07 = el => {
    const S = [
      { nome: 'n·xⁿ', par: 'x', min: .2, max: 1.8, v: .6, r: (n, x) => (n + 1) / n * x, l: x => x },
      { nome: 'xⁿ/n!', par: 'x', min: .5, max: 6, v: 3, r: (n, x) => x / (n + 1), l: () => 0 },
      { nome: 'n!·xⁿ/nⁿ', par: 'x', min: 1, max: 4, v: 2, r: (n, x) => x * Math.pow(n / (n + 1), n), l: x => x / Math.E },
      { nome: '1/nᵖ', par: 'p', min: .5, max: 3, v: 2, r: (n, p) => Math.pow(n / (n + 1), p), l: () => 1 },
    ];
    let k = 0, x = S[0].v;
    const nmax = 30;
    const barra = barraScelta(el, S.map(s => s.nome), 'aₙ = ', i => {
      k = i; x = S[i].v;
      inp.min = S[i].min; inp.max = S[i].max; inp.value = x;
      inp.previousElementSibling.textContent = S[i].par; inp.nextElementSibling.textContent = fmt(x);
      F.costruisci();
    });
    const F = figura(el, barra, () => {
      const ymax = Math.max(2, ...Array.from({ length: nmax }, (_, j) => S[k].r(j + 1, x)));
      return { x: [0, nmax + 1], y: [0, Math.min(ymax * 1.1, 6)], passoX: 5 };
    }, G => {
      const s = S[k];
      G.orizz(1, 'taglio');
      for (let n = 1; n <= nmax; n++) G.punto(n, s.r(n, x), s.r(n, x) < 1 ? 'c1' : 'cp', null, 3.2);
      const l = s.l(x);
      let v;
      if (k === 3) v = `ℓ = 1: il criterio non decide. Ma la serie ${x > 1 ? '<b class="si">converge</b>' : '<b class="no">diverge</b>'} (p ${x > 1 ? '>' : '≤'} 1).`;
      else if (Math.abs(l - 1) < 1e-9) v = 'ℓ = 1: il criterio non decide.';
      else v = l < 1 ? `ℓ = ${fmt(l)} &lt; 1: <b class="si">converge</b>.` : `ℓ = ${fmt(l)} &gt; 1: <b class="no">diverge a +∞</b>.`;
      G.out.innerHTML = `${s.par} = <b class="c2">${fmt(x)}</b>. Il rapporto tende a ${v}`;
    });
    F.costruisci();
    const inp = cursore(el, 'x', S[0].min, S[0].max, .05, x, v => { x = v; F.costruisci(); });
  };

  /* serie alternate: somme parziali e fascia tra s_N e s_{N+1} */
  VIZ.serieAlterna07 = el => {
    const nmax = 30;
    const S = [
      { nome: '(−1)ⁿ⁺¹/n', a: n => 1 / n },
      { nome: '(−1)ⁿ⁺¹/n²', a: n => 1 / (n * n) },
      { nome: '(−1)ⁿ⁺¹/√n', a: n => 1 / Math.sqrt(n) },
      { nome: '1/√n + (−1)ⁿ/n senza monotonia', a: n => 1 / Math.sqrt(n) + (n % 2 ? -1 : 1) / n, div: true },
    ];
    let k = 0, N = 6;
    const segno = (s, n) => s.div ? (n % 2 ? -1 : 1) : (n % 2 ? 1 : -1);
    const ssum = (s, m) => { let t = 0; for (let n = 1; n <= m; n++) t += (s.div ? ((-1) ** n) : (-1) ** (n + 1)) * s.a(n); return t; };
    const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
    const F = figura(el, barra, () => {
      const s = S[k]; const v = []; for (let n = 1; n <= nmax + 1; n++) v.push(ssum(s, n));
      const lo = Math.min(0, ...v), hi = Math.max(...v);
      return { x: [0, nmax + 1], y: [lo - .1, hi + .1], passoX: 5 };
    }, G => {
      const s = S[k]; const Nn = N;
      if (!s.div) {
        const lim = (ssum(s, 200000) + ssum(s, 200001)) / 2;
        G.orizz(lim, 'lim');
        G.fascia(ssum(s, Nn), ssum(s, Nn + 1), 'fascia');
      }
      for (let n = 1; n <= nmax; n++) G.punto(n, ssum(s, n), n === Nn ? 'c2' : 'c1', null, n === Nn ? 5 : 3);
      G.out.innerHTML = s.div
        ? `Qui \\(a_n\\) non è decrescente: le somme parziali oscillano ma salgono (la serie diverge a +∞).`.replace('\\(a_n\\)', 'aₙ')
        : `N = <b class="c2">${Nn}</b>: s<sub>N</sub> = ${fmt(ssum(s, Nn))}, s<sub>N+1</sub> = ${fmt(ssum(s, Nn + 1))}. La somma sta in mezzo; l'errore è ≤ a<sub>N+1</sub> = <b>${fmt(s.a(Nn + 1))}</b>.`;
    });
    F.costruisci();
    cursore(el, 'N', 1, nmax - 1, 1, N, v => { N = v; F.disegna(); });
  };

  /* convergenza assoluta e semplice: sum (-1)^{n+1}/n^p e sum 1/n^p */
  VIZ.serieAssoluta07 = el => {
    const nmax = 40;
    let p = 1.5;
    const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
    const F = figura(el, barra, () => {
      const sa = somme(n => 1 / Math.pow(n, p), 1, nmax);
      return { x: [0, nmax + 1], y: [0, sa[nmax] * 1.1 + .1], passoX: 5 };
    }, G => {
      const sm = somme(n => 1 / Math.pow(n, p), 1, nmax), sa = somme(n => (n % 2 ? 1 : -1) / Math.pow(n, p), 1, nmax);
      for (let n = 1; n <= nmax; n++) { G.punto(n, sm[n], 'c2', null, 2.8); G.punto(n, sa[n], 'c1', null, 2.8); }
      G.out.innerHTML = `p = <b>${fmt(p)}</b>: ` + (p > 1
        ? 'le due somme parziali si fermano: <b class="si">convergenza assoluta</b>.'
        : 'i moduli (giallo) salgono senza fermarsi, l\'alternata (blu) resta limitata: <b class="si">converge semplicemente</b>, <b class="no">non assolutamente</b>.');
    });
    F.costruisci();
    cursore(el, 'p', .3, 2.5, .05, p, v => { p = Math.round(v * 100) / 100; F.costruisci(); });
  };
})();
